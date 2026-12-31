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


s32 fn_80204664(EvtEntry * script, bool isFirstCall);
s32 fn_80204714(EvtEntry * script, bool isFirstCall);
s32 fn_80204898(EvtEntry * script, bool isFirstCall);

// Turns the NPC towards Mario
s32 fn_80204664(EvtEntry * script, bool isFirstCall)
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

// Limits an angle to at most the given width above or below the horizontal
s32 fn_80204714(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 high = 180.0f;
    f32 low = 0.0f;
    f32 angle = evtGetFloat(script, args[0]);
    f32 width = evtGetFloat(script, args[1]);
    EvtScriptCode out = args[2];
    f32 bound = 90.0f - width;
    if (npc->flippedTo3d == 1)
    {
        low = 90.0f;
        high = 270.0f;
        bound += 90.0f;
    }
    bound = reviseAngle(bound);
    if (angle < bound && angle >= low)
    {
        evtSetFloat(script, out, bound);
        return EVT_RET_CONTINUE;
    }
    bound = reviseAngle(bound + 2.0f * width);
    if (angle > bound && angle < high)
    {
        evtSetFloat(script, out, bound);
        return EVT_RET_CONTINUE;
    }
    // Check the opposite direction after rotating the bound by 180 degrees.
    bound = reviseAngle(bound + 180.0f);
    if (angle > bound && angle < low)
    {
        evtSetFloat(script, out, bound);
        return EVT_RET_CONTINUE;
    }
    bound = reviseAngle(bound - 2.0f * width);
    if (angle < bound && angle >= high)
        evtSetFloat(script, out, bound);
    return EVT_RET_CONTINUE;
}

// Returns the angle from the NPC to the middle of Mario in the x-y plane
s32 fn_80204898(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 angle = (s32) angleABf(npc->position.x, npc->position.y, mario->position.x,
                              mario->position.y + 0.5f * mario->hitboxHeight);
    evtSetValue(script, script->pCurData[0], angle);
    return EVT_RET_CONTINUE;
}

}
