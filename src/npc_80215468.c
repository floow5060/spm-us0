/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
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

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1944(NPCEntry * npc);
void fn_80215468(NPCEntry * npc);
void fn_802154AC(NPCEntry * npc);
void fn_802154C4(NPCEntry * npc);
BOOL fn_80215634(NPCEntry * npc);
s32 fn_80215F04(EvtEntry * script, bool isFirstCall);

void fn_80215468(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_802154AC(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    npc->unitWork[9] = 0;
}

void fn_802154C4(NPCEntry * npc)
{
    npc->unitWork[6] = 1;
}

BOOL fn_801B15A8(NPCEntry * npc);
BOOL fn_80215548(NPCEntry * npc);
s32 fn_80215638(EvtEntry * script, bool isFirstCall);
s32 fn_80215750(EvtEntry * script, bool isFirstCall);
s32 fn_80215DF4(EvtEntry * script, bool isFirstCall);

BOOL fn_80215548(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (!fn_801B15A8(npc))
        return fn_801B11C4(npc);
    if (npc->unitWork[7] == 1)
    {
        npc->timerDuration[0] = 2.0f;
        npc->timerElapsed[0] = 0.0f;
        npc->unitWork[7] = 2;
    }
    if (npc->unitWork[7] == 2 && npc->timerDuration[0] >= npc->timerElapsed[0])
        return fn_801B11C4(npc);
    npc->unitWork[7] = 0;
    if (distABf(mario->position.x, mario->position.y, npc->position.x, npc->position.y) < 80.0f &&
        irand(120) == 120)
        return fn_801B11C4(npc);
    return false;
}

// Returns whether the NPC has passed the given point in its direction, along X (2D) or Z (3D)
BOOL fn_80215634(NPCEntry * npc)
{
    return fn_801B1944(npc);
}

s32 fn_80215638(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = evtGetValue(script, args[0]);
    f32 z = evtGetValue(script, args[1]);
    s32 result = 0;
    if (npc->flippedTo3d == 0)
    {
        if (npc->axisMovementUnit == 1)
        {
            if (npc->position.x > x)
                result = 1;
        }
        else
        {
            if (npc->position.x < x)
                result = 1;
        }
    }
    else
    {
        if (npc->axisMovementUnit == 1)
        {
            if (npc->position.z > z)
                result = 1;
        }
        else
        {
            if (npc->position.z < z)
                result = 1;
        }
    }
    evtSetValue(script, args[2], result);
    return EVT_RET_CONTINUE;
}

// Returns a random point 150 to 220 units away from the NPC, in 2D exactly right or left
s32 fn_80215750(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 angle = irand(356);
    if (npc->flippedTo3d == 0)
    {
        if (angle > 180.0f && angle < 360.0f)
            angle = 270.0f;
        else
            angle = 90.0f;
    }
    f32 distance = 150.0f + irand(70);
    f32 x = distance * sinf(DEG_TO_RAD(angle));
    f32 z = distance * -cosf(DEG_TO_RAD(angle));
    x += npc->position.x;
    z += npc->position.z;
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) z);
    return EVT_RET_CONTINUE;
}

// Converts an angle and a distance to a movement along X and Z
s32 fn_80215DF4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 dx, dz;
    f32 angle = evtGetValue(script, args[0]);
    f32 distance = evtGetValue(script, args[1]);
    dx = distance * sinf(DEG_TO_RAD(angle));
    dz = distance * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[2], (s32) dx);
    evtSetValue(script, args[3], (s32) dz);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802158A8

s32 fn_80215CFC(EvtEntry * script, bool isFirstCall);

// Returns the angle and the distance from the NPC to Mario, without the height
s32 fn_80215CFC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    Vec3 npcPos;
    npcPos.x = npc->position.x;
    npcPos.y = npc->position.y;
    npcPos.z = npc->position.z;
    if (npc->flippedTo3d == 0)
        marioPos.z = npcPos.z;
    f32 angle = angleABf(npcPos.x, npcPos.z, marioPos.x, marioPos.z);
    f32 distance = distABf(npcPos.x, npcPos.z, marioPos.x, marioPos.z);
    evtSetValue(script, args[0], (s32) angle);
    evtSetValue(script, args[1], (s32) distance);
    return EVT_RET_CONTINUE;
}

s32 fn_80215F04(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->flags_398 |= 0x10000;
    return EVT_RET_BLOCK_WEAK;
}

void fn_802154D0(NPCPart * part, Unk updateArg);
s32 fn_80215F1C(EvtEntry * script, bool isFirstCall);
s32 fn_80215F78(EvtEntry * script, bool isFirstCall);

// Sets bits 1 and 2 of the part's flag2c, except during animations 26 and 27
void fn_802154D0(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    fn_801C14D8(part, updateArg);
    part->flag2c |= 6;
    if (npc->unitWork[9] == 0)
    {
        if (npc->m_Anim.currentAnim == 26)
            part->flag2c &= ~6;
        else if (npc->m_Anim.currentAnim == 27)
            part->flag2c &= ~6;
    }
}

// Returns whether unitWork[2] is 0 or has changed since the last call
s32 fn_80215F1C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 result;
    if (npc->unitWork[2] == 0)
        result = 1;
    else
        result = npc->unitWork[3] != npc->unitWork[2];
    npc->unitWork[3] = npc->unitWork[2];
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

// Returns whether the NPC is more than 40 units off the screen, or in 3D more than 200 units
// away from Mario along X
s32 fn_80215F78(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    s32 result = 0;
    Vec3 screen;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    PSMTXMultVec(cam->viewMtx, &pos, &screen);
    PSMTX44MultVec(cam->projMtx, &screen, &screen);
    screen.x *= cam->viewport[2] / 2.0f;
    screen.y *= cam->viewport[3] / 2.0f;
    screen.x += 304.0f - cam->viewport[2] / 2.0f;
    screen.y += 240.0f - cam->viewport[3] / 2.0f;
    if (screen.x > 344.0f || screen.x < -344.0f)
        result = 1;
    else if (screen.y > 280.0f || screen.y < -280.0f)
        result = 1;
    if (marioCheck3d() == 1 && fabsf(npc->position.x - mario->position.x) > 200.0f)
        result = 1;
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

}
