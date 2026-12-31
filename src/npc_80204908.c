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

typedef void (NpcPartCallback)(NPCEntry * npc, NPCPart * part);

void fn_801BBB80(NPCEntry * npc, s32 damageType);
BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB580(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBC5C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80204AF4(NPCEntry * npc);
void fn_80204B90(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80204BD0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_80204C68(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_80204CA8(NPCEntry * npc, s32 mode);

void fn_80204AF4(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 4);
    NpcPartCallback * callback = (NpcPartCallback *) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
    npc->moveSpeed = 0.0f;
    fn_801BBB80(npc, 0);
}

void fn_80204B90(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CB580(npc, part, pos);
    npc->moveSpeed = 0.0f;
    fn_801BBB80(npc, 0);
}

void fn_80204BD0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
    npc->unitWork[1] = (s32) reviseAngle(180.0f + npc->unitWork[1]);
    fn_801CBC5C(npc, part, pos);
}

s32 fn_80204C68(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) damageType;
    (void) power;
    (void) flags;
    NPCEntry * npc = part->owner;
    if (npc->moveMode != 12)
        return 2;
    fn_801BBB80(npc, 0);
    return 3;
}

s32 fn_80204CA8(NPCEntry * npc, s32 mode)
{
    NPCPart * part = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc) != 0);
    if (part == NULL)
        return 0;
    s32 power = part->attackPower;
    if (marioGetPtr()->invincibilityTimer != 0.0f)
        power = 0;
    switch (mode)
    {
        case 0:
        case 1:
        case 2:
            npcDamageMario(npc, part, &part->position, 12, power, 0);
            npc->flag8 |= 8;
            return 1;
    }
    return 0;
}

f32 fn_801C2834(NPCEntry * npc);

static inline void initChildSetup(MiscSetupDataV6 * setup, NPCEntry * parent)
{
    memset(setup, 0, sizeof(*setup));
    setup->unknown_0x04 = 4000;
    setup->unknown_0x08 = 4000;
    setup->unknown_0x50 = (u32) parent->axisMovementUnit;
    setup->unknown_0x54 = (u32) parent->flippedTo3d;
}

static inline void startChildScript(NPCEntry * child)
{
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->unknown_0x42c = 0;
    child->unknown_0x428 = 0;
}


s32 fn_80204908(EvtEntry * script, bool isFirstCall);

s32 fn_80204908(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.x += npc->axisMovementUnit * (0.2f * fn_801C2824(npc));
        pos.y += 0.3f * fn_801C2834(npc);
        pos.z += 2.0f;
        MiscSetupDataV6 data;
        initChildSetup(&data, npc);
        data.unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_RUFF_PUFF_UNUSED)
            templateId = 325;
        else if (npc->tribeId == NPC_RUFF_PUFF)
            templateId = 326;
        else
            templateId = 358;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, &data);
        if (npc->flippedTo3d == 0)
            child->flag8 |= 0x10000;
        child->unitWork[0] = evtGetValue(script, args[0]);
        child->unitWork[1] = evtGetValue(script, args[1]);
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
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
