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

void fn_80230E94(NPCEntry * npc);

void fn_80230E94(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    if (npc->unitWork[5] != -1)
    {
        spsndSFXOff(npc->unitWork[5]);
        npc->unitWork[5] = -1;
    }
}

// Part hitboxes depend on whether the owner is playing animation 27.
void fn_80230FA8(NPCPart * part, Unk updateArg);
void fn_80231014(NPCPart * part, Unk updateArg);
void fn_8023107C(NPCPart * part, Unk updateArg);
void fn_802310DC(NPCPart * part, Unk updateArg);

void fn_80230FA8(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    fn_801C14D8(part, updateArg);
    if (npc->unitWork[0] == 0)
    {
        if (npc->m_Anim.currentAnim != 27)
            part->hitFlags |= 4;
        else
            part->hitFlags &= ~4;
    }
}

void fn_80231014(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    fn_801C14D8(part, updateArg);
    if (npc->m_Anim.currentAnim != 27)
    {
        part->hitboxScale.x = 30.0f;
        part->positionDelta.x = 0.0f;
    }
    else
    {
        part->hitboxScale.x = 18.0f;
        part->positionDelta.x = 8.0f;
    }
}

void fn_8023107C(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    fn_801C14D8(part, updateArg);
    if (npc->m_Anim.currentAnim != 27)
        part->flag2c |= 6;
    else
        part->flag2c &= ~6;
}

void fn_802310DC(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    fn_801C14D8(part, updateArg);
    if (npc->m_Anim.currentAnim != 27)
        part->flag2c &= ~6;
    else
        part->flag2c |= 6;
}

void fn_80230EE4(NPCEntry * npc);

void fn_80230EE4(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    if (npc->moveMode == NPC_MOVE_WALK && npc->unknown_0x38c == 1)
    {
        npc->unitWork[3] = 1;
        npc->flag8 &= ~0x800;
        npc->flags_398 |= 0x20000;
    }
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 0);
    typedef void (*HitCallback)(NPCEntry *, NPCPart *);
    HitCallback callback = (HitCallback) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
}

}
