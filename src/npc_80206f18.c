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
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/item_data_ids.h>
#include <evt_cmd.h>

extern "C" {

extern NPCTribeAnimDef lbl_80456EF0[50];
extern NPCTribeAnimDef lbl_80457080[50];
void fn_80206F18(NPCEntry * npc);
void fn_80207088(NPCEntry * npc);
s32 fn_802070CC(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_802070E8(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
void fn_80207170(NPCEntry * npc);

void fn_80206F18(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 5);
    if (npc->axisMovementUnit > 0)
    {
        if (part->m_Anim.tribeAnims != lbl_80457080)
        {
            part->m_Anim.tribeAnims = lbl_80457080;
            func_801c01a8(part, part->m_Anim.currentAnim, 1);
        }
    }
    else
    {
        if (part->m_Anim.tribeAnims != lbl_80456EF0)
        {
            part->m_Anim.tribeAnims = lbl_80456EF0;
            func_801c01a8(part, part->m_Anim.currentAnim, 1);
        }
    }
}

void fn_80207088(NPCEntry * npc)
{
    if (npc->unitWork[1] != 0)
    {
        effDelete((EffEntry *) npc->unitWork[1]);
        npc->unitWork[1] = 0;
    }
}

s32 fn_802070CC(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) damageType;
    (void) power;
    (void) flags;
    return part->owner->unitWork[4] != 0 ? 3 : 4;
}

s32 fn_802070E8(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    NPCEntry * npc = part->owner;
    if (npc->tribeId != NPC_BROBOT_LTYPE)
        return 4;
    if (power <= 0)
    {
        switch (damageType)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 36:
                if (!(flags & 0x800800) && npc->moveMode == NPC_MOVE_WALK)
                    return 1;
                break;
        }
    }
    return 4;
}

void fn_80207170(NPCEntry * npc)
{
    fn_801C91C4(&npc->m_Anim);
}

void fn_80206FA0(NPCEntry * npc);

static inline void stopPartEffect(s32 & slot)
{
    if (slot != 0)
    {
        effSoftDelete((EffEntry *) slot);
        slot = 0;
    }
}

void fn_80206FA0(NPCEntry * npc)
{
    stopPartEffect(npc->unitWork[9]);
    stopPartEffect(npc->unitWork[10]);
    stopPartEffect(npc->unitWork[11]);
    stopPartEffect(npc->unitWork[12]);

    NPCPart * part = npcGetPartById(npc, 2);
    if (part->work[2])
        evtDeleteID(part->work[2]);
    part = npcGetPartById(npc, 1);
    if (part && part->work[12])
    {
        if (evtCheckID(part->work[12]))
            evtDeleteID(part->work[12]);
        part->work[12] = 0;
    }
}

}
