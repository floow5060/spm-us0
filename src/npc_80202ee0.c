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

// Work of an NPC in unitWork[9].
typedef struct
{
/* 0x00 */ Vec3 unknown_0x0; // saved NPCEntry::unknown_0x55c
/* 0x0C */ s32 state;
/* 0x10 */ EvtEntry * entry;
} NpcWork202EE0;
SIZE_ASSERT(NpcWork202EE0, 0x14)

s32 fn_80202EE0(EvtEntry * script, bool isFirstCall);
s32 fn_80202F28(EvtEntry * script, bool isFirstCall);

s32 fn_80202EE0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork202EE0 * work = (NpcWork202EE0 *) __memAlloc(HEAP_MAP, sizeof(NpcWork202EE0));
    npc->unitWork[9] = (s32) work;
    memset(work, 0, sizeof(NpcWork202EE0));
    return EVT_RET_CONTINUE;
}

s32 fn_80202F28(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork202EE0 * work = (NpcWork202EE0 *) npc->unitWork[9];
    if (evtGetValue(script, args[0]) == 0)
    {
        work->unknown_0x0.x = npc->unknown_0x55c.x;
        work->unknown_0x0.y = npc->unknown_0x55c.y;
        work->unknown_0x0.z = npc->unknown_0x55c.z;
    }
    else
    {
        npc->unknown_0x55c.x = work->unknown_0x0.x;
        npc->unknown_0x55c.y = work->unknown_0x0.y;
        npc->unknown_0x55c.z = work->unknown_0x0.z;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80202FA8(EvtEntry * script, bool isFirstCall);
BOOL fn_80203B80(NPCEntry * npc, NPCEntry * other);

// Check for spinning or stationary NPCs between the two x coordinates.
s32 fn_80202FA8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = evtNpcNameToPtr(script, name);
    EvtScriptCode result = args[1];
    s32 checkOwner = evtGetValue(script, args[2]);
    f32 left, right;
    if (npc->position.x >= other->position.x)
    {
        left = other->position.x;
        right = npc->position.x;
    }
    else
    {
        left = npc->position.x;
        right = other->position.x;
    }
    evtSetValue(script, result, 1);
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * entry = work->entries;
    for (s32 i = 0; i < work->num; i++, entry++)
    {
        if (!(entry->flag8 & 1))
            continue;
        if (entry->position.x < left || entry->position.x > right)
            continue;
        if (!(entry->flag10 & 3))
            continue;
        switch (entry->moveMode)
        {
            case NPC_MOVE_STAY_NO_DAMAGE:
                if (checkOwner > 0)
                {
                    if (npc->axisMovementUnit > 0)
                    {
                        if (entry->position.x <= npc->position.x + 50.0f)
                            return EVT_RET_CONTINUE;
                    }
                    else if (entry->position.x > npc->position.x - 50.0f)
                    {
                        return EVT_RET_CONTINUE;
                    }
                }
                if (other->axisMovementUnit > 0)
                {
                    if (entry->position.x < other->position.x + 50.0f)
                        return EVT_RET_CONTINUE;
                }
                else if (entry->position.x > other->position.x - 50.0f)
                {
                    return EVT_RET_CONTINUE;
                }
                break;
            case NPC_MOVE_SPIN:
                return EVT_RET_CONTINUE;
        }
    }
    if (other->m_Anim.currentAnim == 25)
        return EVT_RET_CONTINUE;
    evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

// Filter incoming spinning and thrown NPCs by state and approach angle.
BOOL fn_80203B80(NPCEntry * npc, NPCEntry * other)
{
    if (other == NULL)
        return false;
    if (npc->moveMode != NPC_MOVE_WALK)
        return false;
    if (npc->timerDuration[1] > npc->timerElapsed[1])
        return false;
    if (other->unknown_0x314 == 5)
        return false;
    if (other->moveMode != NPC_MOVE_SPIN && other->moveMode != NPC_MOVE_THROWN)
        return false;
    if (other->flags_398 & 0x80000708)
        return false;
    if (!(other->flag10 & 3))
        return false;
    if (other->moveMode == NPC_MOVE_SPIN && !npc->unitWork[2])
        return false;
    if (other->moveMode == NPC_MOVE_THROWN && !npc->unitWork[3])
        return false;

    f32 facing, angle;
    if (!npc->flippedTo3d)
    {
        facing = npc->axisMovementUnit == 1 ? 90.0f : 270.0f;
        angle = angleABf(other->position.x, 0.0f, npc->position.x, 0.0f);
    }
    else
    {
        facing = npc->axisMovementUnit == 1 ? 180.0f : 0.0f;
        angle = angleABf(other->position.x, other->position.z, npc->position.x, npc->position.z);
    }
    if (other->unknown_0x40c != NULL)
    {
        if (fabsf(compAngle(facing, other->moveAngle)) < 90.0)
            return false;
        if (fabsf(compAngle(angle, other->moveAngle)) > 90.0)
            return false;
    }
    return true;
}

extern EvtScriptCode lbl_80451278[];
BOOL fn_80203D70(NPCEntry * npc, NPCEntry * other);

BOOL fn_80203D70(NPCEntry * npc, NPCEntry * other)
{
    NpcWork202EE0 * work = (NpcWork202EE0 *) npc->unitWork[9];
    if (other == NULL)
        return false;
    npc->timerDuration[1] = 1.0f;
    npc->timerElapsed[1] = 0.0f;
    f32 distance = 5.0f + (0.5f * fn_801C2824(npc) + 0.5f * fn_801C2824(other));
    switch (other->unknown_0x314)
    {
        case 0:
            npc->unitWork[5] = 3;
            break;
        case 1:
            npc->unitWork[5] = 2;
            break;
        case 2:
        case 3:
            npc->unitWork[5] = other->unknown_0x40c == NULL ? 3 : 0;
            break;
        case 5:
            npc->unitWork[5] = 1;
            break;
        default:
            npc->unitWork[5] = 0;
            break;
    }
    if (npc->unitWork[5] == 0)
        npc->unitWork[5] = 2;
    if (npc->unitWork[5] != 3)
    {
        other->position.x = npc->position.x;
        other->position.y = npc->position.y;
        other->position.z = npc->position.z;
        if (!npc->flippedTo3d)
        {
            if (npc->axisMovementUnit == 1)
                other->position.x += distance;
            else
                other->position.x -= distance;
        }
        else
        {
            if (npc->axisMovementUnit == 1)
                other->position.z += distance;
            else
                other->position.z -= distance;
        }
    }
    other->moveSpeed = 0.0f;
    other->moveMode = NPC_MOVE_STAY_NO_DAMAGE;
    other->unknown_0x38c = 0;
    other->m_Anim.rotation = (Vec3) {0.0f, 0.0f, 0.0f};
    if (other->unknown_0x318 != NULL)
    {
        effSoftDelete(other->unknown_0x318);
        other->unknown_0x318 = NULL;
    }
    npc->unitWork[6] = other->id;
    evtDeleteID(npc->unkEvtId);
    work->entry = evtEntry(lbl_80451278, 0, 0x20);
    work->entry->ownerNPC = npc;
    npc->unkEvtId = work->entry->id;
    npc->elapsedTicks = 0;
    return false;
}

bool fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
void fn_801C8FA4(NPCEntry * npc);
s32 fn_801E2E58(NPCEntry * npc);
s32 fn_802036C0(EvtEntry * script, bool isFirstCall);
s32 fn_80203778(EvtEntry * script, bool isFirstCall);
s32 fn_80203818(EvtEntry * script, bool isFirstCall);
s32 fn_802038AC(NPCEntry * npc, s32 param_2);
s32 fn_80204538(EvtEntry * script, bool isFirstCall);
void fn_802045CC(NPCEntry * npc);

// Returns the absolute value of mario->unknown_0x114 per second
s32 fn_802036C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 delta = npc->deltaSeconds;
    if (delta > 0.0f)
        evtSetFloat(script, result, (f32) fabs(mario->unknown_0x114 / delta));
    else
        evtSetFloat(script, result, (f32) fabs(mario->unknown_0x114 * gp->fps));
    return EVT_RET_CONTINUE;
}

s32 fn_80203778(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], fn_801E2E58(npc));
    return EVT_RET_CONTINUE;
}

s32 fn_80203818(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (marioGetPtr()->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        npc->flag8 &= ~8;
    return EVT_RET_CONTINUE;
}

s32 fn_802038AC(NPCEntry * npc, s32 param_2)
{
    if (!param_2)
        fn_801C91C4(&npc->m_Anim);
    return 1;
}

// Returns how many of the ten NPCs in the work of part 1 still exist, and removes the others
s32 fn_80204538(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode result = args[0];
    s32 count = 0;
    NPCPart * part = npcGetPartById(npc, 1);
    for (s32 i = 0; i < 10; i++)
    {
        if (part->work[i] != 0)
        {
            if (npcIdToPtr(part->work[i]) == NULL)
                part->work[i] = 0;
            else
                count++;
        }
    }
    evtSetValue(script, result, count);
    return EVT_RET_CONTINUE;
}

// Resets the scale of the NPC and its main part
extern const Vec3 lbl_8033D360; // unit scale

void fn_802045CC(NPCEntry * npc)
{
    fn_801C8FA4(npc);
    npc->flag8 &= ~0x800;
    npc->m_Anim.scale = lbl_8033D360;
    NPCPart * part = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc));
    part->m_Anim.scale = lbl_8033D360;
}

void fn_801BBB80(NPCEntry * npc, s32 damageType);
void fn_801C7B60(NPCEntry * npc);
s32 fn_80203670(EvtEntry * script, bool isFirstCall);
s32 fn_802037C8(EvtEntry * script, bool isFirstCall);
s32 fn_80203860(EvtEntry * script, bool isFirstCall);
void fn_80203FD0(NPCEntry * npc);
s32 fn_80203FF0(EvtEntry * script, bool isFirstCall);

s32 fn_80203670(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x314 = 0;
    if (npc->unknown_0x318 != NULL)
    {
        effSoftDelete(npc->unknown_0x318);
        npc->unknown_0x318 = NULL;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_802037C8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x314 = 0;
    if (npc->unknown_0x318 != NULL)
    {
        effSoftDelete(npc->unknown_0x318);
        npc->unknown_0x318 = NULL;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80203860(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode result = script->pCurData[0];
    if (npc->unknown_0x710 != 0)
        evtSetValue(script, result, 1);
    else
        evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

void fn_80203FD0(NPCEntry * npc)
{
    if (++npc->unknown_0x324 >= 3)
        fn_801BBB80(npc, 4);
}

s32 fn_80203FF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->cameraId = CAM_ID_7;
    fn_801C7B60(npc);
    npc->flag8 |= 0xC00000C;
    npc->unknown_0x4b8 = 180.0f;
    npc->moveAngle = reviseAngle(angleABf(0.0f, 0.0f, 1.0f, 0.0f));
    npc->moveSpeed = 650.0f;
    npc->unknown_0x3bc = 850.0f;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80203180

s32 fn_8020342C(EvtEntry * script, bool isFirstCall);

// Adjust the NPC's horizontal movement until unitWork[8] clears.
s32 fn_8020342C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    NpcWork202EE0 * work = (NpcWork202EE0 *) npc->unitWork[9];
    if (isFirstCall)
        work->state = 0;

    f32 dir = 0.0f;
    if (!npc->flippedTo3d)
    {
        if (npc->axisMovementUnit == 1)
        {
            if (mario->position.x > npc->position.x)
                dir = -1.0f;
        }
        else if (mario->position.x < npc->position.x)
        {
            dir = 1.0f;
        }
    }
    npc->moveDelta = (Vec3) {0.0f, 0.0f, 0.0f};
    f32 distance = distABf(npc->position.x, 0.0f, mario->position.x, 0.0f);
    switch (work->state)
    {
        case 0:
            if (dir != 0.0f)
                work->state = 10;
            break;
        case 10:
            if (distance <= 100.0f)
                work->state = 20;
            if (distance >= 200.0f)
                work->state = 30;
            break;
        case 20:
            npc->flag8 |= 0x20000000;
            npcSetAnim(npc, 2, 0);
            work->state = 21;
            // fall through
        case 21:
            npc->moveDelta.x = 250.0f * dir * npc->deltaSeconds;
            if (distance >= 200.0f)
                work->state = 30;
            break;
        case 30:
            npc->flag8 |= 0x20000000;
            npcSetAnim(npc, 2, 0);
            work->state = 31;
            // fall through
        case 31:
            npc->moveDelta.x = -250.0f * dir * npc->deltaSeconds;
            if (distance <= 150.0f)
                work->state = 40;
            break;
        case 40:
            npcSetAnim(npc, 0, 0);
            npc->flag8 &= ~0x20000000;
            work->state = 41;
            // fall through
        case 41:
            break;
    }
    return npc->unitWork[8] == 0 ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_802038DC

s32 fn_80204070(EvtEntry * script, bool isFirstCall);

// Find a nearby striker projectile and return its ID, or zero.
s32 fn_80204070(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtVar out = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCWork * work = npcGetWorkPtr();
    s32 i;
    NPCEntry * entry = work->entries;
    evtSetValue(script, out, 0);
    for (i = 0; i < work->num; i++, entry++)
    {
        if (!(entry->flag8 & 1) || (entry->flag8 & 0x40000000))
            continue;
        if (npc->flippedTo3d != entry->flippedTo3d)
            continue;
        if (entry->tribeId != NPC_KOOPA_STRIKER_PROJ && entry->tribeId != NPC_TOOPA_STRIKER_PROJ &&
            entry->tribeId != NPC_SOOPA_STRIKER_PROJ && entry->tribeId != NPC_DARK_STRIKER_PROJ)
            continue;
        if (entry->moveMode != NPC_MOVE_STAY_NO_DAMAGE)
            continue;
        if (entry->unitWork[14] != 0)
        {
            BOOL busy = false;
            NPCEntry * user = npcIdToPtr(entry->unitWork[14]);
            if (user != NULL && user->moveMode == NPC_MOVE_WALK && user->unitWork[11] != entry->id)
                busy = true;
            if (busy)
                continue;
        }
        Vec3 pos = npc->position;
        if (npc->flippedTo3d == 0)
            pos.x += 20 * npc->axisMovementUnit;
        else
            pos.z += 20 * npc->axisMovementUnit;
        if (fabsf(pos.y - entry->position.y) > 15.0f)
            continue;
        if (fabsf(pos.x - entry->position.x) > 20.0f)
            continue;
        if (npc->flippedTo3d == 1 && fabsf(pos.z - entry->position.z) > 20.0f)
            continue;
        evtSetValue(script, out, entry->id);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802042A4

}
