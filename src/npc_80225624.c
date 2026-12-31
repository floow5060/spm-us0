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

s32 fn_80225624(EvtEntry * script, bool isFirstCall);

// Returns the angle and the distance from the NPC to Mario, without the height
s32 fn_80225624(EvtEntry * script, bool isFirstCall)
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

s32 fn_8022571C(EvtEntry * script, bool isFirstCall);

// Set the facing direction and return the X and Z movement.
s32 fn_8022571C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    f32 dx, dz;
    f32 distance;
    f32 angle = evtGetValue(script, args[0]);
    distance = evtGetValue(script, args[1]);
    dx = distance * sinf(DEG_TO_RAD(angle));
    dz = distance * -cosf(DEG_TO_RAD(angle));
    if (npc->flippedTo3d == 0)
    {
        if (angle > 180.0f && angle < 360.0f)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    else
    {
        if (angle > 90.0f && angle < 270.0f)
            npc->axisMovementUnit = 1;
        else
            npc->axisMovementUnit = -1;
    }
    evtSetValue(script, args[2], (s32) dx);
    evtSetValue(script, args[3], (s32) dz);
    return EVT_RET_CONTINUE;
}

s32 fn_802258A0(EvtEntry * script, bool isFirstCall);

s32 fn_802258A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    s32 result = 0;
    if (!(mario->dispFlags & MARIO_DISP_FLAG_FLORO_SPROUT))
        result = 1;
    if (npc->unitWork[4] != 0)
        result = 1;
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

}
