/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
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

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 corners[4];
/* 0x3C */ f32 height;
/* 0x40 */ f32 width;
/* 0x44 */ f32 progress;
/* 0x48 */ s32 state;
/* 0x4C */ s32 unknown_0x4c;
/* 0x50 */ s32 flippedTo3d; // copied from the NPC
} NpcWork1D3880;
SIZE_ASSERT(NpcWork1D3880, 0x54)

s32 fn_801D383C(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_801D3880(EvtEntry * script, bool isFirstCall);
s32 fn_801D3F94(EvtEntry * script, bool isFirstCall);

s32 fn_801D383C(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) animGroupIdx;
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    marioGetPtr();
    BOOL in3d = marioCheck3d();
    return in3d != npc->flippedTo3d;
}

s32 fn_801D3880(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x3e4 |= 3;
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_801D383C, npc);
    npc->unitWork[6] = (s32) (npc->position.x - 200.0f);
    npc->unitWork[7] = (s32) (200.0f + npc->position.x);
    npc->unitWork[8] = (s32) (100.0f + npc->position.y);
    npc->unitWork[9] = (s32) (npc->position.y - 100.0f);
    npc->unitWork[10] = (s32) (npc->position.z - 200.0f);
    npc->unitWork[11] = (s32) (200.0f + npc->position.z);
    if (npc->unitWork[0] == 0)
    {
        npc->unitWork[3] = (s32) __memAlloc(HEAP_MAP, sizeof(NpcWork1D3880));
        memset((void *) npc->unitWork[3], 0, sizeof(NpcWork1D3880));
        npc->unitWork[4] = (s32) __memAlloc(HEAP_MAP, sizeof(NpcWork1D3880));
        memset((void *) npc->unitWork[4], 0, sizeof(NpcWork1D3880));
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801D39A8

s32 fn_801D3F94(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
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
        child = npcEntryFromSetupEnemy(0, &pos, 172, setup);
        script->tempS[0] = (s32) child;
        child->position.x = evtGetValue(script, args[0]);
        child->position.y = evtGetValue(script, args[1]);
        child->position.z = evtGetValue(script, args[2]);
        child->flippedTo3d = evtGetValue(script, args[3]);
        child->unitWork[0] = npc->id;
        npc->unitWork[2] = child->id;
        child->unitWork[5] = npc->unitWork[5];
        child->unitWork[3] = npc->unitWork[3];
        child->unitWork[4] = npc->unitWork[4];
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

s32 fn_801D4174(EvtEntry * script, bool isFirstCall);
s32 fn_801D4A6C(EvtEntry * script, bool isFirstCall);

// Returns a random point 20 to 60 units away from the NPC, in 2D the polar angle is 90 degrees
s32 fn_801D4174(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode outX = args[0];
    EvtScriptCode outY = args[1];
    EvtScriptCode outZ = args[2];
    f32 a = irand(359);
    f32 b = irand(359);
    f32 radius = irand(40) + 20;
    if (npc->flippedTo3d == 0)
        a = 90.0f;
    f32 x = radius * sinf(DEG_TO_RAD(a)) * sinf(DEG_TO_RAD(b));
    f32 y = radius * sinf(DEG_TO_RAD(a)) * -cosf(DEG_TO_RAD(b));
    f32 z = radius * cosf(DEG_TO_RAD(a));
    x += npc->position.x;
    y += npc->position.y;
    z += npc->position.z;
    evtSetValue(script, outX, (s32) x);
    evtSetValue(script, outY, (s32) y);
    evtSetValue(script, outZ, (s32) z);
    return EVT_RET_CONTINUE;
}

s32 fn_801D4340(EvtEntry * script, bool isFirstCall);

// Look for another active NPC near the destination, on the same side as the movement.
s32 fn_801D4340(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 startX = evtGetFloat(script, args[0]);
    f32 startY = evtGetFloat(script, args[1]);
    evtGetFloat(script, args[2]); // Z is evaluated but ignored by the 2D test
    f32 endX = evtGetFloat(script, args[3]);
    f32 endY = evtGetFloat(script, args[4]);
    f32 endZ = evtGetFloat(script, args[5]);
    EvtScriptCode out = args[6];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, out, 0);
    if (npc->flippedTo3d != 0)
        return EVT_RET_CONTINUE;

    NPCWork * work = npcGetWorkPtr();
    NPCEntry * other = work->entries;
    for (s32 i = 0; i < work->num; i++, other++)
    {
        if (!(other->flag8 & 1) || other->flippedTo3d != 0 || (other->flag8 & 0x80000000))
            continue;
        if (other == npc)
            continue;
        if (endX >= startX && other->position.x < npc->position.x)
            continue;
        if (endX < startX && other->position.x >= npc->position.x)
            continue;
        if (endY >= startY && other->position.y < npc->position.y)
            continue;
        if (endY < startY && other->position.y >= npc->position.y)
            continue;

        Vec3 end = {endX, endY, endZ};
        Vec3 delta;
        PSVECSubtract(&other->position, &end, &delta);
        delta.z = 0.0f;
        if (PSVecMag(&delta) > 30.0f)
            continue;
        evtSetValue(script, out, 1);
        break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801D4578(EvtEntry * script, bool isFirstCall);
void fn_801D4638(s32 cameraId, void * param);
s32 fn_801D4640(EvtEntry * script, bool isFirstCall);

// Resets one of the NPC's two rectangles to a point 20 units above the NPC
s32 fn_801D4578(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 second = evtGetValue(script, args[0]);
    NpcWork1D3880 * work;
    if (second)
        work = (NpcWork1D3880 *) npc->unitWork[4];
    else
        work = (NpcWork1D3880 *) npc->unitWork[3];
    if (second && npcIdToPtr(npc->unitWork[0]) == NULL)
        return EVT_RET_CONTINUE;
    work->flippedTo3d = npc->flippedTo3d;
    work->position.x = npc->position.x;
    work->position.y = 20.0f + npc->position.y;
    work->position.z = npc->position.z;
    work->height = work->width = 45.0f;
    work->progress = 0.0f;
    work->unknown_0x4c = npc->unitWork[5];
    work->state = 0;
    return EVT_RET_CONTINUE;
}

// The original draws nothing here
void fn_801D4638(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    camGetPtr(CAM_ID_3D);
}

// Register the draw callback only in the current dimension
s32 fn_801D4640(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 second = evtGetValue(script, args[0]);
    NpcWork1D3880 * work;
    if (second)
        work = (NpcWork1D3880 *) npc->unitWork[4];
    else
        work = (NpcWork1D3880 *) npc->unitWork[3];
    if (second && npcIdToPtr(npc->unitWork[0]) == NULL)
        return EVT_RET_CONTINUE;
    BOOL visible = false;
    if (work->flippedTo3d == 0 && !marioCheck3d())
        visible = true;
    if (work->flippedTo3d == 1 && marioCheck3d() == 1)
        visible = true;
    if (work->unknown_0x4c != 0 && visible)
        dispEntry(CAM_ID_3D, 10, 0.0f, fn_801D4638, work);
    return EVT_RET_BLOCK_WEAK;
}

static inline void setRectangleWidth(NpcWork1D3880 * work)
{
    if (work->flippedTo3d == 0)
    {
        work->corners[2].x = work->corners[0].x =
            work->position.x - work->width / 2.0f * work->progress;
        work->corners[3].x = work->corners[1].x =
            work->position.x + work->width / 2.0f * work->progress;
    }
    else
    {
        work->corners[2].z = work->corners[0].z =
            work->position.z - work->width / 2.0f * work->progress;
        work->corners[3].z = work->corners[1].z =
            work->position.z + work->width / 2.0f * work->progress;
    }
}

s32 fn_801D4720(EvtEntry * script, bool isFirstCall);

// Open from one corner, hold, then close toward the horizontal center.
s32 fn_801D4720(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1D3880 * work = (NpcWork1D3880 *) npc->unitWork[3];
    if (work->state == 0)
    {
        if (work->unknown_0x4c != 0)
            spsndSFXOn_3D("SFX_E_2D3D_LINE_DRAW1", &npc->position);
        work->state = 10;
    }
    if (work->state == 10)
    {
        work->corners[0].x = work->position.x;
        work->corners[0].y = work->position.y;
        work->corners[0].z = work->position.z;
        if (work->flippedTo3d == 0)
            work->corners[0].x -= work->width / 2.0f;
        else
            work->corners[0].z -= work->width / 2.0f;
        work->corners[0].y += work->height / 2.0f;
        work->corners[1].x = work->corners[0].x;
        work->corners[1].y = work->corners[0].y;
        work->corners[1].z = work->corners[0].z;
        work->corners[2].x = work->corners[0].x;
        work->corners[2].y = work->corners[0].y;
        work->corners[2].z = work->corners[0].z;
        work->corners[3].x = work->corners[0].x;
        work->corners[3].y = work->corners[0].y;
        work->corners[3].z = work->corners[0].z;
        npc->duration45c = 0.3f;
        npc->elapsed44c = 0.0f;
        work->state = 11;
    }
    if (work->state == 11)
    {
        work->progress = intplGetValue(0, 0.0f, 1.0f, (s32) (1000.0f * npc->elapsed44c),
                                       (s32) (1000.0f * npc->duration45c));
        if (work->flippedTo3d == 0)
            work->corners[3].x = work->corners[1].x =
                work->corners[0].x + work->width * work->progress;
        else
            work->corners[3].z = work->corners[1].z =
                work->corners[0].z + work->width * work->progress;
        work->corners[3].y = work->corners[2].y =
            work->corners[0].y - work->height * work->progress;
        if (npc->duration45c <= npc->elapsed44c)
            work->state = 20;
    }
    if (work->state == 20)
    {
        npc->duration45c = 1.5f;
        npc->elapsed44c = 0.0f;
        work->state = 21;
    }
    if (work->state == 21 && npc->duration45c <= npc->elapsed44c)
        work->state = 30;
    if (work->state == 30)
    {
        npc->duration45c = 0.3f;
        npc->elapsed44c = 0.0f;
        work->state = 31;
    }
    if (work->state == 31)
    {
        work->progress = intplGetValue(0, 1.0f, 0.0f, (s32) (1000.0f * npc->elapsed44c),
                                       (s32) (1000.0f * npc->duration45c));
        setRectangleWidth(work);
        if (npc->duration45c <= npc->elapsed44c)
            work->state = 40;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Opens the rectangle of the second work from its center within 0.3 seconds, and turns it off
// 1.5 seconds later
s32 fn_801D4A6C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1D3880 * work = (NpcWork1D3880 *) npc->unitWork[4];
    if (npcIdToPtr(npc->unitWork[0]) == NULL)
        return EVT_RET_CONTINUE;
    if (work->state == 0)
    {
        if (work->unknown_0x4c != 0)
            spsndSFXOn_3D("SFX_E_2D3D_LINE_DRAW1", &npc->position);
        work->state = 10;
    }
    if (work->state == 10)
    {
        work->corners[0].x = work->position.x;
        work->corners[0].y = work->position.y;
        work->corners[0].z = work->position.z;
        work->corners[1].x = work->position.x;
        work->corners[1].y = work->position.y;
        work->corners[1].z = work->position.z;
        work->corners[2].x = work->position.x;
        work->corners[2].y = work->position.y;
        work->corners[2].z = work->position.z;
        work->corners[3].x = work->position.x;
        work->corners[3].y = work->position.y;
        work->corners[3].z = work->position.z;
        work->corners[0].y += work->height / 2.0f;
        work->corners[1].y += work->height / 2.0f;
        work->corners[2].y -= work->height / 2.0f;
        work->corners[3].y -= work->height / 2.0f;
        npc->duration460 = 0.3f;
        npc->elapsed450 = 0.0f;
        work->state = 11;
    }
    if (work->state == 11)
    {
        work->progress = intplGetValue(0, 0.0f, 1.0f, (s32) (1000.0f * npc->elapsed450),
                                       (s32) (1000.0f * npc->duration460));
        setRectangleWidth(work);
        if (npc->duration460 <= npc->elapsed450)
            work->state = 20;
    }
    if (work->state == 20)
    {
        npc->duration460 = 1.5f;
        npc->elapsed450 = 0.0f;
        work->state = 21;
    }
    if (work->state == 21)
    {
        if (npc->duration460 <= npc->elapsed450)
            work->state = 30;
    }
    if (work->state == 30)
    {
        work->unknown_0x4c = 0;
        work->state = 31;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
