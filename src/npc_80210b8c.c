/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/hitdrv.h>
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

#define SLOT_MAX 8

typedef struct
{
/* 0x00 */ s32 npcId; // 0 if free
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 radius;
/* 0x14 */ f32 angle; // in degrees, 45 apart at the start
/* 0x18 */ f32 speedFactor;
/* 0x1C */ f32 respawnTime;
/* 0x20 */ s32 onSpawnEvtId; // of the NPC
} NpcWork56DA28Slot;
SIZE_ASSERT(NpcWork56DA28Slot, 0x24)
// An NPC with up to eight others that belong to it. Those have the number of their slot in
// unitWork[0].
typedef struct
{
/* 0x000 */ s32 unknown_0x0;
/* 0x004 */ NpcWork56DA28Slot slots[SLOT_MAX];
/* 0x124 */ NPCEntry * owner;
} NpcWork56DA28;
SIZE_ASSERT(NpcWork56DA28, 0x128)

extern NpcWork56DA28 * lbl_8056DA28;

bool fn_8014A104();
void fn_801C7B60(NPCEntry * npc);
void fn_801CA820(NPCEntry * npc);
void fn_80210B8C(NPCEntry * npc);
s32 fn_80211130(EvtEntry * script, bool isFirstCall);
s32 fn_8021119C(EvtEntry * script, bool isFirstCall);
s32 fn_8021125C(EvtEntry * script, bool isFirstCall);
s32 fn_802112E0(EvtEntry * script, bool isFirstCall);
s32 fn_802113A0(EvtEntry * script, bool isFirstCall);
s32 fn_802113D4(EvtEntry * script, bool isFirstCall);
s32 fn_80211470(EvtEntry * script, bool isFirstCall);
s32 fn_80211990(EvtEntry * script, bool isFirstCall);

void fn_80210B8C(NPCEntry * npc)
{
    if (npc->unitWork[1] != 0)
    {
        evtDeleteID(npc->unitWork[1]);
        npc->unitWork[1] = 0;
        __memFree(HEAP_MAP, lbl_8056DA28);
        lbl_8056DA28 = NULL;
    }
}

s32 fn_80211130(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
    for (s32 i = 0; i < SLOT_MAX; i++)
        lbl_8056DA28->slots[i].speedFactor = value;
    return EVT_RET_CONTINUE;
}

s32 fn_8021119C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    marioGetPtr(); // the original doesn't use the result
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, result, 0);
    if (npc->flippedTo3d == 0 && marioCheck3d())
        return EVT_RET_CONTINUE;
    if (npc->flippedTo3d == 1 && !marioCheck3d())
        return EVT_RET_CONTINUE;
    if (!fn_8014A104())
        return EVT_RET_CONTINUE;
    evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_8021125C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (s32 i = 0; i < SLOT_MAX; i++)
    {
        if (lbl_8056DA28->slots[i].npcId != 0)
        {
            NPCEntry * npc = npcIdToPtr(lbl_8056DA28->slots[i].npcId);
            if (npc != NULL && npc->unitWork[2] == 2)
                npc->unitWork[2] = 0;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_802112E0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (s32 i = 0; i < SLOT_MAX; i++)
    {
        if (lbl_8056DA28->slots[i].npcId != 0)
        {
            NPCEntry * npc = npcIdToPtr(lbl_8056DA28->slots[i].npcId);
            if (npc != NULL)
            {
                lbl_8056DA28->slots[i].npcId = 0;
                npc->unitWork[0] = -1;
                if (npc->unitWork[2] == 0)
                {
                    npc->unitWork[2] = 1;
                    npc->flags_398 |= 1;
                }
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_802113A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork56DA28Slot * slot = &lbl_8056DA28->slots[npc->unitWork[0]];
    npc->position.x = slot->position.x;
    npc->position.y = slot->position.y;
    npc->position.z = slot->position.z;
    return EVT_RET_CONTINUE;
}

s32 fn_802113D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 status = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc->unitWork[0] < 0)
        return EVT_RET_CONTINUE;
    lbl_8056DA28->slots[npc->unitWork[0]].npcId = 0;
    npc->unitWork[0] = -1;
    npc->unitWork[2] = status;
    return EVT_RET_CONTINUE;
}

s32 fn_80211470(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (!npc->flippedTo3d)
    {
        npc->moveMode = NPC_MOVE_DEATH_3D;
        npc->cameraId = CAM_ID_7;
    }
    else
    {
        npc->moveMode = NPC_MOVE_DEATH;
    }
    fn_801C7B60(npc);
    if (npc->lastAttackedDamageType == 29)
        npc->unknown_0x3bc = 360.0f;
    npc->flag8 |= 0xC00000C;
    fn_801CA820(npc);
    return EVT_RET_CONTINUE;
}

s32 fn_80211990(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_8056DA28->unknown_0x0 = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_80210BE8(EvtEntry * script, bool isFirstCall);
void fn_8021103C(NPCEntry * parent, NpcWork56DA28Slot * slot, s32 index);

s32 fn_80210BE8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    lbl_8056DA28 = (NpcWork56DA28 *) __memAlloc(HEAP_MAP, sizeof(NpcWork56DA28));
    memset(lbl_8056DA28, 0, sizeof(NpcWork56DA28));
    lbl_8056DA28->owner = (NPCEntry *) script->ownerNPC;
    lbl_8056DA28->unknown_0x0 = 0;
    for (s32 i = 0; i < SLOT_MAX; i++)
    {
        NpcWork56DA28Slot * slot = &lbl_8056DA28->slots[i];
        slot->speedFactor = 1.0f;
        slot->angle = reviseAngle(-(45.0f * i));
        slot->respawnTime = 8.5f;
    }
    return EVT_RET_CONTINUE;
}

void fn_8021103C(NPCEntry * parent, NpcWork56DA28Slot * slot, s32 index)
{
    Vec3 pos;
    pos.x = slot->position.x;
    pos.y = slot->position.y;
    pos.z = slot->position.z;
    MiscSetupDataV6 setup;
    memset(&setup, 0, sizeof(setup));
    setup.unknown_0x04 = 4000;
    setup.unknown_0x08 = 4000;
    setup.unknown_0x50 = (Unk) parent->axisMovementUnit;
    setup.unknown_0x54 = (Unk) parent->flippedTo3d;
    setup.unknown_0x58 = 0xffffff;
    setup.gravityRotation = parent->gravRotation;
    NPCEntry * npc = npcEntryFromSetupEnemy(0, &pos, 37, &setup);
    slot->npcId = npc->id;
    npc->flippedTo3d = 0;
    npcFinishFlipInstant(npc);
    slot->onSpawnEvtId = npc->onSpawnEvtId;
    npc->unitWork[0] = index;
    npc->unitWork[1] = index;
    npc->unitWork[2] = 0;
    npc->flagC |= 0x800000;
    slot->radius = 0.0f;
}

// NOT_DECOMPILED fn_80211378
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

f32 fn_801C2834(NPCEntry * npc);
s32 fn_80210D04(EvtEntry * script, bool isFirstCall);

s32 fn_80210D04(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 i;
    NPCEntry * parent = (NPCEntry *) script->ownerNPC;
    for (i = 0; i < SLOT_MAX; i++)
    {
        NpcWork56DA28Slot * slot = &lbl_8056DA28->slots[i];
        if (slot->npcId != 0)
        {
            NPCEntry * child = npcIdToPtr(slot->npcId);
            if (child != NULL)
            {
                if (slot->onSpawnEvtId != 0 && !evtCheckID(slot->onSpawnEvtId))
                {
                    slot->onSpawnEvtId = 0;
                    startChildScript(child);
                }
                if (child->flag8 & 0x80000000)
                    child = NULL;
                else if (child->moveMode != NPC_MOVE_WALK_NO_HIT && child->moveMode != NPC_MOVE_WALK)
                    child = NULL;
                if (child == NULL)
                {
                    slot->npcId = 0;
                    slot->respawnTime = 0.0f;
                }
            }
        }
        else if (lbl_8056DA28->unknown_0x0 && parent->moveMode == NPC_MOVE_WALK)
        {
            slot->respawnTime += parent->deltaSeconds;
            if (slot->respawnTime >= 10.0f)
            {
                slot->respawnTime = 0.0f;
                fn_8021103C(parent, slot, i);
            }
        }
    }

    switch (lbl_8056DA28->unknown_0x0)
    {
        case 0:
            break;
        case 1:
            for (i = 0; i < SLOT_MAX; i++)
            {
                NpcWork56DA28Slot * slot = &lbl_8056DA28->slots[i];
                slot->angle = reviseAngle(slot->angle + 90.0f * slot->speedFactor * parent->deltaSeconds);
                if (slot->radius < 50.0f)
                {
                    slot->radius = (f32) (slot->radius + 0.9f * (parent->deltaSeconds *
                                    ((50.0 - slot->radius) * slot->speedFactor)));
                    if (slot->radius >= 50.0f)
                        slot->radius = 50.0f;
                }
                NPCEntry * owner = lbl_8056DA28->owner;
                slot->position.x = owner->position.x;
                slot->position.y = owner->position.y;
                slot->position.z = owner->position.z;
                slot->position.y += 0.5f * fn_801C2834(lbl_8056DA28->owner);
                slot->position.y -= slot->radius * cosf(DEG_TO_RAD(slot->angle));
                f32 offset = slot->radius * sinf(DEG_TO_RAD(slot->angle));
                f32 flip = DEG_TO_RAD(parent->flipAngle);
                slot->position.x += offset * cosf(flip);
                // US0 reads the parent's angle again after updating X.
                flip = DEG_TO_RAD(parent->flipAngle);
                slot->position.z -= offset * sinf(flip);
                NPCEntry * child = npcIdToPtr(slot->npcId);
                if (child != NULL)
                {
                    child->m_Anim.rotation.z = slot->angle;
                    child->m_Anim.rotation.y = parent->flipAngle;
                }
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_802114F4(EvtEntry * script, bool isFirstCall);
s32 fn_802116F4(EvtEntry * script, bool isFirstCall);

// Creates an NPC without a slot at a random point above the player
s32 fn_802114F4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]); // the original does not use the result
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * spawned;
    MiscSetupDataV6 * setup = &data;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = mario->position.x;
        pos.y = mario->position.y;
        pos.z = mario->position.z;
        pos.y = 150.0f + irand(100);
        pos.x += irand(300) - 150.0f;
        pos.z = irand(100) - 50.0f;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        spawned = npcEntryFromSetupEnemy(0, &pos, 37, setup);
        script->tempS[0] = (s32) spawned;
        spawned->flippedTo3d = 0;
        npcFinishFlipInstant(spawned);
        script->tempS[1] = spawned->onSpawnEvtId;
        spawned->unitWork[2] = 7;
        spawned->unitWork[0] = -1;
        spawned->flagC |= 0x800000;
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

// Spawns a hidden NPC in a row above the ground
s32 fn_802116F4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * spawned;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        f32 hitX, hitY, hitZ;
        f32 distance = 500.0f;
        f32 normalX, normalY, normalZ;
        if (hitCheckAttr(pos.x, 1.0f + pos.y, pos.z, 0.0f, -1.0f, 0.0f, 0x20000000,
                         &hitX, &hitY, &hitZ, &distance, &normalX, &normalY, &normalZ))
            pos.y = 80.0f + hitY;
        pos.y += 80.0f; // also after a hit, so 160 above the ground there
        pos.x += 40.0f * (index - 3.5f);
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        spawned = npcEntryFromSetupEnemy(0, &pos, 37, setup);
        script->tempS[0] = (s32) spawned;
        spawned->flippedTo3d = 0;
        npcFinishFlipInstant(spawned);
        script->tempS[1] = spawned->onSpawnEvtId;
        spawned->unitWork[0] = -1;
        spawned->unitWork[1] = index;
        spawned->unitWork[2] = 9;
        spawned->unitWork[3] = (8 - index) * 300;
        spawned->flagC |= 0x800000;
        NPCPart * part = npcGetPartById(spawned, 1);
        part->flag2c |= 6;
        spawned->m_Anim.flags |= 0x80;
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

static inline void setDirectionZ(NPCEntry * npc, const f32 & dx, const f32 & dy)
{
    if (dx == 0.0f && dy == 0.0f)
        npc->m_Anim.rotation.z = 0.0f;
    else
        npc->m_Anim.rotation.z = angleABf(0.0f, 0.0f, dx, dy);
}

s32 fn_80175E3C();
void fn_80211DE8(Vec3 * from, Vec3 * to, Vec3 * out, f32 angle);
s32 fn_802119A4(EvtEntry * script, bool isFirstCall);

s32 fn_802119A4(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mp = marioGetPtr();
    f32 & dx = npc->unitWorkF[4];
    f32 & dy = npc->unitWorkF[5];
    f32 & dz = npc->unitWorkF[6];
    if (isFirstCall)
    {
        script->tempS[1] = 1;
        npc->moveResult = 0;
        Vec3 dir;
        PSVECSubtract(&mp->position, &npc->position, &dir);
        if (PSVecMag(&dir) > 0.0f)
            PSVECNormalize(&dir, &dir);
        else
            dir = (Vec3) {-1.0f, 0.0f, 0.0f};
        dx = npc->unitWorkF[7] = dir.x;
        dy = npc->unitWorkF[8] = dir.y;
        dz = npc->unitWorkF[9] = dir.z;
    }

    if (npc->unknown_0x408)
    {
        npc->moveResult = 1;
        return EVT_RET_CONTINUE;
    }
    if (npc->unknown_0x40c)
    {
        npc->moveResult = 2;
        return EVT_RET_CONTINUE;
    }
    if (!(npc->flag10 & 0x10000000) && !npc->unknown_0x58c && !npc->unknown_0x590)
        script->tempS[1] = 0;
    if (!fn_80175E3C() &&
        ((marioGetPtr()->invincibilityTimer == 0.0f && (npc->flag10 & 0x10000000)) ||
         (npc->unknown_0x58c && !script->tempS[1]) || (npc->unknown_0x590 && !script->tempS[1])))
    {
        npc->moveResult = 9;
        return EVT_RET_CONTINUE;
    }
    if (npc->unknown_0x410)
    {
        npc->moveResult = 10;
        return EVT_RET_CONTINUE;
    }

    Vec3 current = {dx, dy, dz};
    Vec3 target;
    PSVECSubtract(&mp->position, &npc->position, &target);
    if (PSVecMag(&target) > 0.0f)
    {
        PSVECNormalize(&target, &target);
        fn_80211DE8(&current, &target, &target, 0.67f * (0.8f * (90.0f * npc->deltaSeconds)));
    }
    else
        target = (Vec3) {npc->unitWorkF[7], npc->unitWorkF[8], npc->unitWorkF[9]};
    PSVECNormalize(&target, &target);
    npc->unitWorkF[7] = dx;
    npc->unitWorkF[8] = dy;
    npc->unitWorkF[9] = dz;
    dx = target.x;
    dy = target.y;
    dz = target.z;
    npc->moveDelta.x += 200.0f * dx * npc->deltaSeconds;
    npc->moveDelta.y += 200.0f * dy * npc->deltaSeconds;
    npc->moveDelta.z += 200.0f * dz * npc->deltaSeconds;
    npc->m_Anim.unknown_0x8c = reviseAngle(npc->m_Anim.unknown_0x8c + 1800.0f * npc->deltaSeconds);
    npc->m_Anim.unknown_0xcc = 1;
    npc->m_Anim.rotation.x = 0.0f;
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
    {
        setDirectionZ(npc, dx, dy);
        npc->m_Anim.rotation.y = 0.0f;
    }
    else
    {
        setDirectionZ(npc, dx, dy);
        if (dz == 0.0f && dy == 0.0f)
            npc->m_Anim.rotation.y = 0.0f;
        else if (dx == 0.0f)
        {
            npc->m_Anim.rotation.y = 0.0f;
            npc->m_Anim.rotation.x = reviseAngle(-angleABf(0.0f, 0.0f, dz, dy));
        }
        else
        {
            f32 depth = (f32) (dz * (dx / fabs(dx)));
            npc->m_Anim.rotation.y = reviseAngle(-angleABf(0.0f, 0.0f, depth, dy));
        }
    }
    return EVT_RET_BLOCK_WEAK;
}
double acos(double x);

extern const f32 lbl_805745B0; // NaN
extern const f32 lbl_805745B8; // Positive infinity
extern const f32 lbl_805745BC; // Negative infinity

void fn_80211DE8(Vec3 * from, Vec3 * to, Vec3 * out, f32 maxAngle)
{
    if (from->x == to->x && from->y == to->y && from->z == to->z)
    {
        *out = *from;
        return;
    }

    f32 dot = PSVECDotProduct(from, to);
    // US0 compares directly with NaN (always false) and with single-precision epsilon.
    if (lbl_805745B0 == dot || 1.1920929e-7f == dot ||
        lbl_805745B8 == dot || lbl_805745BC == dot)
    {
        *out = *from;
        return;
    }
    if (dot < -1.0f)
        dot = -1.0f;
    if (dot > 1.0f)
        dot = 1.0f;

    f32 angle = 57.29578f * (f32) acos(dot);
    if (angle < 0.0f || angle > 180.0f)
    {
        *out = *from;
        return;
    }
    if (maxAngle >= angle)
    {
        *out = *to;
        return;
    }

    Vec3 axis;
    PSVECCrossProduct(from, to, &axis);
    f32 c = cosf(DEG_TO_RAD(maxAngle));
    f32 s = sinf(DEG_TO_RAD(maxAngle));
    f32 x = axis.x;
    f32 y = axis.y;
    f32 z = axis.z;

    // US0 uses the cross product as the rotation axis without normalizing it.
    Mtx34 rotation;
    rotation[0][3] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][3] = 0.0f;
    rotation[0][0] = (1.0f - c) * (x * x) + c;
    rotation[0][1] = (1.0f - c) * (x * y) - z * s;
    rotation[0][2] = (1.0f - c) * (x * z) + y * s;
    rotation[1][0] = (1.0f - c) * (x * y) + z * s;
    rotation[1][1] = (1.0f - c) * (y * y) + c;
    rotation[1][2] = (1.0f - c) * (y * z) - x * s;
    rotation[2][0] = (1.0f - c) * (x * z) - y * s;
    rotation[2][1] = (1.0f - c) * (y * z) + x * s;
    rotation[2][2] = (1.0f - c) * (z * z) + c;
    PSMTXMultVecSR(rotation, from, out);
}

}
