/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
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
#include <evt_cmd.h>

extern "C" {

BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * mainPart, u32 status);
void fn_8022B870(NPCEntry * npc, NPCPart * part);
s32 fn_8022B904(NPCEntry * npc, s32 mode);
s32 fn_8022B964(EvtEntry * script, bool isFirstCall);
s32 fn_8022BEAC(EvtEntry * script, bool isFirstCall);
s32 fn_8022C1B8(EvtEntry * script, bool isFirstCall);

// Damages the player at the position of the part
void fn_8022B870(NPCEntry * npc, NPCPart * part)
{
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0x10000, part->attackPower, 0);
    if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && npc->unknown_0x620 == 45 && (s32) npc->hp > 0)
    {
        npc->stunTime = 0.001f;
        npc->flags_398 |= 1;
    }
}

s32 fn_8022B904(NPCEntry * npc, s32 mode)
{
    NPCPart * mainPart = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc) != 0);
    return fn_801E2C64(npc, mode, mainPart, 0x10000);
}

// Writes the unevaluated argument to unitWork[0] of the NPC whose id is in unitWork[1]
s32 fn_8022B964(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = npcIdToPtr(((NPCEntry *) script->ownerNPC)->unitWork[1]);
    if (npc != NULL)
        npc->unitWork[0] = script->pCurData[0];
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8022B9B0

// Clears the id in unitWork[1] if that NPC is gone or has been replaced by one of another tribe
s32 fn_8022BEAC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * owner = (NPCEntry *) script->ownerNPC;
    if (owner->unitWork[1] == 0)
        return EVT_RET_CONTINUE;
    NPCEntry * npc = npcIdToPtr(owner->unitWork[1]);
    if (npc == NULL)
        owner->unitWork[1] = 0;
    else if (npc->tribeId != NPC_POKEY_PROJ)
        owner->unitWork[1] = 0;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8022BF18

// The opposite of FLOAT()
static inline f32 decodeFloat(s32 value)
{
    return (value + EVTDAT_FLOAT_BASE) / 1024.0f;
}

// Moves the NPC along a parabola for 0.4 seconds
s32 fn_8022C1B8(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unknown_0x430 == 0)
        return EVT_RET_BLOCK_WEAK;
    if (isFirstCall)
    {
        npc->unknown_0x42c = 0;
        npc->unknown_0x428 = 0;
        npc->moveElapsed = 0.0f;
        npc->unknown_0x418 = 0;
        npc->moveDuration = 0.4f;
        npc->unitWork[1] = FLOAT(80.0f / npc->moveDuration);
        npc->unitWork[2] = FLOAT(-160.0f / (npc->moveDuration * npc->moveDuration));
    }
    if (npc->moveElapsed > npc->moveDuration)
        return EVT_RET_CONTINUE;
    f32 speed = decodeFloat(npc->unitWork[1]);
    f32 acceleration = decodeFloat(npc->unitWork[2]);
    f32 time = npc->moveElapsed;
    f32 previous = time - npc->deltaSeconds;
    npc->moveDelta.y += speed * (time - previous) +
                        acceleration * 0.5f * (time * time - previous * previous);
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_8022C304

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


extern NPCTribeAnimDef lbl_804894B0[62];

s32 fn_8022BC10(EvtEntry * script, bool isFirstCall);

// Spawn a child, then update the remaining parts and their animation table.
s32 fn_8022BC10(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCTribeAnimDef * anims = lbl_804894B0;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    NPCPart * part = npcGetPartById(npc, 1);
    if (isFirstCall)
    {
        if (npc->unitWork[1] != 0)
            return EVT_RET_CONTINUE;
        if (npc->unitWork[0] == 0)
            return EVT_RET_CONTINUE;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += part->positionDelta.y - 0.25f * part->hitboxScale.y;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId2 == 102)
            templateId = 204;
        else if (npc->tribeId2 == 104)
            templateId = 205;
        else
            templateId = 356;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[0] = 0;
        child->unitWork[3] = npc->unitWork[3];
        script->tempS[0] = (s32) child;
        npc->unitWork[1] = child->id;
        child->flag8 |= 0x4000000;
        if (npc->flippedTo3d == 1)
            child->flipAngle = 270.0f;
        npc->unitWork[0]--;
        switch (npc->unitWork[0])
        {
            case 2:
                npc->m_Anim.tribeAnims = &anims[14];
                part->positionDelta.y -= npcGetPartById(npc, 2)->hitboxScale.y;
                fn_801C1330(npc, 2);
                break;
            case 1:
                npc->m_Anim.tribeAnims = &anims[30];
                part->positionDelta.y -= npcGetPartById(npc, 3)->hitboxScale.y;
                fn_801C1330(npc, 3);
                break;
            case 0:
                npc->m_Anim.tribeAnims = &anims[46];
                part->positionDelta.y -= npcGetPartById(npc, 4)->hitboxScale.y;
                fn_801C1330(npc, 4);
                break;
        }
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
