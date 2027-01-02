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

// Animation IDs 27 through 29 in the Magiblot table.
extern const char lbl_8033E490[] = "A_1a";
extern const char lbl_8033E498[] = "A_1b";
extern const char lbl_8033E4A0[] = "A_1c";

typedef struct
{
    BOOL valid;
    Vec3 position;
} MagiblotSpot;
SIZE_ASSERT(MagiblotSpot, 0x10)

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_8020FBB4(EvtEntry * script, bool isFirstCall);
s32 fn_8020FBDC(EvtEntry * script, bool isFirstCall);
s32 fn_8020FC30(EvtEntry * script, bool isFirstCall);

s32 fn_8020FBB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801C90E4((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_8020FBDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    void * work = __memAlloc(HEAP_MAP, 24 * sizeof(MagiblotSpot));
    npc->unitWork[0] = (s32) work;
    memset(work, 0, 24 * sizeof(MagiblotSpot));
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

s32 fn_8020FC30(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 limit = npc->unitWork[6];
    switch (limit)
    {
        case 0:
            limit = 1;
            break;
        case 1:
            limit = 2;
            break;
        case 2:
            limit = 3;
            break;
    }
    s32 result = 0;
    if (npc->unitWork[9] < limit)
    {
        npc->unitWork[9]++;
        result = 1;
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

s32 fn_8021033C(EvtEntry * script, bool isFirstCall);
void fn_80210610(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80210620(NPCEntry * npc);

s32 fn_8021033C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 marioPos;
    f32 npcPos;
    if (!npc->flippedTo3d)
    {
        npcPos = npc->position.x;
        marioPos = mario->position.x;
    }
    else
    {
        npcPos = npc->position.z;
        marioPos = mario->position.z;
    }
    s32 result = 1;
    if (npc->axisMovementUnit == 1)
    {
        if (npcPos > marioPos)
            result = 0;
    }
    else if (npcPos < marioPos)
    {
        result = 0;
    }
    f32 height = mario->position.y - npc->position.y;
    if (-30.0f > height || 95.0f < height)
        result = 0;
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

void fn_80210610(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[12] = 10;
    fn_801CAEE0(npc, part, pos);
}

void fn_80210620(NPCEntry * npc)
{
    npc->unitWork[12] = 100;
}

s32 fn_8020FCB8(NPCEntry * npc, MagiblotSpot * spots, s32 index, BOOL in3d);
s32 fn_8020FF74(EvtEntry * script, bool isFirstCall);

// Test the ground at one of twelve positions on each side of the player.
// A wall ends the search in that direction.
s32 fn_8020FCB8(NPCEntry * npc, MagiblotSpot * spots, s32 index, BOOL in3d)
{
    MarioWork * mario = marioGetPtr();
    s32 offset = index < 12 ? index : -(index - 12);
    s32 previous = npc->flippedTo3d;
    if (!in3d)
        npc->flippedTo3d = 0;
    else
        npc->flippedTo3d = 1;

    HitCheckQuery query;
    query.targetPos.x = mario->position.x;
    query.targetPos.y = mario->position.y;
    query.targetPos.z = mario->position.z;
    query.targetPos.y += 1.0f;
    if (!in3d)
        query.targetPos.x += 15 * offset;
    else
        query.targetPos.z += 15 * offset;

    query.userWork = npc;
    query.targetDistance = 5.0f;
    query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
    if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
    {
        spots[index].valid = true;
        spots[index].position.x = query.targetPos.x;
        spots[index].position.y = query.targetPos.y;
        spots[index].position.z = query.targetPos.z;
    }

    query.targetDistance = 15.0f;
    if (!in3d)
    {
        if (index < 12)
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    }
    else
    {
        if (index < 12)
            query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
    }
    HitObj * hit = hitCheckVecFilter(&query, fn_801BBC0C);
    npc->flippedTo3d = previous;
    if (hit != NULL)
        return index < 12 ? 1 : 2;
    return 0;
}

s32 fn_8020FF74(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    MagiblotSpot * spots = (MagiblotSpot *) npc->unitWork[0];
    s32 i;

    if (isFirstCall)
        script->tempS[0] = 10;
    if (script->tempS[0] == 0)
    {
        script->tempS[0] = 1;
        script->tempS[1] = 0;
    }
    if (script->tempS[0] == 1)
    {
        if (++script->tempS[1] == 4)
            script->tempS[0] = 10;
        return EVT_RET_BLOCK_WEAK;
    }
    if (script->tempS[0] == 10)
    {
        memset(spots, 0, 24 * sizeof(MagiblotSpot));
        script->tempS[0] = 11;
        script->tempS[1] = 0;
        script->tempS[2] = marioCheck3d();
        return EVT_RET_BLOCK_WEAK;
    }
    if (script->tempS[0] == 11)
    {
        for (i = 0; i < 2; i++)
        {
            s32 result = fn_8020FCB8(npc, spots, script->tempS[1], script->tempS[2]);
            script->tempS[1]++;
            if (result == 1)
                script->tempS[1] = 12;
            if (result == 2 || script->tempS[1] >= 24)
            {
                script->tempS[0] = 12;
                break;
            }
        }
        return EVT_RET_BLOCK_WEAK;
    }

    BOOL found = false;
    for (i = 0; i < 24; i++)
    {
        if (spots[i].valid)
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        script->tempS[0] = 0;
        return EVT_RET_BLOCK_WEAK;
    }

    found = false;
    s32 first = irand(24);
    s32 index;
    for (i = 0; i < 24; i++)
    {
        index = first + i;
        if (index >= 24)
            index -= 24;
        if (!spots[index].valid)
            continue;
        f32 distance = !script->tempS[2] ? mario->position.x - spots[index].position.x
                                         : mario->position.z - spots[index].position.z;
        if (60.0f < fabsf(distance))
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        script->tempS[0] = 0;
        return EVT_RET_BLOCK_WEAK;
    }
    if (!script->tempS[2])
        npc->flippedTo3d = 0;
    else
        npc->flippedTo3d = 1;
    npc->position.x = spots[index].position.x;
    npc->position.y = spots[index].position.y;
    npc->position.z = spots[index].position.z;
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
    child->elapsedTicks = 0;
}


s32 fn_80210404(EvtEntry * script, bool isFirstCall);

s32 fn_80210404(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 25.0f;
        if (npc->flippedTo3d == 0)
            pos.x += 30 * npc->axisMovementUnit;
        else
            pos.z += 30 * npc->axisMovementUnit;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        switch (npc->tribeId)
        {
            case NPC_MAGIBLOT_R:
                templateId = 232;
                break;
            case NPC_MAGIBLOT_B:
                templateId = 233;
                break;
            case NPC_MAGIBLOT_Y:
                templateId = 234;
                break;
            default:
                templateId = 395;
                break;
        }
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        child->unitWork[6] = npc->unitWork[6];
        child->unitWork[5] = npc->id;
        npc->unitWork[5] = child->id;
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
// NOT_DECOMPILED fn_8021061C
// NOT_DECOMPILED fn_8021062C
// NOT_DECOMPILED fn_80210630
void fn_800B0614(EffEntry * entry, s32 mode);
s32 fn_80210700(EvtEntry * script, bool isFirstCall);

static inline void reverseProjectile(NPCEntry * npc)
{
    npc->axisMovementUnit *= -1;
    npc->moveAngle = reviseAngle(90.0f * npc->axisMovementUnit);
}

static inline void endProjectile(NPCEntry * npc, EffEntry * effect, s32 mode)
{
    npc->unitWork[12] = 50;
    npc->unitWork[10] = 0;
    if (effect != NULL)
        fn_800B0614(effect, mode);
}

static inline void deleteProjectileEffect(NPCEntry * npc, EffEntry * effect)
{
    npc->unitWork[10] = 0;
    if (effect != NULL)
        effDelete(effect);
}

// The projectile uses jumpStart to accumulate displacement since launch or a direction reset.
s32 fn_80210700(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = (EffEntry *) npc->unitWork[10];
    NPCPart * part = npcGetPartById(npc, 1);
    if (npc->unitWork[12] == 0)
    {
        npc->unitWork[13] = 0;
        npc->jumpStart.x = 0.0f;
        npc->jumpStart.y = 0.0f;
        npc->jumpStart.z = 0.0f;
        npc->unitWork[14] = 0;
        npc->unitWork[12] = 1;
    }
    if (npc->unitWork[12] == 10)
    {
        npc->timerDuration[2] = 0.3f;
        npc->timerElapsed[2] = 0.0f;
        reverseProjectile(npc);
        npc->unitWork[12] = 20;
    }
    if (npc->unitWork[12] == 100)
    {
        npc->moveMode = (NPCMoveMode) 12;
        reverseProjectile(npc);
        npc->jumpStart.x = 0.0f;
        npc->jumpStart.y = 0.0f;
        npc->jumpStart.z = 0.0f;
        npc->unitWork[12] = 1;
    }

    NPCEntry * parent = npcIdToPtr(npc->unitWork[5]);
    if (parent != NULL && parent->unitWork[2] == 1 && !npc->unitWork[13])
    {
        npc->unitWork[13] = 1;
        npc->unitWork[11] = 1;
    }
    if (npc->unitWork[12] == 20)
    {
        if (npc->timerDuration[2] <= npc->timerElapsed[2])
            npc->unitWork[12] = 30;
        return EVT_RET_BLOCK_WEAK;
    }
    if (npc->unitWork[12] == 30)
        endProjectile(npc, effect, 1);
    if (npc->unitWork[12] == 40)
        endProjectile(npc, effect, 0);
    if (npc->unitWork[12] == 50)
        return EVT_RET_CONTINUE;

    if (npc->unitWork[13])
    {
        if (!npc->flippedTo3d)
        {
            npc->moveDelta.x = npc->deltaSeconds * (npc->unitWork[15] * sinf(DEG_TO_RAD(npc->moveAngle)));
            npc->moveDelta.y = npc->moveDelta.z = 0.0f;
        }
        else
        {
            npc->moveDelta.z = npc->deltaSeconds * (npc->unitWork[15] * sinf(DEG_TO_RAD(npc->moveAngle)));
            npc->moveDelta.x = npc->moveDelta.y = 0.0f;
        }
        npc->jumpStart.x += npc->moveDelta.x;
        npc->jumpStart.y += npc->moveDelta.y;
        npc->jumpStart.z += npc->moveDelta.z;
    }

    if (!npc->unitWork[14])
    {
        if (!npc->unitWork[11])
        {
            part->hitFlags |= 0x80000800;
            part->flag2c |= 6;
        }
        else
        {
            part->hitFlags &= ~0x80000800;
            part->flag2c &= ~6;
        }
    }
    if (!npc->unitWork[11])
    {
        parent = npcIdToPtr(npc->unitWork[5]);
        if (parent == NULL)
        {
            deleteProjectileEffect(npc, effect);
            return EVT_RET_CONTINUE;
        }
        if (!parent->unitWork[3])
        {
            deleteProjectileEffect(npc, effect);
            return EVT_RET_CONTINUE;
        }
    }

    if (npc->unknown_0x408 != NULL)
    {
        npc->unitWork[12] = 40;
        return EVT_RET_BLOCK_WEAK;
    }
    Vec3 origin, offset;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    offset.x = npc->jumpStart.x;
    offset.y = npc->jumpStart.y;
    offset.z = npc->jumpStart.z;
    f32 distance = PSVECDistance(&origin, &offset);
    if (distance >= 400.0f && !npc->unitWork[14])
    {
        part->flag2c |= 6;
        npc->unitWork[10] = 0;
        if (effect != NULL)
            fn_800B0614(effect, 1);
        npc->unitWork[14] = 1;
    }
    if (distance >= 500.0f)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

}
