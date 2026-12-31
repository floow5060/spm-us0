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
#include <evt_cmd.h>

extern "C" {

f32 fn_801C2834(NPCEntry * npc);
s32 fn_801F7920(EvtEntry * script, bool isFirstCall);
s32 fn_801F7BC8(EvtEntry * script, bool isFirstCall);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
s32 fn_801F76DC(NPCEntry * npc, f32 arg0, f32 arg1);
s32 fn_801F7048(EvtEntry * script, bool isFirstCall);
void fn_801F724C(NPCEntry * npc);
s32 fn_801F7334(EvtEntry * script, bool isFirstCall);
s32 fn_801F7AD8(EvtEntry * script, bool isFirstCall);
void fn_801F7B60(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F7B94(NPCEntry * npc);



// Returns the angle from the NPC to the player. In 2D, the depth is ignored.
s32 fn_801F7048(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 marioPos;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (!npc->flippedTo3d)
        marioPos.z = pos.z;
    evtSetValue(script, args[0], (s32) angleABf(pos.x, pos.z, marioPos.x, marioPos.z));
    return EVT_RET_CONTINUE;
}

// Sets the direction of the NPC by the angle to the player
void fn_801F724C(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (!npc->flippedTo3d)
        marioPos.z = pos.z;
    f32 angle = angleABf(pos.x, pos.z, marioPos.x, marioPos.z);
    if (!npc->flippedTo3d)
    {
        if (angle > 180.0f && angle < 360.0f)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    else
    {
        if (angle > 90.0f && angle < 270.0f)
            npc->axisMovementUnit = 1;
        else
            npc->axisMovementUnit = -1;
    }
}

s32 fn_801F7334(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801F724C((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

// Wait for the projectile to finish spawning before starting its script.
s32 fn_801F7920(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
    marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 0.75f * fn_801C2834(npc);
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_HAMMER_BRO)
            templateId = 199;
        else if (npc->tribeId == NPC_FLIP_HAMMER_BRO)
            templateId = 165;
        else
            templateId = 342;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[0] = (s32) value;
        child->unitWork[1] = npc->axisMovementUnit;
        script->tempS[0] = (s32) child;
        child->flagC |= 0x80000000;
        child->flag8 |= 0x8000;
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

// Returns a point 75 to 150 units away from the NPC, at the angle in unitWork[0]
s32 fn_801F7BC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    f32 angle = npc->unitWork[0];
    EvtScriptCode xOut = args[0];
    EvtScriptCode yOut = args[1];
    EvtScriptCode zOut = args[2];
    f32 distance = 75.0f + frand(75.0f);
    pos.x += distance * sinf(DEG_TO_RAD(angle));
    pos.z += distance * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, xOut, (s32) pos.x);
    evtSetValue(script, yOut, (s32) pos.y);
    evtSetValue(script, zOut, (s32) pos.z);
    return EVT_RET_CONTINUE;
}

s32 fn_801F7AD8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 arg0 = evtGetFloat(script, args[0]);
    f32 arg1 = evtGetFloat(script, args[1]);
    EvtScriptCode result = args[2];
    evtSetValue(script, result, fn_801F76DC(npc, arg0, arg1));
    return EVT_RET_CONTINUE;
}

void fn_801F7B60(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CB814(npc, part, pos);
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
}

void fn_801F7B94(NPCEntry * npc)
{
    fn_801CB9C4(npc);
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
}

typedef void (NpcPartCallback)(NPCEntry * npc, NPCPart * part);

void fn_801BBB80(NPCEntry * npc, s32 damageType);
void fn_801CB580(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBC5C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_801F8790(NPCEntry * npc);
void fn_801F87A4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F8C9C(NPCAfterimage * image, GXColor * color);
s32 fn_801F8CF4(EvtEntry * script, bool isFirstCall);
s32 fn_801F8D14(EvtEntry * script, bool isFirstCall);
void fn_801F8E60(NPCEntry * npc);
void fn_801F8EF8(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F8F30(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_801F8FC8(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);

// The opposite of FLOAT()
static inline f32 decodeFloat(s32 value)
{
    return (value + EVTDAT_FLOAT_BASE) / 1024.0f;
}

s32 fn_801F8790(NPCEntry * npc)
{
    npc->flag8 |= 8;
    return 1;
}

// Turns the NPC back in the first half of its movement
void fn_801F87A4(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
    f32 halfway = npc->moveDuration * 0.5f;
    if (npc->moveElapsed < halfway)
    {
        npc->moveAngle += 180.0f;
        if (npc->moveAngle >= 360.0f)
            npc->moveAngle -= 360.0f;
    }
    fn_801CBC5C(npc, part, pos);
}

// Fades an afterimage from 255 to 55
void fn_801F8C9C(NPCAfterimage * image, GXColor * color)
{
    *color = image->color;
    color->a = (u8) (255.0f - 200.0f * image->elapsed / image->duration);
}

s32 fn_801F8CF4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.afterimageInterval = 0.2f;
    npc->m_Anim.afterimageColorCallback = fn_801F8C9C;
    return EVT_RET_CONTINUE;
}

// Returns the angle from the NPC to the player. In 3D, the sides are limited to the four diagonals.
s32 fn_801F8D14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 marioPos;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (!npc->flippedTo3d)
        marioPos.z = pos.z;
    f32 angle = angleABf(pos.x, pos.z, marioPos.x, marioPos.z);
    if (npc->flippedTo3d == 1)
    {
        if (angle >= 45.0f && angle < 90.0f)
            angle = 45.0f;
        else if (angle >= 90.0f && angle < 135.0f)
            angle = 135.0f;
        else if (angle >= 225.0f && angle < 270.0f)
            angle = 225.0f;
        else if (angle >= 270.0f && angle < 315.0f)
            angle = 315.0f;
    }
    evtSetValue(script, args[0], (s32) angle);
    return EVT_RET_CONTINUE;
}

void fn_801F8E60(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    fn_801BBB80(npc, 0);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 4);
    NpcPartCallback * callback = (NpcPartCallback *) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
}

void fn_801F8EF8(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CB580(npc, part, pos);
    fn_801BBB80(npc, 0);
}

// Reverse the angle stored in event script format.
void fn_801F8F30(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
    f32 angle = decodeFloat(npc->unitWork[2]);
    angle += 180.0f;
    if (angle >= 360.0f)
        angle -= 360.0f;
    npc->unitWork[2] = FLOAT(angle);
    fn_801CBC5C(npc, part, pos);
}

s32 fn_801F8FC8(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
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

// NOT_DECOMPILED fn_801F70FC
// NOT_DECOMPILED fn_801F735C
// Stops the NPC if there is no ground in the given direction. Returns 1 in that case, otherwise 0.
s32 fn_801F76DC(NPCEntry * npc, f32 angle, f32 distance)
{
    f32 radians = DEG_TO_RAD(angle);
    HitCheckQuery query;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.x += distance * sinf(radians);
    pos.z += distance * -cosf(radians);
    pos.y += 5.0f;
    query.targetDistance = 7.0f;
    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
    query.userWork = npc;
    if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        return 0;

    // Once more, further away by a part of the size of the NPC
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.x += (0.45f * fn_801C2824(npc) + distance) * sinf(radians);
    f32 cosAngle = cosf(radians);
    f32 distanceZ = 0.45f * fn_801C2844(npc) + distance;
    pos.z += distanceZ * -cosAngle;
    pos.y += 5.0f;
    query.targetDistance = 7.0f;
    query.targetPos.x = pos.x;
    query.targetPos.y = pos.y;
    query.targetPos.z = pos.z;
    query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
    query.userWork = npc;
    if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        return 0;

    npc->moveResult = 3;
    fn_801C98AC(npc, &npc->moveSound);
    npc->flag46C &= ~0x10;
    return 1;
}

// NOT_DECOMPILED fn_801F7D20
s32 fn_801F808C(EvtEntry * script, bool isFirstCall);
s32 fn_801F81BC(EvtEntry * script, bool isFirstCall);

// Returns whether an NPC is still in use and moves on its own
static inline BOOL isChildActive(NPCEntry * child)
{
    if (!(child->flag8 & 1))
        return false;
    if (child->flag8 & 0x80000000)
        return false;
    if (child->moveMode == NPC_MOVE_GRABBED)
        return false;
    if (child->moveMode == NPC_MOVE_THROWN)
        return false;
    if (child->moveMode == 12)
        return false;
    return true;
}

// Returns how many of the two NPCs in unitWork[2] and unitWork[3] are active
s32 fn_801F808C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 slots[] = {2, 3};
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 count = 0;
    for (u32 i = 0; i < sizeof(slots) / sizeof(slots[0]); i++)
    {
        NPCEntry * child = (NPCEntry *) npc->unitWork[slots[i]];
        if (child != NULL && isChildActive(child))
            count++;
    }
    evtSetValue(script, args[0], count);
    return EVT_RET_CONTINUE;
}

// Takes back the NPCs that are within 20 units and come closer. Returns whether there was one.
s32 fn_801F81BC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 slots[] = {2, 3};
    EvtScriptCode * args = script->pCurData;
    u32 i;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    BOOL found = false;
    for (i = 0; i < sizeof(slots) / sizeof(slots[0]); i++)
    {
        child = (NPCEntry *) npc->unitWork[slots[i]];
        if (child == NULL)
            continue;
        if (!isChildActive(child))
        {
            npc->unitWork[slots[i]] = 0;
            continue;
        }
        f32 distance = !npc->flippedTo3d ?
            fabsf(npc->position.x - child->position.x) :
            distABf(npc->position.x, npc->position.z, child->position.x,
                               child->position.z);
        if (distance > 20.0f)
            continue;
        Vec3 delta, motion;
        PSVECSubtract(&child->position, &npc->position, &delta);
        PSVECSubtract(&child->position, &child->unknown_0x2bc, &motion);
        if (PSVecSquareMag(&motion) == 0.0f)
            continue;
        if (PSVECDotProduct(&delta, &motion) >= 0.0f)
            continue;
        child->flag8 |= 0x80000000;
        found = true;
        npc->unitWork[slots[i]] = 0;
    }
    evtSetValue(script, args[0], found);
    return EVT_RET_CONTINUE;
}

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

s32 fn_801F8388(EvtEntry * script, bool isFirstCall);

s32 fn_801F8388(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
    EvtVar out = args[1];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        if (!npc->flippedTo3d)
            pos.x += 20 * npc->axisMovementUnit;
        else
            pos.z += 20 * npc->axisMovementUnit;
        pos.y += 1.2f * fn_801C2834(npc);
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_BOOMERANG_BRO)
            templateId = 202;
        else if (npc->tribeId == NPC_FLIP_BOOMERANG_BRO)
            templateId = 166;
        else
            templateId = 343;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[0] = FLOAT(value);
        child->unitWork[1] = npc->axisMovementUnit;
        child->flagC |= 0x80000000;
        evtSetValue(script, out, (s32) child);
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
// NOT_DECOMPILED fn_801F85D0
extern NPCPartDef lbl_80436E68[2];

void fn_801F87F0(NPCPart * part, Unk updateArg);

// Moves the part along with animation 25 of the NPC: sideways in 2D, in depth in 3D
void fn_801F87F0(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    f32 t = animPoseGetLoopTimes(npc->m_Anim.m_nPoseId);
    u32 frame = (u32) (60.0f * t);
    part->positionDelta.x = lbl_80436E68[1].positionDelta.x;
    part->positionDelta.y = lbl_80436E68[1].positionDelta.y;
    part->positionDelta.z = lbl_80436E68[1].positionDelta.z;
    if (npc->m_Anim.currentAnim == 25)
    {
        f32 shift;
        if (frame < 15)
        {
            shift = -20.0f * sinf(2.0f * PI * t);
            part->positionDelta.y += 5.0f * sinf(2.0f * PI * t);
        }
        else if (frame < 30)
        {
            shift = -20.0f;
            part->positionDelta.y += 5.0f;
        }
        else if (frame < 40)
        {
            shift = -20.0f + (frame - 30);
            part->positionDelta.y += 5.0f;
        }
        else if (frame < 50)
        {
            shift = -10.0f * cosf(2.0f * PI * ((frame - 40) / 20.0f));
            part->positionDelta.y += 5.0f * cosf(2.0f * PI * ((frame - 40) / 20.0f));
        }
        else
        {
            shift = 10.0f * cosf(2.0f * PI * ((frame - 50) / 40.0f));
            part->positionDelta.y += -5.0f * cosf(2.0f * PI * ((frame - 50) / 40.0f));
        }
        if (!npc->flippedTo3d)
            part->positionDelta.x += shift;
        else
            part->positionDelta.z += shift;
    }
    fn_801C14D8(part, updateArg);
}

s32 fn_801F8A5C(EvtEntry * script, bool isFirstCall);

s32 fn_801F8A5C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        if (!npc->flippedTo3d)
            pos.x += 20 * npc->axisMovementUnit;
        else
            pos.z += 20 * npc->axisMovementUnit;
        pos.y += 18.0f;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_FIRE_BRO)
            templateId = 203;
        else if (npc->tribeId == NPC_FLIP_FIRE_BRO)
            templateId = 167;
        else
            templateId = 344;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[2] = FLOAT(value);
        child->unitWork[3] = npc->axisMovementUnit;
        child->unitWork[4] = FLOAT(npc->position.y);
        child->flagC |= 0x80000000;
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
// NOT_DECOMPILED fn_801F9008

void fn_801F6F38(NPCPart * part, Unk updateArg);

void fn_801F6F38(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    f32 angle = reviseAngle(180.0f + -(f32) npc->unitWork[3]);
    f32 x = 7.0f * sinf(DEG_TO_RAD(angle));
    f32 y = 7.0f * -cosf(DEG_TO_RAD(angle));
    part->positionDelta.x = x;
    part->positionDelta.y = 10.0f + y;
    npc->m_Anim.unknown_0x4c.z = 0.0f;
    if (!npc->flippedTo3d && !marioCheck3d())
        npc->cameraId = 7;
    fn_801C14D8(part, updateArg);
}

}
