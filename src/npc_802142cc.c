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

s32 fn_802142CC(EvtEntry * script, bool isFirstCall);
s32 fn_8021434C(EvtEntry * script, bool isFirstCall);
void fn_80214400(NPCEntry * npc);

s32 fn_802142CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, evtGetValue(script, args[0]));
    f32 step = 180.0f / npc->unknown_0x614;
    step *= npc->deltaSeconds;
    part->m_Anim.rotation.y += step;
    if (part->m_Anim.rotation.y > 360.0f)
    {
        part->m_Anim.rotation.y = 0.0f;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_8021434C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 result;
    switch (evtGetValue(script, args[0]))
    {
        case 3:
            result = 1;
            break;
        case 2:
            result = 2;
            break;
        case 1:
            result = 3;
            break;
        case 0:
            if (npc->hitFlags & 0x400000)
                result = 3;
            else
                result = 4;
            break;
        default:
            result = 3;
            break;
    }
    evtSetValue(script, args[1], result);
    return EVT_RET_CONTINUE;
}

void fn_80214400(NPCEntry * npc)
{
    NPCPart * part = npcGetMainPart(npc, false);
    if (part != NULL)
        part->m_Anim.rotation.y = 0.0f;
}

}
