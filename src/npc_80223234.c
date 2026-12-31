/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/evt_npc.h>
#include <spm/memory.h>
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

f32 fn_80223234(NPCEntry * npc);

// Returns the rotation of the NPC relative to the 3D camera
f32 fn_80223234(NPCEntry * npc)
{
    s32 unit = npc->axisMovementUnit;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 angle;
    if (!(npc->m_Anim.flags & 0x1000000))
    {
        if (npc->m_Anim.flags & 0x20)
            angle = npc->m_Anim.unknown_0xc0;
        else
            angle = unit > 0 ? 180.0f : 0.0f;
    }
    else
    {
        angle = 0.0f;
    }
    angle += npc->fleep.angle;
    angle += npc->flipAngle;
    angle -= npc->unknown_0x3c8;
    angle += npc->spinMoveAngle;
    angle += npc->m_Anim.rotation.y;
    if (npc->m_Anim.flags & 0x100)
    {
        if (camCheck3d(CAM_ID_3D))
            angle += -angleABf(cam->pos.x, cam->pos.z, npc->position.x, npc->position.z);
        else
            angle += -camGetPtr(CAM_ID_3D)->targetAngle;
    }
    angle += angleABf(cam->pos.x, cam->pos.z, npc->position.x, npc->position.z);
    return compAngle(0.0f, reviseAngle(angle));
}

s32 fn_80223364(EvtEntry * script, bool isFirstCall);

// Turns the NPC three times, slowing down until 1000 is reached
s32 fn_80223364(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 progress = evtGetValue(script, args[0]);
    npc->m_Anim.rotation.y = intplGetValue(INTPL_MODE_CUBIC_OUT, 1080.0f, 0.0f, progress, 1000);
    return EVT_RET_CONTINUE;
}

void fn_802233B8(NPCEntry * npc);
void fn_802234E8(NPCEntry * npc);
void fn_802234F8(NPCEntry * npc);
void fn_8022358C(NPCEntry * npc);
s32 fn_802235E4(EvtEntry * script, bool isFirstCall);
s32 fn_8022364C(EvtEntry * script, bool isFirstCall);
s32 fn_80223800(EvtEntry * script, bool isFirstCall);
s32 fn_80223894(EvtEntry * script, bool isFirstCall);
void fn_80223924(NPCEntry * npc, s32 slot);
s32 fn_802239F8(EvtEntry * script, bool isFirstCall);

static inline NPCEntry * getChild(NPCEntry * npc, s32 slot)
{
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    NPCEntry * child = NULL;
    if (work->unknown_0x0[slot] == 0 && work->unknown_0x18[slot] == 1)
        child = npcIdToPtr(work->childIds[slot]);
    return child;
}

// unitWork[1] is the state of a child
static inline BOOL isChildState1To99(NPCEntry * child)
{
    s32 state = child->unitWork[1];
    if (state >= 1 && state < 10)
        return true;
    if (state >= 10 && state < 100)
        return true;
    return false;
}

// Removes the children and ends the script in unitWork[0]
void fn_802233B8(NPCEntry * npc)
{
    for (s32 i = 0; i < 3; i++)
    {
        NPCEntry * child = getChild(npc, i);
        if (child != NULL)
        {
            child->unitWork[8] = 1;
            if (child->unitWork[1] < 200)
                child->flag8 |= 0x80000000;
        }
    }
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_802234E8(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

// For a child: marks its slot in the parent's work
void fn_802234F8(NPCEntry * npc)
{
    fn_801C91EC(&npc->m_Anim);
    NPCEntry * parent = npcIdToPtr(npc->unitWork[0]);
    if (parent != NULL)
    {
        NpcWork2235E4 * work = (NpcWork2235E4 *) parent->unitWork[1];
        if (isChildState1To99(npc))
            work->unknown_0x0[npc->unitWork[2]] = 1;
    }
}

void fn_8022358C(NPCEntry * npc)
{
    if (isChildState1To99(npc))
        return;
    npc->unitWork[1] = 300;
    npc->flag8 |= 0x80000000;
}

// Allocates the work for the children
s32 fn_802235E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork2235E4 * work = (NpcWork2235E4 *) __memAlloc(HEAP_MAP, sizeof(NpcWork2235E4));
    npc->unitWork[1] = (s32) work;
    memset(work, 0, sizeof(NpcWork2235E4));
    // The original explicitly initializes both sets of slot flags after clearing the work.
    for (s32 i = 0; i < 3; i++)
        work->unknown_0x0[i] = 0;
    for (s32 i = 0; i < 3; i++)
        work->unknown_0x18[i] = 0;
    return EVT_RET_CONTINUE;
}

// Creates the child for a slot and starts its script when it is ready
s32 fn_8022364C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    s32 slot = evtGetValue(script, args[0]);
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        if (work->unknown_0x0[slot] == 1)
            return EVT_RET_CONTINUE;
        if (work->unknown_0xc[slot] == 1)
            return EVT_RET_CONTINUE;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        child = npcEntryFromSetupEnemy(0, &pos, 180, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        NPCPart * part = npcGetPartById(child, 1);
        child->m_Anim.flags |= 0x480;
        part->flag2c |= 6;
        child->unitWork[1] = 0;
        child->unitWork[2] = slot;
        child->unitWork[0] = npc->id;
        work->childIds[slot] = child->id;
        work->unknown_0x18[slot] = 1;
        work->unknown_0xc[slot] = 1;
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
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80223800(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 slot = evtGetValue(script, args[1]);
    s32 value = evtGetValue(script, args[2]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    work->unknown_0xc[slot] = value;
    return EVT_RET_CONTINUE;
}

s32 fn_80223894(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 slot = evtGetValue(script, args[1]);
    s32 value = evtGetValue(script, args[2]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    work->unknown_0x0[slot] = value;
    return EVT_RET_CONTINUE;
}

// Changes the state of the child in a slot, or clears unknown_0xc if that isn't possible
void fn_80223924(NPCEntry * npc, s32 slot)
{
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    NPCEntry * child = npcIdToPtr(work->childIds[slot]);
    if (work->unknown_0x18[slot] == 1)
    {
        if (child == NULL)
        {
            work->unknown_0xc[slot] = 0;
        }
        else if (child->unitWork[1] >= 1 && child->unitWork[1] < 10)
        {
            child->unitWork[1] = 110;
            npcGetPartById(child, 1)->flag2c |= 6;
        }
        else if (child->unitWork[1] >= 10 && child->unitWork[1] < 100)
        {
            child->unitWork[1] = 120;
            npcGetPartById(child, 1)->flag2c |= 6;
        }
        else
        {
            work->unknown_0xc[slot] = 0;
        }
    }
}

// Calls fn_80223924 for all three slots
s32 fn_802239F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    for (s32 i = 0; i < 3; i++)
        fn_80223924(npc, i);
    return EVT_RET_CONTINUE;
}

s32 fn_80223A48(EvtEntry * script, bool isFirstCall);
s32 fn_80223AE8(EvtEntry * script, bool isFirstCall);
s32 fn_80223B84(NPCEntry * npc);
s32 fn_80223CE0(NPCEntry * npc);

// Changes the states 110 and 120 set by fn_80223924 back
s32 fn_80223A48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    for (s32 i = 0; i < 3; i++)
    {
        NPCEntry * child = npcIdToPtr(work->childIds[i]);
        if (work->unknown_0x18[i] == 1 && child != NULL)
        {
            if (child->unitWork[1] == 110)
                child->unitWork[1] = 1;
            else if (child->unitWork[1] == 120)
                child->unitWork[1] = 0;
        }
    }
    return EVT_RET_CONTINUE;
}

// Moves the children to the dimension of the NPC
s32 fn_80223AE8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    for (s32 i = 0; i <= 2; i++)
    {
        NPCEntry * child = getChild(npc, i);
        if (child != NULL && child->unitWork[1] < 200)
            child->flippedTo3d = npc->flippedTo3d;
    }
    return EVT_RET_CONTINUE;
}

// Returns 2 if all slots are marked in unknown_0x0, 1 if all remaining children are in state 2,
// otherwise 0
s32 fn_80223B84(NPCEntry * npc)
{
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    if (work->unknown_0x0[0] == 1 && work->unknown_0x0[1] == 1 && work->unknown_0x0[2] == 1)
        return 2;
    s32 ready[3];
    s32 i;
    for (i = 0; i < 3; i++)
        ready[i] = 1;
    for (i = 0; i < 3; i++)
    {
        NPCEntry * child = getChild(npc, i);
        if (child != NULL && child->unitWork[1] != 2)
            ready[i] = 0;
    }
    if (ready[0] == 1 && ready[1] == 1 && ready[2] == 1)
        return 1;
    return 0;
}

// Like fn_80223B84, but 1 if no remaining child has a state below 200
s32 fn_80223CE0(NPCEntry * npc)
{
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    if (work->unknown_0x0[0] == 1 && work->unknown_0x0[1] == 1 && work->unknown_0x0[2] == 1)
        return 2;
    s32 ready[3];
    s32 i;
    for (i = 0; i < 3; i++)
        ready[i] = 1;
    for (i = 0; i < 3; i++)
    {
        NPCEntry * child = getChild(npc, i);
        if (child != NULL && child->unitWork[1] < 200)
            ready[i] = 0;
    }
    if (ready[0] == 1 && ready[1] == 1 && ready[2] == 1)
        return 1;
    return 0;
}

}
