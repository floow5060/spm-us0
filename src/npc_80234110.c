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
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_801E2E58(NPCEntry * npc);
s32 fn_80234110(EvtEntry * script, bool isFirstCall);
s32 fn_80234160(EvtEntry * script, bool isFirstCall);
void fn_802342B0(NPCEntry * npc);
void fn_80234338(NPCPart * part);

s32 fn_80234110(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], fn_801E2E58(npc));
    return EVT_RET_CONTINUE;
}

s32 fn_80234160(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWork[1] = npc->unknown_0x40c != NULL;
    return EVT_RET_CONTINUE;
}

void fn_802342B0(NPCEntry * npc)
{
    if (npc->flippedTo3d == 0)
    {
        npc->flippedTo3d = 1;
        npc->flipAngle = 270.0f;
        npc->moveAngle = reviseAngle(npc->moveAngle - 90.0f);
    }
    else if (npc->flippedTo3d == 1)
    {
        npc->flippedTo3d = 0;
        npc->flipAngle = 0.0f;
        npc->moveAngle = reviseAngle(npc->moveAngle - 90.0f);
    }
}

void fn_80234338(NPCPart * part)
{
    NPCPart * prev = part->prevPart;
    f32 offset = -part->owner->axisMovementUnit * (prev->hitboxScale.x + part->hitboxScale.x) /
                 2.0f;
    part->position.x = prev->position.x;
    part->position.y = prev->position.y;
    part->position.z = prev->position.z;
    part->position.x += offset;
}

// NOT_DECOMPILED fn_80234180
// NOT_DECOMPILED fn_8023421C

}
