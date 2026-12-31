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

s32 fn_80215240(EvtEntry * script, bool isFirstCall);

// Return a target from unitWork[3..5] and a value proportional to the distance.
// Mode 0 moves it by half the distance along X (2D) or Z (3D), all other modes along Y.
s32 fn_80215240(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = npc->unitWork[3];
    f32 y = npc->unitWork[4];
    f32 z = npc->unitWork[5];
    f32 mode = evtGetValue(script, args[0]);
    f32 distance = evtGetValue(script, args[1]);
    f32 delta;
    if (mode == 0.0f)
    {
        if (npc->flippedTo3d == 0)
        {
            delta = (x + (distance / 2.0f) * npc->axisMovementUnit) - npc->position.x;
            x = npc->position.x + delta;
        }
        else
        {
            delta = (z + (distance / 2.0f) * npc->axisMovementUnit) - npc->position.z;
            z = npc->position.z + delta;
        }
    }
    else
    {
        delta = (y + (distance / 2.0f) * npc->unitWork[2]) - npc->position.y;
        y = npc->position.y + delta;
    }
    s32 steps = (s32) fabsf(delta);
    evtSetValue(script, args[2], (s32) x);
    evtSetValue(script, args[3], (s32) y);
    evtSetValue(script, args[4], (s32) z);
    evtSetValue(script, args[5], steps * 26);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80215464

}
