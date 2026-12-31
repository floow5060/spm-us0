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

#include <spm/npc_8022ca68.h>

extern "C" {

EffEntry * fn_800B3A80(s32 type, f32 x, f32 y, f32 z);
void fn_800B3C5C(EffEntry * entry, s32 evtId, const char * name);
void fn_800B3C68(EffEntry * entry, s32 mode);
void fn_8022C3E8(NPCEntry * npc, NPCPart * part);
void fn_8022DC98(NPCEntry * npc);
s32 fn_8022DCE0(EvtEntry * script, bool isFirstCall);
s32 fn_8022DD3C(EvtEntry * script, bool isFirstCall);
s32 fn_8022DD80(EvtEntry * script, bool isFirstCall);
s32 fn_8022DDC0(EvtEntry * script, bool isFirstCall);

void fn_8022DC98(NPCEntry * npc)
{
    if (npc->unitWork[1] != 0)
    {
        fn_800B3C68((EffEntry *) npc->unitWork[1], 0);
        npc->unitWork[1] = 0;
    }
}

s32 fn_8022DCE0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = fn_800B3A80(0, npc->position.x, npc->position.y, npc->position.z);
    fn_800B3C5C(effect, -1, npc->name);
    npc->unitWork[1] = (s32) effect;
    return EVT_RET_CONTINUE;
}

s32 fn_8022DD3C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCPart * part = npcGetPartById((NPCEntry *) script->ownerNPC, 1);
    fn_8022C3E8((NPCEntry *) script->ownerNPC, part);
    return EVT_RET_CONTINUE;
}

s32 fn_8022DD80(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCPart * part = npcGetPartById((NPCEntry *) script->ownerNPC, 11);
    if (part != NULL)
        part->flag2c |= 6;
    return EVT_RET_CONTINUE;
}

s32 fn_8022DDC0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    EvtScriptCode result = args[1];
    NPCPart * part = npcGetPartById((NPCEntry *) script->ownerNPC, 1);
    f32 scale = 1.0f - 0.7f * (1.0f - part->m_Anim.scale.x);
    evtSetFloat(script, result, value * scale);
    return EVT_RET_CONTINUE;
}

s32 fn_8022DE60(EvtEntry * script, bool isFirstCall);

// Moves the effect of part 9 along with the NPC
s32 fn_8022DE60(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 9);
    if (part != NULL && part->work[0] != 0)
        moveEffectToFront(npc, (EffEntry *) part->work[0]);
    return EVT_RET_CONTINUE;
}

}
