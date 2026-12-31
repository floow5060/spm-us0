/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

#define PATH_LENGTH 140
#define SEGMENT_MAX 7

// Work of an NPC whose parts 2 to 8 follow the path of its movement
typedef struct
{
/* 0x000 */ s32 index; // next position to record
/* 0x004 */ Vec3 positions[PATH_LENGTH];
/* 0x694 */ Vec3 center;
/* 0x6A0 */ s32 states[SEGMENT_MAX]; // 1 is being removed, 2 removed
/* 0x6BC */ s32 offsets[SEGMENT_MAX]; // in positions, relative to index
/* 0x6D8 */ s32 spacing;
/* 0x6DC */ f32 minX;
/* 0x6E0 */ f32 maxX;
/* 0x6E4 */ f32 maxY;
/* 0x6E8 */ f32 minY;
/* 0x6EC */ f32 minZ;
/* 0x6F0 */ f32 maxZ;
/* 0x6F4 */ s32 paused;
/* 0x6F8 */ f32 gravRotation;
/* 0x6FC */ u8 unknown_0x6fc[0x700 - 0x6FC];
/* 0x700 */ f32 unknown_0x700; // angle
/* 0x704 */ f32 unknown_0x704; // angle
/* 0x708 */ f32 unknown_0x708;
/* 0x70C */ f32 unknown_0x70c;
/* 0x710 */ u8 unknown_0x710[0x758 - 0x710];
/* 0x758 */ s32 unknown_0x758;
/* 0x75C */ s32 unknown_0x75c;
} NpcWork1F392C;
SIZE_ASSERT(NpcWork1F392C, 0x760)

void fn_801F34FC(NPCEntry * npc);
void fn_801F35E8(NPCPart * part);

// Shows an effect at every remaining segment and ends the scripts of the NPC
void fn_801F34FC(NPCEntry * npc)
{
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    for (s32 i = 0; i < SEGMENT_MAX; i++)
    {
        if (work->offsets[i] != 0)
        {
            NPCPart * part = npcGetPartById(npc, i + 2);
            if (part != NULL)
                fn_800C7B40(0, part->position.x, 10.0f + part->position.y,
                            part->position.z - 1.0f, 1.0f);
        }
    }
    if (npc->unitWork[1] != 0)
    {
        evtDeleteID(npc->unitWork[1]);
        npc->unitWork[1] = 0;
    }
    if (npc->unitWork[2] != 0)
    {
        evtDeleteID(npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
}

// Moves a segment along the path. Segments behind a removed one move up.
void fn_801F35E8(NPCPart * part)
{
    NPCEntry * npc = part->owner;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    part->hitFlags |= 2;
    s32 index = part->id - 2;
    if (npc->unitWork[6] == part->id)
    {
        npc->unitWork[6] = 0;
        work->states[index] = 1;
    }
    if (work->states[index] == 1)
    {
        npc->unitWork[8]--;
        work->offsets[index] = 0;
        for (s32 i = index; i < SEGMENT_MAX; i++)
        {
            if (work->offsets[i] != 0)
                work->offsets[i] -= work->spacing;
        }
        work->states[index] = 2;
    }
    if (work->states[index] == 2)
    {
        part->flag2c |= 0x10000006;
        part->m_Anim.flags |= 0x80;
        part->position.x = 0.0f;
        part->position.y = -1000.0f;
        part->position.z = 0.0f;
        return;
    }

    // positions is a ring buffer
    s32 i = work->index + work->offsets[index];
    if (i < 0)
        i += PATH_LENGTH;
    if (i >= PATH_LENGTH)
        i -= PATH_LENGTH;
    part->position.x = work->positions[i].x;
    part->position.y = work->positions[i].y;
    part->position.z = work->positions[i].z;
    part->positionDelta.x = 0.0f;
    part->positionDelta.y = 0.0f;
    part->positionDelta.z = 0.0f;
}

void fn_801E2E80(NPCEntry * npc);
s32 fn_801F3724(EvtEntry * script, bool isFirstCall);
s32 fn_801F392C(EvtEntry * script, bool isFirstCall);
BOOL fn_801F3B84(NpcWork1F392C * work, NPCEntry * npc);
s32 fn_801F3C08(EvtEntry * script, bool isFirstCall);
s32 fn_801F3C20(EvtEntry * script, bool isFirstCall);
s32 fn_801F3DF8(EvtEntry * script, bool isFirstCall);
s32 fn_801F3E18(EvtEntry * script, bool isFirstCall);
s32 fn_801F3E58(EvtEntry * script, bool isFirstCall);
s32 fn_801F4368(EvtEntry * script, bool isFirstCall);

static inline void setCenter(NpcWork1F392C * work, NPCEntry * npc)
{
    work->center.x = npc->position.x;
    work->center.y = npc->position.y;
    work->center.z = npc->position.z;
}

// Sets the area around the center in which the NPC moves
static inline void setBounds(NpcWork1F392C * work, f32 width, f32 height)
{
    work->minX = work->center.x - width;
    work->maxX = width + work->center.x;
    work->maxY = height + work->center.y;
    work->minY = work->center.y - height;
}

// Records the position of the NPC and moves the segments. Never ends by itself.
s32 fn_801F3724(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    s32 record = npc->unitWork[4];
    s32 reset = npc->unitWork[5];
    if (work->paused)
        return EVT_RET_BLOCK_WEAK;
    for (s32 i = 3; i <= 8; i++)
    {
        NPCPart * part = npcGetPartById(npc, i);
        if (part != NULL)
            fn_801F35E8(part);
    }
    if (reset)
    {
        for (s32 i = 0; i < PATH_LENGTH; i++)
        {
            work->positions[i].x = npc->position.x;
            work->positions[i].y = npc->position.y;
            work->positions[i].z = npc->position.z;
        }
    }
    else if (record)
    {
        s32 index = work->index;
        work->positions[index].x = npc->position.x;
        work->positions[index].y = npc->position.y;
        work->positions[index].z = npc->position.z;
        if (--index < 0)
            index = PATH_LENGTH - 1;
        work->index = index;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Creates the work. The segments are 18 or 12 positions apart.
s32 fn_801F392C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 i;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) __memAlloc(HEAP_MAP, sizeof(NpcWork1F392C));
    npc->unitWork[0] = (s32) work;
    memset(work, 0, sizeof(NpcWork1F392C));
    if (npc->unitWork[3] == 0)
        work->spacing = 18;
    else
        work->spacing = 12;
    for (s32 i = 0; i < PATH_LENGTH; i++)
    {
        work->positions[i].x = npc->position.x;
        work->positions[i].y = npc->position.y;
        work->positions[i].z = npc->position.z;
    }
    for (i = 0; i < SEGMENT_MAX; i++)
        work->offsets[i] = i * work->spacing;
    for (i = 1; i < SEGMENT_MAX; i++)
        npcGetPartById(npc, i + 2)->flag2c |= 0x1000000;
    setCenter(work, npc);
    work->gravRotation = -1.0f;
    return EVT_RET_CONTINUE;
}

// Returns whether the NPC is outside its area
BOOL fn_801F3B84(NpcWork1F392C * work, NPCEntry * npc)
{
    if (npc->position.x < work->minX)
        return true;
    if (npc->position.x > work->maxX)
        return true;
    if (npc->position.y > work->maxY)
        return true;
    if (npc->position.y < work->minY)
        return true;
    if (npc->position.z < work->minZ)
        return true;
    return npc->position.z > work->maxZ;
}

s32 fn_801F3C08(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    ((NpcWork1F392C *) npc->unitWork[0])->unknown_0x75c = 1;
    return EVT_RET_CONTINUE;
}

// Shows all segments again and puts them at the position of the NPC
s32 fn_801F3C20(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    for (s32 i = 1; i < SEGMENT_MAX; i++)
    {
        NPCPart * part = npcGetPartById(npc, i + 2);
        if (part != NULL)
        {
            part->hitFlags &= ~0x80000000;
            part->flag2c &= ~0x10000006;
            part->m_Anim.flags &= ~0x80;
        }
    }
    for (s32 i = 0; i < PATH_LENGTH; i++)
    {
        work->positions[i].x = npc->position.x;
        work->positions[i].y = npc->position.y;
        work->positions[i].z = npc->position.z;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801F3DF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    work->unknown_0x75c = 0;
    work->unknown_0x758 = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_801F3E18(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    work->paused = evtGetValue(script, script->pCurData[0]);
    return EVT_RET_CONTINUE;
}

// Prepares the movement in an area around the current position
s32 fn_801F3E58(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    work->unknown_0x700 = irand(359);
    work->unknown_0x704 = irand(359);
    work->unknown_0x708 = 40.0f;
    work->unknown_0x70c = 0.0f;
    npc->duration45c = 0.0f;
    npc->elapsed44c = 0.0f;
    setCenter(work, npc);
    setBounds(work, 200.0f, 100.0f);
    work->minZ = work->center.z - 100.0f;
    work->maxZ = 100.0f + work->center.z;
    npc->unknown_0x6d4 = fn_801E2E80;
    return EVT_RET_CONTINUE;
}

// Adjusts the area if the gravity of the NPC has changed. Sideways, width and height are swapped.
s32 fn_801F4368(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1F392C * work = (NpcWork1F392C *) npc->unitWork[0];
    if (work->gravRotation == npc->gravRotation)
        return EVT_RET_CONTINUE;
    work->gravRotation = npc->gravRotation;
    setCenter(work, npc);
    if (npc->gravRotation == 0.0f || npc->gravRotation == 180.0f)
        setBounds(work, 200.0f, 100.0f);
    else
        setBounds(work, 100.0f, 200.0f);
    work->minZ = work->center.z - 100.0f;
    work->maxZ = 100.0f + work->center.z;
    return EVT_RET_CONTINUE;
}

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
s32 fn_801F4B10(EvtEntry * script, bool isFirstCall);
void fn_801F4B90(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F4B94(NPCEntry * npc);
void fn_801F4B98(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F4B9C(NPCEntry * npc);
s32 fn_801F4BA0(EvtEntry * script, bool isFirstCall);
s32 fn_801F4D24(EvtEntry * script, bool isFirstCall);
s32 fn_801F4D78(EvtEntry * script, bool isFirstCall);
s32 fn_801F4DEC(EvtEntry * script, bool isFirstCall);

// Hides all segments
s32 fn_801F4B10(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    for (s32 i = 1; i < SEGMENT_MAX; i++)
    {
        NPCPart * part = npcGetPartById(npc, i + 2);
        if (part != NULL)
        {
            part->hitFlags |= 0x80000000;
            part->flag2c |= 0x10000006;
            part->m_Anim.flags |= 0x80;
        }
    }
    return EVT_RET_CONTINUE;
}

void fn_801F4B90(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CAEE0(npc, part, pos);
}

void fn_801F4B94(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

void fn_801F4B98(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CB814(npc, part, pos);
}

void fn_801F4B9C(NPCEntry * npc)
{
    fn_801CB9C4(npc);
}

// Creates a loose segment at the position of a part and starts its script when it is ready
s32 fn_801F4BA0(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 partId = evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        NPCPart * part = npcGetPartById(npc, partId);
        Vec3 pos;
        pos.x = part->position.x;
        pos.y = part->position.y;
        pos.z = part->position.z;
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        setup->gravityRotation = npc->gravRotation;
        s32 templateId;
        if (npc->tribeId == NPC_EELIGON)
            templateId = 211;
        else if (npc->tribeId == NPC_HOOLIGON)
            templateId = 212;
        else
            templateId = 381;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[0] = npc->unitWork[3];
        child->unitWork[1] = value;
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
        entry->ownerNPC = child;
        child->unkEvtId = entry->id;
        child->unknown_0x42c = 0;
        child->unknown_0x428 = 0;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801F4D24(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npcGetPartById(npc, 1)->hitFlags |= 0x80000004;
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

// Turns the NPC by 60 degrees per second around all axes. Never ends by itself.
s32 fn_801F4D78(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.rotation.x = reviseAngle(npc->m_Anim.rotation.x + 60.0f * npc->deltaSeconds);
    npc->m_Anim.rotation.y = reviseAngle(npc->m_Anim.rotation.y + 60.0f * npc->deltaSeconds);
    npc->m_Anim.rotation.z = reviseAngle(npc->m_Anim.rotation.z + 60.0f * npc->deltaSeconds);
    return EVT_RET_BLOCK_WEAK;
}

// Fades out the NPC within a time in milliseconds. Never ends by itself.
s32 fn_801F4DEC(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npcGetPartById(npc, 1); // the original doesn't use the result
    f32 time = evtGetFloat(script, args[0]);
    if (isFirstCall)
    {
        npc->duration45c = time / 1000.0f;
        npc->elapsed44c = 0.0f;
    }
    npc->m_Anim.color.a = (u8) intplGetValue(INTPL_MODE_LINEAR, 255.0f, 0.0f,
                                             (s32) (1000.0f * npc->elapsed44c),
                                             (s32) (1000.0f * npc->duration45c));
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_801F4EBC(EvtEntry * script, bool isFirstCall);

s32 fn_801F4EBC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->templateField0x5C == 220)
    {
        npc->templateField0x5C = 300;
        npc->templateField0x60 = 300;
    }
    npc->unknown_0x6d4 = fn_801E2E80;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801F3F64
// NOT_DECOMPILED fn_801F4458
// NOT_DECOMPILED fn_801F47B0

}
