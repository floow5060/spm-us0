/*
    US0 shares floating-point constants from fn_801E1864 through fn_801E2D1C.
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
#include <spm/mario_motion.h>
#include <spm/npcdrv.h>
#include <spm/npc_movement.h>
#include <evt_cmd.h>

extern "C" {

// Names referenced by the NPC event scripts.
extern const char lbl_80338128[] = "target";
extern const char lbl_80338130[] = "kemuri_test";
extern const char lbl_8033813C[] = "SFX_E_DOWN_POINT1";
extern const char lbl_80338150[] = "SFX_E_ENEMY_DIE1";
extern const char lbl_80338164[] = "SFX_E_KICK_KOURA1";
extern const char lbl_80338178[] = "SFX_E_KOURASHOOTER_EXPLO1";

f32 fn_801C2834(NPCEntry * npc);
void fn_801E2E80(NPCEntry * npc);
s32 fn_801E3080(EvtEntry * script, bool isFirstCall);

void fn_800BDE64(s32 type, f32 x, f32 y, f32 z);
void fn_801C7B60(NPCEntry * npc);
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

EffEntry * fn_800D1154(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 unused);
s32 fn_801E1864(EvtEntry * script, bool isFirstCall);

// The collision handler sets the source type and pointer before starting this event.
s32 fn_801E1864(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Mtx34 mtx, translation, rotation;
    Vec3 origin;
    Vec3 offset = {0.0f, 0.0f, 0.0f};
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    switch (npc->unknown_0x30c)
    {
        case 0:
            origin = ((MarioWork *) npc->unknown_0x310)->position;
            break;
        case 1:
            origin = ((MotionEntry *) npc->unknown_0x310)->position;
            break;
        case 2:
            origin = ((NPCEntry *) npc->unknown_0x310)->position;
            break;
    }
    npc->unknown_0x324 = 0;
    switch (npc->unknown_0x30c)
    {
        case 0:
        case 1:
            for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
            {
                if (npc->tribeId == NPC_SHELL_SHOCK_SMALL)
                    part->attackPower = marioCalcDamageToEnemy(14, -1);
                else if (npc->tribeId == NPC_SHELL_SHOCK_LARGE)
                    part->attackPower = marioCalcDamageToEnemy(13, -1);
            }
            break;
        case 2:
            break;
    }

    f32 angle = angleABf(cam->pos.x, cam->pos.z, cam->target.x, cam->target.z);
    PSVECSubtract(&npc->position, &origin, &offset);
    // Project the kick onto the movement axis in camera space.
    PSMTXIdentity(mtx);
    PSMTXTrans(translation, offset.x, offset.y, offset.z);
    PSMTXRotRad(DEG_TO_RAD(reviseAngle(-npc->gravRotation)), rotation, 'z');
    PSMTXConcat(translation, mtx, mtx);
    PSMTXConcat(rotation, mtx, mtx);
    offset.x = mtx[0][3];
    offset.z = mtx[2][3];
    offset.y = 0.0f;

    PSMTXIdentity(mtx);
    PSMTXTrans(translation, offset.x, offset.y, offset.z);
    PSMTXRotRad(DEG_TO_RAD(reviseAngle(-angle)), rotation, 'y');
    PSMTXConcat(translation, mtx, mtx);
    PSMTXConcat(rotation, mtx, mtx);
    offset.x = mtx[0][3];
    offset.y = mtx[1][3];
    offset.z = mtx[2][3];
    if (!camCheck3d(CAM_ID_3D))
    {
        offset.z = 0.0f;
        if (offset.x == 0.0f)
            offset.x = 1.0f;
    }
    else
    {
        offset.x = 0.0f;
        if (offset.z == 0.0f)
            offset.z = 1.0f;
    }

    PSMTXIdentity(mtx);
    PSMTXTrans(translation, offset.x, offset.y, offset.z);
    PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
    PSMTXConcat(translation, mtx, mtx);
    PSMTXConcat(rotation, mtx, mtx);
    offset.x = mtx[0][3];
    offset.y = mtx[1][3];
    offset.z = mtx[2][3];
    npc->moveAngle = angleABf(0.0f, 0.0f, offset.x, offset.z);
    npc->gravity = 1.0f;
    switch (npc->unknown_0x314)
    {
        case 5:
            npc->moveSpeed = 448.0f;
            if (npc->unknown_0x318 != NULL)
                effSoftDelete(npc->unknown_0x318);
            npc->unknown_0x318 = fn_800D1154(0, 0.0f, -1000.0f, 0.0f, 1.0f, 0);
            break;
        case 2:
            npc->moveSpeed = 374.4f;
            npc->gravity = 0.9f;
            break;
        case 6:
            npc->moveSpeed = 288.0f;
            break;
        default:
            npc->moveSpeed = 288.0f;
            break;
    }
    npc->unknown_0x31c = 0;
    npc->spinEffectTime = 0.0f;
    npc->m_Anim.rotation = (Vec3) {0.0f, 0.0f, 0.0f};
    return EVT_RET_CONTINUE;
}

static inline f32 damageAngle(const Vec3 & start, const Vec3 & end)
{
    Vec3 from = start;
    Vec3 to = end;
    if (!marioCheck3d())
        from.z = to.z = 0.0f;
    return reviseAngle(angleABf(from.x, from.z, to.x, to.z));
}

static inline void setKnockback(NPCEntry * npc)
{
    npc->unknown_0x3bc = 360.0f;
    npc->moveSpeed = 240.0f;
}

static inline void applyDamageMovement(NPCEntry * npc)
{
    if (npc->lastAttackedDamageType == 6)
    {
        npc->moveAngle = damageAngle(npc->unknown_0x2c8, npc->unknown_0x2bc);
        setKnockback(npc);
        // Type 6 overrides the first value and reduces horizontal speed.
        npc->unknown_0x3bc = 270.0f;
        npc->moveSpeed *= 0.6f;
        npc->flag10 |= 0x200000;
    }
    if ((npc->flag8 & 0x4000) && npc->lastAttackedDamageType == 2)
    {
        npc->unknown_0x3bc = 0.0f;
        npc->moveSpeed = 0.0f;
        npc->m_Anim.rotation.z = 0.0f;
    }
}

s32 fn_801E1C58(EvtEntry * script, bool isFirstCall);
s32 fn_801E1E9C(EvtEntry * script, bool isFirstCall);

s32 fn_801E1C58(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->moveMode == NPC_MOVE_DEATH_3D)
    {
        camGetPtr(CAM_ID_3D);
        npc->cameraId = 7;
    }
    fn_801C7B60(npc);
    npc->flag8 |= 0xc00000c;
    npc->m_Anim.pivotPoint.y = 0.5f * (npc->tribeScaleY * npc->m_Anim.scale.y);
    if (!(npc->flag8 & 0x4000))
        npc->unknown_0x4b8 = 180.0f;
    npc->unknown_0x3bc = 260.0f;
    if (npc->lastAttackedDamageType == 7)
        npc->unknown_0x3bc = 400.0f;
    if (npc->lastAttackedDamageType == 40)
    {
        MarioWork * mario = marioGetPtr();
        Vec3 from = mario->position;
        Vec3 to = npc->unknown_0x2bc;
        if (!marioCheck3d())
            from.z = to.z = 0.0f;
        npc->unknown_0x3bc = 360.0f;
        npc->moveSpeed = 120.0f;
        npc->moveAngle = reviseAngle(angleABf(from.x, from.z, to.x, to.z));
    }
    if (npc->lastAttackedDamageType == 30)
        npc->unknown_0x3bc = 360.0f;
    if (npc->lastAttackedDamageType == 29)
        npc->unknown_0x3bc = 360.0f;
    if (npc->lastAttackedDamageType == 5)
    {
        setKnockback(npc);
        npc->m_Anim.rotation.z = 0.0f;
    }
    applyDamageMovement(npc);
    fn_801CA820(npc);
    return EVT_RET_CONTINUE;
}

s32 fn_801E1E9C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    fn_801C7B60(npc);
    if ((npc->flagC & 0x400) && npc->lastAttackedDamageType == 10)
        return EVT_RET_CONTINUE;
    npc->flag8 |= 8;
    npc->m_Anim.pivotPoint.y = 0.5f * (npc->tribeScaleY * npc->m_Anim.scale.y);
    npc->unknown_0x3bc = 260.0f;
    if (npc->lastAttackedDamageType == 7)
        npc->unknown_0x3bc = 400.0f;
    if (npc->lastAttackedDamageType == 5)
    {
        setKnockback(npc);
        npc->m_Anim.rotation.z = 0.0f;
    }
    if (npc->lastAttackedDamageType == 30)
        npc->unknown_0x3bc = 360.0f;
    if (npc->lastAttackedDamageType == 29)
        npc->unknown_0x3bc = 360.0f;
    if (npc->lastAttackedDamageType == 10)
    {
        Vec3 from = mario->position;
        Vec3 to = npc->position;
        if (!marioCheck3d())
            from.z = to.z = 0.0f;
        npc->moveAngle = reviseAngle(angleABf(from.x, from.z, to.x, to.z));
        npc->unknown_0x3bc = 240.0f;
        npc->moveSpeed = 130.0f;
    }
    applyDamageMovement(npc);
    return EVT_RET_CONTINUE;
}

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
    s32 i;
    s32 behaviour;
    ItemEntry * item;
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
        if (mario->statusFlags & 0xc00)
            itemId = ITEM_ID_WORLD_COIN_x3;
        else
            itemId = ITEM_ID_WORLD_COIN;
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
    fn_801C88F0((NPCEntry *) script->ownerNPC, 60.0f, part->attackPower);
    return EVT_RET_CONTINUE;
}

double acos(double x);
#define acosf(x) ((f32) acos(x))

bool fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E29CC(EvtEntry * script, bool isFirstCall);
s32 fn_801E2940(EvtEntry * script, bool isFirstCall);
s32 fn_801E2A18(EvtEntry * script, bool isFirstCall);
s32 fn_801E2A70(EvtEntry * script, bool isFirstCall);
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

s32 fn_801E29CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->moveSpeed = 0.0f;
    if (npc->unknown_0x318 != NULL)
    {
        effSoftDelete(npc->unknown_0x318);
        npc->unknown_0x318 = NULL;
    }
    return EVT_RET_CONTINUE;
}

// Hits the NPC with damage type 37, then waits until something else ends the script
s32 fn_801E2A18(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
        fn_801C6E0C(fn_801BD0CC(marioGetPtr(), npc), npc, 37, 0, 0, 0);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_801E2A70(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->alphaScale = 0.0f;
    return EVT_RET_CONTINUE;
}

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
    NPCPart * part = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc));
    if (part == NULL)
        return 0;
    u32 status = 0;
    s32 damage = part->attackPower;
    if (marioGetPtr()->invincibilityTimer)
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
    if (marioGetPtr()->invincibilityTimer)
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
    const f32 degreesPerRadian = 1.0f / DEG_TO_RAD(1.0f);
    f32 dx = b->x - a->x;
    f32 dy = b->y - a->y;
    f32 dz = b->z - a->z;
    f32 x2 = dx * dx;
    f32 y2 = dy * dy;
    f32 z2 = dz * dz;
    f32 xy = x2 + y2;
    f32 squared = z2 + xy;
    if (0.0f == squared)
        return 0;
    *out1 = degreesPerRadian * acosf(dz / sqrtf(squared));
    *out2 = 90.0f;
    if (0.0f != xy)
    {
        f32 distance = sqrtf(xy);
        f32 sign;
        if (dy < 0.0f)
            sign = -1.0f;
        else
            sign = 1.0f;
        *out2 += degreesPerRadian * (sign * acosf(dx / distance));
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

void fn_801E2E80(NPCEntry * npc)
{
    Vec3 delta, pos;
    delta = npc->moveDelta;
    npc->unknown_0x2c8 = npc->unknown_0x2bc;
    npc->unknown_0x2bc = npc->position;
    if (npc->flag46C & 4)
        return;

    projectHorizontalDelta(npc, &delta);

    f32 angle = npc->moveAngle;
    if (npc->flag8 & 4)
        PSVECAdd(&npc->position, &delta, &npc->position);
    else
    {
        pos = npc->position;
        npc->unknown_0x408 = fn_801CDA0C(npc, &pos, delta, &npc->moveAngle, npc->gravRotation);
        if (npc->unknown_0x408)
            npc->position = npc->unknown_0x2bc;
        else
            npc->position = pos;
    }
    if (npc->moveMode == NPC_MOVE_SPIN)
        npc->moveAngle = angle;
}

s32 fn_801E3080(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = evtNpcNameToPtr(script, (const char *) evtGetValue(script, args[0]));
    f32 delta = evtGetFloat(script, args[1]);
    EvtScriptCode result = args[2];
    evtSetValue(script, result, 0);

    HitCheckQuery query;
    query.targetPos.x = npc->position.x;
    query.targetPos.y = npc->position.y + 0.5f * fn_801C2834(npc);
    query.targetPos.z = npc->position.z;
    query.targetDistance = 5.0f + (fabsf(delta) + 0.5f * fn_801C2824(npc));
    query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
    query.userWork = npc;
    if (!npc->flippedTo3d)
    {
        if (delta >= 0.0f)
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    }
    else
    {
        if (delta >= 0.0f)
            query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
    }

    if (hitCheckVecFilter(&query, npc->hitFilter))
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

}
