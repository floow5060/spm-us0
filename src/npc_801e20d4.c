/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/spmario.h>
#include <spm/evt_npc.h>
#include <spm/itemdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>
#include <spm/effdrv.h>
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

void fn_800BDE64(s32 type, f32 x, f32 y, f32 z);
void fn_801C7B60(NPCEntry * npc);
void fn_801C88F0(NPCEntry * npc, s32 power, f32 value);
void fn_801E2248(NPCEntry * npc, s32 itemId, s32 count);
s32 fn_801E20D4(EvtEntry * script, bool isFirstCall);
s32 fn_801E2134(EvtEntry * script, bool isFirstCall);
s32 fn_801E21DC(EvtEntry * script, bool isFirstCall);
s32 fn_801E25E0(EvtEntry * script, bool isFirstCall);
s32 fn_801E2658(EvtEntry * script, bool isFirstCall);
s32 fn_801E2670(EvtEntry * script, bool isFirstCall);
s32 fn_801E2708(EvtEntry * script, bool isFirstCall);
s32 fn_801E2778(EvtEntry * script, bool isFirstCall);
s32 fn_801E2840(EvtEntry * script, bool isFirstCall);
s32 fn_801E2874(EvtEntry * script, bool isFirstCall);
s32 fn_801E28C0(EvtEntry * script, bool isFirstCall);
s32 fn_801E28F4(EvtEntry * script, bool isFirstCall);

s32 fn_801E20D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    if (!(npc->flagC & 0x400))
    {
        fn_801C7B60(npc);
        npc->flag8 |= 8;
        npc->unknown_0x3bc = 200.0f;
        npc->moveSpeed = 130.0f;
    }
    return EVT_RET_CONTINUE;
}

// Turns the NPC upside down around its center
s32 fn_801E2134(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->moveMode == NPC_MOVE_DEATH_3D)
    {
        camGetPtr(CAM_ID_3D); // the original doesn't use the result
        npc->cameraId = 7;
    }
    if (npc->moveMode == NPC_MOVE_DEATH_3D)
        npc->flag8 |= 0xc00000c;
    else
        npc->flag8 |= 0xc000008;
    npc->m_Anim.pivotPoint.y = 0.5f * (npc->tribeScaleY * npc->m_Anim.scale.y);
    npc->m_Anim.rotation.z = 180.0f;
    npc->unknown_0x3bc = 250.0f;
    fn_801CA820(npc);
    return EVT_RET_CONTINUE;
}

// Spins the NPC, 6 turns per second around y and 0.42 backwards around z
s32 fn_801E21DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.rotation.y =
        reviseAngle(npc->m_Anim.rotation.y + 6.0f * (360.0f * npc->deltaSeconds));
    npc->m_Anim.rotation.z =
        reviseAngle(npc->m_Anim.rotation.z - 0.42f * (360.0f * npc->deltaSeconds));
    return EVT_RET_CONTINUE;
}

void fn_800CD750(s32 type, f32 x, f32 y, f32 z, f32 arg4, f32 arg5, f32 arg6, s32 arg7);
EffEntry * fn_800B4468(s32 type, s32 duration, f32 x, f32 y, f32 z);

// Gives the item the direction of gravity of the NPC
static inline void setItemGravity(NPCEntry * npc, ItemEntry * item)
{
    if (npc->gravRotation == 0.0f)
        item->flags |= 0x10000000;
    else if (npc->gravRotation == 90.0f)
        item->flags |= 0x80000000;
    else if (npc->gravRotation == 180.0f)
        item->flags |= 0x20000000;
    else if (npc->gravRotation == 270.0f)
        item->flags |= 0x40000000;
}

// Drops an item, or count coins if there is no item
void fn_801E2248(NPCEntry * npc, s32 itemId, s32 count)
{
    MarioWork * mario = marioGetPtr();
    ItemEntry * item;
    s32 behaviour;
    s32 i;
    if (itemId != 0)
    {
        npc->dropItemId = 0;
        if (mario->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        {
            if (!npc->flippedTo3d)
                behaviour = 15;
            else
                behaviour = 16;
        }
        else
            behaviour = !npc->flippedTo3d ? 10 : 11;
        if (itemId == ITEM_ID_KEY_DAN_KEY || itemId == ITEM_ID_KEY_URA_DAN_KEY)
        {
            behaviour = 1;
            // Each key only exists once
            if (itemCheckForType(itemId))
                return;
            if (pouchCheckHaveItem(itemId))
                return;
        }
        if (itemId == ITEM_ID_KEY_DAN_KEY || itemId == ITEM_ID_KEY_URA_DAN_KEY)
        {
            if (npc->flag46C & 0x80)
            {
                // 30 units closer to the center of the room
                Vec3 offset = npc->position;
                offset.y = 0.0f;
                PSVECNormalize(&offset, &offset);
                PSVECScale(&offset, &offset, 30.0f);
                item = itemEntry(NULL, itemId, behaviour, npc->position.x - offset.x,
                                 npc->position.y, npc->position.z - offset.z, NULL, 0);
            }
            else
            {
                item = itemEntry(NULL, itemId, behaviour, npc->position.x, npc->position.y,
                                 npc->position.z, NULL, 0);
            }
            fn_800CD750(4, npc->position.x, npc->position.y, npc->position.z, 0.0f, -1.0f, 0.0f, 8);
            fn_800B4468(1, 0, npc->position.x, npc->position.y, npc->position.z);
        }
        else
        {
            item = itemEntry(NULL, itemId, behaviour, npc->position.x, npc->position.y,
                             npc->position.z, NULL, 0);
        }
        setItemGravity(npc, item);
    }
    else if (count > 0)
    {
        // Speed Flower and Slow Flower both triple the coins
        itemId = (mario->statusFlags & 0xc00) ? ITEM_ID_WORLD_COIN_x3 : ITEM_ID_WORLD_COIN;
        if (mario->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        {
            if (!npc->flippedTo3d)
                behaviour = 17;
            else
                behaviour = 18;
        }
        else
            behaviour = !npc->flippedTo3d ? 13 : 14;
        for (i = 0; i < count; i++)
        {
            item = itemEntry(NULL, itemId, behaviour, npc->position.x, npc->position.y,
                             npc->position.z, NULL, 0);
            setItemGravity(npc, item);
        }
    }
}

s32 fn_801E25E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 a = evtGetValue(script, args[0]);
    s32 b = evtGetValue(script, args[1]);
    fn_801E2248(evtNpcNameToPtr(script, "me"), a, b);
    return EVT_RET_CONTINUE;
}

s32 fn_801E2658(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    ((NPCEntry *) script->ownerNPC)->flag46C |= 0x80;
    return EVT_RET_CONTINUE;
}

s32 fn_801E2670(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_800BDE64(0, x, 15.0f + y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_801E2708(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = evtNpcNameToPtr(script, (const char *) evtGetValue(script, args[0]));
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x3bc = 260.0f;
    npc->unknown_0x418 = 0;
    npc->unknown_0x420 = 0.0f;
    return EVT_RET_CONTINUE;
}

// Throws the NPC in attacker19 forward and hits it with damage type 20
s32 fn_801E2778(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npc->attacker19;
    npc->attacker19 = NULL;
    other->moveMode = NPC_MOVE_WALK;
    other->attackedDamageType = 20;
    other->hitPower = 99;
    other->hitFlags = 0;
    other->unknown_0x3bc = 60.0f;
    other->moveSpeed = 100.0f;
    other->moveAngle = other->unknown_0x3c0 = npc->moveAngle;
    other->hitTime = gp->time;
    other->unknown_0x418 = 0;
    other->attacker = npc;
    other->unknown_0x340 = npc->id;
    other->unknown_0x300 = 4;
    NPCPart * part = npcGetPartById(other, other->hitPartId);
    npcTakeDamage(NULL, part, other->attackedDamageType, other->hitPower, other->hitFlags, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_801E2840(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->previousMoveMode);
    return EVT_RET_CONTINUE;
}

// Moves the NPC to the current dimension at once
s32 fn_801E2874(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 is3d = camCheck3d(CAM_ID_3D);
    if (npc->flippedTo3d != is3d)
    {
        npc->flippedTo3d = is3d;
        npcFinishFlipInstant(npc);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801E28C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->unknown_0x314);
    return EVT_RET_CONTINUE;
}

s32 fn_801E28F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCPart * part = npcGetMainPart((NPCEntry *) script->ownerNPC, false);
    fn_801C88F0((NPCEntry *) script->ownerNPC, part->attackPower, 60.0f);
    return EVT_RET_CONTINUE;
}

double acos(double x);
#define acosf(x) ((f32) acos(x))

BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E2940(EvtEntry * script, bool isFirstCall);
s32 fn_801E2A18(EvtEntry * script, bool isFirstCall);
s32 fn_801E2A84(EvtEntry * script, bool isFirstCall);
s32 fn_801E2B08(EvtEntry * script, bool isFirstCall);
s32 fn_801E2B48(EvtEntry * script, bool isFirstCall);
s32 fn_801E2B94(NPCEntry * npc, s32 mode);
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status);
s32 fn_801E2D1C(Vec3 * a, Vec3 * b, f32 * out1, f32 * out2);
s32 fn_801E2E58(NPCEntry * npc);

s32 fn_801E2940(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode output = script->pCurData[0];
    evtSetValue(script, output, 0);
    if (npc->unknown_0x314 != 5)
        return EVT_RET_CONTINUE;
    if (npc->unknown_0x408 != NULL)
    {
        evtSetValue(script, output, 1);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801E29CC

// Hits the NPC with damage type 37, then waits until something else ends the script
s32 fn_801E2A18(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
        fn_801C6E0C(fn_801BD0CC(marioGetPtr(), npc) != 0, npc, 37, 0, 0, 0);
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_801E2A70

s32 fn_801E2A84(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode output = script->pCurData[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, output, 1);
    if (!(npc->unknown_0x654 & 2))
        evtSetValue(script, output, 0);
    else
        evtSetValue(script, output, 1);
    return EVT_RET_CONTINUE;
}

// Waits until the player can be controlled again
s32 fn_801E2B08(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (marioKeyOffChk() || marioCtrlOffChk())
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_801E2B48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode output = script->pCurData[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unknown_0x35c & 1)
        evtSetValue(script, output, 1);
    else
        evtSetValue(script, output, 0);
    return EVT_RET_CONTINUE;
}

// For modes 1 and 2, frees the NPC from the player's grip and attacks with its main part, without
// damage while the player is invincible
s32 fn_801E2B94(NPCEntry * npc, s32 mode)
{
    NPCPart * part = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc) != 0);
    if (part == NULL)
        return 0;
    s32 damage = part->attackPower;
    u32 status = 0;
    MarioWork * mario = marioGetPtr();
    if (0.0f != mario->invincibilityTimer)
    {
        damage = 0;
        status |= 0xC;
    }
    switch (mode)
    {
        case 1:
        case 2:
            npcDamageMario(npc, part, &part->position, status, damage, 7);
            npcDropFromCatch(0);
            return 1;
        case 0:
            return 0;
    }
    return 1;
}

// Like fn_801E2B94, but with a given part and status
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status)
{
    if (part == NULL)
        return 0;
    s32 damage = part->attackPower;
    MarioWork * mario = marioGetPtr();
    if (0.0f != mario->invincibilityTimer)
    {
        damage = 0;
        status |= 0xC;
    }
    switch (mode)
    {
        case 1:
        case 2:
            npcDamageMario(npc, part, &part->position, status, damage, 7);
            npcDropFromCatch(0);
            return 1;
        case 0:
            return 0;
    }
    return 1;
}

// Calculates the direction from a to b as two angles in degrees: out1 from the z-axis, out2 around
// it. Returns 0 if both points are equal.
s32 fn_801E2D1C(Vec3 * a, Vec3 * b, f32 * out1, f32 * out2)
{
    f32 dx = b->x - a->x;
    f32 dy = b->y - a->y;
    f32 dz = b->z - a->z;
    f32 xy = dx * dx + dy * dy;
    f32 squared = dz * dz + xy;
    if (0.0f == squared)
        return 0;
    *out1 = 180.0f / PI * acosf(dz / sqrtf(squared));
    *out2 = 90.0f;
    if (0.0f != xy)
    {
        f32 distance = sqrtf(xy);
        *out2 += 180.0f / PI * ((dy < 0.0f ? -1.0f : 1.0f) * acosf(dx / distance));
    }
    return 1;
}

s32 fn_801E2E58(NPCEntry * npc)
{
    s32 result = 0;
    if (npc->moveMode != NPC_MOVE_SPIN && npc->hitPower != 0)
        result = 1;
    return result;
}

}
