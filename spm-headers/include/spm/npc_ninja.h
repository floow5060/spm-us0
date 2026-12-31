#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/npcdrv.h>
#include <spm/mario.h>

CPP_WRAPPER(spm::npc_ninja)

USING(spm::mario::MarioWork)
USING(spm::npcdrv::NPCPart)
USING(spm::npcdrv::NPCEntry)

// Damage callback 20 receives a full word of flags from npcTakeDamage.
s32 ninjoe_bomb_calc_chance(NPCEntry * attacker, NPCPart * part, s32 originalDamageType,
                            s32 damageType, s32 power, u32 flags);
s32 ninjoe_thoreau_override(NPCEntry *npcEntry, int param_2, int *grabbedNpc, int *grabbedNpcPart);

EVT_DECLARE_USER_FUNC(bomb_damage_mario, 0)


CPP_WRAPPER_END()
