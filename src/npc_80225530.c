/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_npc.h>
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

typedef void (NpcPartCallback)(NPCEntry * npc, NPCPart * part);

s32 fn_80225530(EvtEntry * script, bool isFirstCall);
void fn_8022555C(NPCEntry * npc);
void fn_8022556C(NPCEntry * npc);

s32 fn_80225530(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    fn_801C91EC(&npc->m_Anim);
    return EVT_RET_CONTINUE;
}

void fn_8022555C(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

// Damages the player at the position of part 1, then calls the NPC's function for key 12
void fn_8022556C(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    if (npc->unknown_0x38c == 1)
    {
        npc->unitWork[3] = 1;
        npc->flag8 &= ~0x800;
        npc->flags_398 |= 0x20000;
    }
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 0);
    NpcPartCallback * callback = (NpcPartCallback *) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
}

}
