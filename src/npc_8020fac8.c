/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/system.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {


s32 fn_8020FAC8(EvtEntry * script, bool isFirstCall);

s32 fn_8020FAC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 target;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    if (!npc->flippedTo3d)
        target.z = pos.z;
    f32 angle = angleABf(pos.x, pos.z, target.x, target.z);
    if (!npc->flippedTo3d)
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
    return EVT_RET_CONTINUE;
}

}
