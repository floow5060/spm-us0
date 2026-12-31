/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/evt_npc.h>
#include <spm/memory.h>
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

void fn_801C88F0(NPCEntry * npc, s32 power, f32 radius);
s32 fn_80221E8C(EvtEntry * script, bool isFirstCall);
void fn_802220F4(NPCEntry * npc);
s32 fn_802221BC(EvtEntry * script, bool isFirstCall);
s32 fn_802221EC(EvtEntry * script, bool isFirstCall);
s32 fn_8022220C(EvtEntry * script, bool isFirstCall);
s32 fn_80222268(EvtEntry * script, bool isFirstCall);

// Creates a child NPC, stores it in the first free slot and starts its script when it is ready
s32 fn_80221E8C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 45.0f;
        pos.x += 48.0f * npc->axisMovementUnit;
        MiscSetupDataV6 setup;
        memset(&setup, 0, sizeof(setup));
        setup.unknown_0x04 = 4000;
        setup.unknown_0x08 = 4000;
        setup.unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup.unknown_0x54 = (Unk) npc->flippedTo3d;
        setup.unknown_0x58 = 4;
        child = npcEntryFromSetupEnemy(0, &pos, 23, &setup);
        child->flag8 &= ~8;
        child->unitWork[0] = script->id;
        child->unitWork[2] = npc->id;
        evtSetValue(script, args[0], (s32) child->name);
        for (s32 i = 0; i < 10; i++)
        {
            if (npc->unitWork[i + 4] == 0)
            {
                npc->unitWork[i + 4] = (s32) child;
                break;
            }
        }
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
        entry->ownerNPC = child;
        child->unkEvtId = entry->id;
        child->unknown_0x42c = 0;
        child->unknown_0x428 = 0;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_802220EC

// Ends the script in unitWork[0]
void fn_802220F4(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_801BF204(NPCEntry * npc, s32 partId, s32 damageType, s32 * defense, u32 * flags);
s32 fn_80222138(NPCEntry * attacker, NPCPart * part, s32 param_3, s32 damageType,
                s32 power, u32 flags);

// Type 20 callback from npcTakeDamage
s32 fn_80222138(NPCEntry * attacker, NPCPart * part, s32 param_3, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) param_3;
    (void) flags;
    NPCEntry * npc = part->owner;
    s32 defense;
    u32 defenseFlags;
    fn_801BF204(npc, part->id, damageType, &defense, &defenseFlags);
    if (power - defense <= 0 && damageType == 2 && npc->moveMode == NPC_MOVE_WALK)
        return 1;
    return 4;
}

s32 fn_802221BC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801C88F0((NPCEntry *) script->ownerNPC, 2, 60.0f);
    return EVT_RET_CONTINUE;
}

// Waits until attacker18 is clear
s32 fn_802221EC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return ((NPCEntry *) script->ownerNPC)->attacker18 != NULL ? EVT_RET_BLOCK_WEAK
                                                               : EVT_RET_CONTINUE;
}

// Returns the hitbox height of a part
s32 fn_8022220C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 partId = evtGetValue(script, args[0]);
    NPCPart * part = npcGetPartById((NPCEntry *) script->ownerNPC, partId);
    evtSetFloat(script, args[1], part->hitboxScale.y);
    return EVT_RET_CONTINUE;
}

// Returns the id of the running script
s32 fn_80222268(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], script->id);
    return EVT_RET_CONTINUE;
}

}
