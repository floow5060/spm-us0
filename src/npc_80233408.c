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

void fn_802340B8(NPCEntry * npc);
s32 fn_802340E0(EvtEntry * script, bool isFirstCall);

s32 fn_80233408(EvtEntry * script, bool isFirstCall);

s32 fn_80233408(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->moveResult = 0;
    npc->unknown_0x42c = 0;
    npc->unknown_0x428 = 0;
    npc->unknown_0x418 = 0;
    npc->moveDuration = 0.0f;
    npc->moveSpeed = 54.0f;
    return EVT_RET_CONTINUE;
}

extern const Vec3 lbl_80340C48;

void fn_80233C9C(NPCEntry * npc);

void fn_80233C9C(NPCEntry * npc)
{
    npc->m_Anim.scale.x = lbl_80340C48.x;
    npc->m_Anim.scale.y = lbl_80340C48.y;
    npc->m_Anim.scale.z = lbl_80340C48.z;
    NPCPart * part = npcGetPartById(npc, 1);
    part->m_Anim.scale.x = lbl_80340C48.x;
    part->m_Anim.scale.y = lbl_80340C48.y;
    part->m_Anim.scale.z = lbl_80340C48.z;
}

extern NPCTribeAnimDef lbl_804A0B58[];
extern NPCTribeAnimDef lbl_804A0BD8[];

void fn_802340B8(NPCEntry * npc)
{
    npc->m_Anim.tribeAnims = lbl_804A0B58;
    if (npc->flag10 & 3)
        npc->m_Anim.tribeAnims = lbl_804A0BD8;
}

s32 fn_802340E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_802340B8((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8023343C
// NOT_DECOMPILED fn_8023381C
// NOT_DECOMPILED fn_80233AB0
// NOT_DECOMPILED fn_80233D08
// NOT_DECOMPILED fn_80233ED0

}
