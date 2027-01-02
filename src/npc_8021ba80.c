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
#include <spm/npc_ninja.h>
#include <evt_cmd.h>

extern "C" {

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
f32 fn_801C2834(NPCEntry * npc);
void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBE88(NPCEntry * npc);
void fn_801E2E80(NPCEntry * npc);
void fn_8021BBAC(NPCEntry * npc);
void fn_8021BC38(NPCEntry * npc);
void fn_8021BC48(NPCEntry * npc);
void fn_8021BC60(NPCEntry * npc);
s32 fn_8021C9F4(EvtEntry * script, bool isFirstCall);
void fn_8021CA0C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8021CA98(NPCEntry * npc);
void fn_8021CA9C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8021CB28(NPCEntry * npc);
void fn_8021CB2C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8021CBB8(NPCEntry * npc);
s32 fn_8021CBBC(EvtEntry * script, bool isFirstCall);
s32 fn_8021CC48(EvtEntry * script, bool isFirstCall);
// Ends the two scripts of the NPC
static inline void deleteScripts(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
    if (npc->unitWork[1] != 0)
    {
        evtDeleteID(npc->unitWork[1]);
        npc->unitWork[1] = 0;
    }
}

// Ends the scripts and the NPC in unitWork[9]
void fn_8021BBAC(NPCEntry * npc)
{
    deleteScripts(npc);
    if (npc->unitWork[9] != 0)
    {
        NPCEntry * other = npcIdToPtr(npc->unitWork[9]);
        if (other != NULL && other->unitWork[5] == 0)
        {
            other->unitWork[5] = 0; // already 0, but the original stores it again
            fn_801A9F04(other);
        }
    }
}

void fn_8021BC38(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

void fn_8021BC48(NPCEntry * npc)
{
    if ((u32) npc->unitWork[10] != 0xffffffff)
        spsndSFXOff(npc->unitWork[10]);
}

// Saves the distance to the player and starts a timer of 3 seconds
void fn_8021BC60(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (npc->unitWork[3] == 0)
    {
        npc->timerDuration[0] = 3.0f;
        npc->timerElapsed[0] = 0.0f;
        f32 z = npc->position.z;
        f32 y = npc->position.y;
        f32 x = npc->position.x;
        npc->unitWork[11] = (s32) (x - mario->position.x);
        npc->unitWork[12] = (s32) (y - mario->position.y);
        npc->unitWork[13] = (s32) (z - mario->position.z);
        npc->unitWork[3] = 2;
    }
}

s32 fn_8021C9F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x6d4 = fn_801E2E80;
    return EVT_RET_CONTINUE;
}

static inline void startReaction(NPCEntry * npc)
{
    npc->unitWork[8] = 1;
    deleteScripts(npc);
}

void fn_8021CA0C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    startReaction(npc);
    fn_801CAEE0(npc, part, pos);
}

void fn_8021CA98(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

void fn_8021CA9C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    startReaction(npc);
    fn_801CB814(npc, part, pos);
}

void fn_8021CB28(NPCEntry * npc)
{
    fn_801CB9C4(npc);
}

void fn_8021CB2C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    startReaction(npc);
    fn_801CBCA4(npc, part, pos);
}

void fn_8021CBB8(NPCEntry * npc)
{
    fn_801CBE88(npc);
}

// Shows an explosion and turns off part 1
s32 fn_8021CBBC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    fn_800C7B40(0, npc->position.x, npc->position.y + 0.5f * fn_801C2834(npc),
                npc->position.z + 2.0f, 2.0f);
    part->hitFlags |= 0x80000800;
    part->flag2c |= 6;
    return EVT_RET_CONTINUE;
}

// Turns part 1 on again
s32 fn_8021CC48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCPart * part = npcGetPartById((NPCEntry *) script->ownerNPC, 1);
    part->hitFlags &= ~0x80000800;
    part->flag2c &= ~6;
    return EVT_RET_CONTINUE;
}

s32 ninjoe_bomb_calc_chance(NPCEntry * attacker, NPCPart * part, s32 originalDamageType,
                            s32 damageType, s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) power;
    NPCEntry * npc = part->owner;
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
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 29:
        case 30:
        {
            if (flags & 0xE00000)
                return 4;
            if ((s32) npc->hp <= 0)
                return 4;
            if (npc->moveMode != NPC_MOVE_WALK)
                return 4;
            if (npc->unitWork[7])
                return 3;
            NPCEntry * bomb = npcIdToPtr(npc->unitWork[9]);
            if (bomb == NULL)
                return 4;
            if (npc->unknown_0x620 && npc->stunTime > 0.0f)
                return 4;
            if (bomb->unitWork[1])
                return 4;
            if (irand(99) >= 25)
                return 4;
            npc->unitWork[7] = 1;
            npc->flag8 &= ~0x800;
            npc->flags_398 |= 1;
            return 1;
        }
        default:
            return 4;
    }
}

s32 fn_8021BEEC(EvtEntry * script, bool isFirstCall);
s32 fn_8021C218(EvtEntry * script, bool isFirstCall);
s32 fn_8021C4C0(EvtEntry * script, bool isFirstCall);

s32 fn_8021BEEC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 angle = npc->unitWork[10];
    if (npc->flippedTo3d)
    {
        angle += irand(180);
        angle = reviseAngle(angle);
    }
    npc->unitWork[10] = (s32) angle;
    return EVT_RET_CONTINUE;
}

s32 fn_8021C218(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 angle = npc->unitWork[10];
    if (npc->flippedTo3d)
    {
        angle += irand(180);
        angle = reviseAngle(angle);
    }
    npc->unitWork[10] = (s32) angle;
    return EVT_RET_CONTINUE;
}

s32 fn_8021C4C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWork[10] = (s32) reviseAngle(180.0f + npc->unitWork[10]);
    return EVT_RET_CONTINUE;
}

s32 fn_8021BD04(EvtEntry * script, bool isFirstCall);

// LW(10) reports the timer result. LW(1) caches the last animation ID.
s32 fn_8021BD04(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unitWork[5] != 0)
        return EVT_RET_CONTINUE;

    if (script->lw[0] == 0)
    {
        switch (npc->tribeId)
        {
            case 211:
                npc->timerDuration[0] = 2.0f + frand(2.0f);
                break;
            case 214:
                npc->timerDuration[0] = 1.5f + frand(1.5f);
                break;
            case 217:
            case 220:
                npc->timerDuration[0] = 1.0f + frand(1.0f);
                break;
        }
        npc->timerElapsed[0] = 0.0f;
        script->lw[1] = -1;
        script->lw[0] = 1;
    }

    s32 animId = npc->unitWork[6];
    if (script->lw[1] != animId)
    {
        if (npcSetAnim(npc, animId, 1))
            fn_801C144C(npc, 1);
    }
    script->lw[1] = animId;
    script->lw[10] = 0;
    if (npc->unitWork[4] == 0)
        npc->timerElapsed[0] = 0.0f;
    if (npc->timerDuration[0] <= npc->timerElapsed[0])
    {
        switch (npc->tribeId)
        {
            case 211:
                npc->timerDuration[0] = 1.0f + frand(2.0f);
                break;
            case 214:
                npc->timerDuration[0] = 0.8f + frand(1.7f);
                break;
            case 217:
            case 220:
                npc->timerDuration[0] = 0.6f + frand(1.4f);
                break;
        }
        npc->timerElapsed[0] = 0.0f;
        if (npc->unitWork[3] == 1)
            script->lw[10] = 1;
        else
            script->lw[10] = 2;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8021BFA8(EvtEntry * script, bool isFirstCall);

// Pick a point and scale for the current tribe.
s32 fn_8021BFA8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 scale = 100.0f;
    s32 useFixedAngle = evtGetValue(script, args[0]);
    s32 choice = npc->unitWork[4] != 0 ? irand(2) : 0;
    if (useFixedAngle != 0)
        choice = 0;
    Vec3 target, marioPos, pos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    if (!npc->flippedTo3d)
        marioPos.z = pos.z;
    f32 distance;
    f32 angle = angleABf(pos.x, pos.z, marioPos.x, marioPos.z);
    if (choice == 0)
        angle = npc->unitWork[10];
    distance = irand(200) + 100;
    target.x = npc->position.x;
    target.y = npc->position.y;
    target.z = npc->position.z;
    f32 x = target.x + distance * sinf(DEG_TO_RAD(angle));
    f32 y = target.y;
    f32 z = target.z + distance * -cosf(DEG_TO_RAD(angle));
    switch (npc->tribeId)
    {
        case NPC_NINJOE:
            scale = 100.0f;
            break;
        case NPC_NINJOHN:
            scale = 125.0f;
            break;
        case NPC_NINJERRY:
            scale = 150.0f;
            break;
        case NPC_DARK_NINJOE:
            scale = 150.0f;
            break;
    }
    evtSetValue(script, args[1], (s32) x);
    evtSetValue(script, args[2], (s32) y);
    evtSetValue(script, args[3], (s32) z);
    evtSetFloat(script, args[4], scale);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8021C2D4
// NOT_DECOMPILED fn_8021C52C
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
    child->elapsedTicks = 0;
}

s32 fn_8021C72C(EvtEntry * script, bool isFirstCall);

s32 fn_8021C72C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    NPCEntry * npc = npcIdToPtr(id);
    if (isFirstCall)
    {
        if (npc == NULL)
            return EVT_RET_CONTINUE;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        initChildSetup(setup, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_NINJOE)
            templateId = 193;
        else if (npc->tribeId == NPC_NINJOHN)
            templateId = 261;
        else if (npc->tribeId == NPC_NINJERRY)
            templateId = 264;
        else
            templateId = 390;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        npc->unitWork[9] = child->id;
        child->unitWork[3] = npc->id;
        child->unitWork[5] = 0;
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

s32 fn_8021C8D4(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);

// A second NPC can take the target's place when caught.
s32 fn_8021C8D4(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart)
{
    *target = npc;
    *targetPart = part;
    if (npc->moveMode != NPC_MOVE_WALK)
        return 2;
    if (npc->unknown_0x620 != 0 && npc->stunTime > 0.0f)
        return 2;
    if (irand(99) > 25)
        return 2;
    NPCEntry * other = npcIdToPtr(npc->unitWork[9]);
    if (other != NULL)
    {
        NPCPart * otherPart = npcGetPartById(other, 1);
        npc->flags_398 |= 1;
        npc->unitWork[11] = 1;
        other->position.x = npc->position.x;
        other->position.y = npc->position.y;
        other->position.z = npc->position.z;
        other->unitWork[2] = 1;
        other->unitWork[1] = 1;
        other->unitWork[5] = 1;
        other->flippedTo3d = npc->flippedTo3d;
        other->m_Anim.flags &= ~0x80;
        otherPart->flag2c &= ~6;
        *target = other;
        *targetPart = otherPart;
    }
    return 2;
}

// NOT_DECOMPILED fn_8021CC94
// NOT_DECOMPILED fn_8021D168

}
