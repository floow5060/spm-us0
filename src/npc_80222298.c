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


s32 fn_80222298(EvtEntry * script, bool isFirstCall);

// Turns the NPC towards Mario
s32 fn_80222298(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->flippedTo3d == 0)
    {
        npc->axisMovementUnit = npc->position.x < mario->position.x ? 1 : -1;
        npc->moveAngle = npc->axisMovementUnit > 0 ? 90.0f : 270.0f;
    }
    else
    {
        npc->axisMovementUnit = npc->position.z < mario->position.z ? 1 : -1;
        npc->moveAngle = npc->axisMovementUnit > 0 ? 180.0f : 0.0f;
    }
    return EVT_RET_CONTINUE;
}

}
