/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>
#include <spm/mario_hit.h>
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

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_8021FCEC(NPCEntry * npc);
BOOL fn_8021FD50(NPCEntry * npc);

// fn_801B11C4, but never during the motions 32 and 33
BOOL fn_8021FCEC(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return false;
    if (mario->motionId == MOT_32 || mario->motionId == MOT_33)
        return false;
    return fn_801B11C4(npc);
}

// fn_801B1728, but true without Mario or during the motions 32 and 33
BOOL fn_8021FD50(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return true;
    if (mario->motionId == MOT_32 || mario->motionId == MOT_33)
        return true;
    return fn_801B1728(npc);
}

void fn_8021FDB4(NPCEntry * npc);
void fn_8021FE04(NPCEntry * npc);
void fn_8021FE64(NPCEntry * npc);
void fn_8021FED0(NPCEntry * npc);
void fn_8021FED8(NPCPart * part, Unk updateArg);
s32 fn_8021FF08(EvtEntry * script, bool isFirstCall);
s32 fn_8021FF40(EvtEntry * script, bool isFirstCall);

void fn_8021FDB4(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    npc->m_Anim.unknown_0x4c.x = 0.0f;
    part->hitboxScale.y = 40.0f;
    part->positionDelta.x = 0.0f;
    part->hitFlags |= 4;
}

void fn_8021FE04(NPCEntry * npc)
{
    if (npc->unitWork[6] != 0)
    {
        evtDeleteID(npc->unitWork[6]);
        npc->unitWork[6] = 0;
    }
    NPCEntry * other = npcIdToPtr(npc->unitWork[8]);
    if (other != NULL)
        other->flag8 |= 0x80000000;
}

void fn_8021FE64(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    marioGetPtr();
    u32 status = npc->unitWork[4] == 1 ? 0x10000UL : 0x2000UL;
    npcDamageMario(npc, part, &part->position, status, part->attackPower, 0);
}

void fn_8021FED0(NPCEntry * npc)
{
    effSoftDelete((EffEntry *) npc->unitWork[0]);
}

void fn_8021FED8(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    part->positionDelta.y = 0.0f;
    if (npc->unitWork[5] != 0)
        part->positionDelta.y = -part->hitboxScale.y;
    fn_801C14D8(part, updateArg);
}

// NOT_DECOMPILED fn_8021FF00

s32 fn_8021FF08(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npcGetPartById(npc, 1)->flag2c |= 6;
    return EVT_RET_CONTINUE;
}

s32 fn_8021FF40(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npcGetPartById(npc, 1)->flag2c &= ~6;
    return EVT_RET_CONTINUE;
}


void fn_80148BD8(Vec3 * pos);
s32 fn_8016AFD0();
void fn_8021FF78(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8021FFFC(NPCEntry * npc, NPCPart * part);

void fn_8021FF78(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    (void) npc;
    MarioWork * mario = marioGetPtr();
    npcTakeDamage(NULL, part, 28, 0, 0, 0);
    if (mario->character == PLAYER_PEACH)
    {
        fn_80148BD8(pos);
        mario->unknown_0x1344++;
    }
}

// NOT_DECOMPILED fn_8021FFF8

void fn_8021FFFC(NPCEntry * npc, NPCPart * part)
{
    if (fn_8016AFD0())
        npcTakeDamage(NULL, part, 29, marioCalcDamageToEnemy(18, npc->tribeId2), 0, 0);
    else
        npcTakeDamage(NULL, part, 29, 0, 0, 0);
}

// NOT_DECOMPILED fn_80220084
// NOT_DECOMPILED fn_80220088
// NOT_DECOMPILED fn_8022008C
// NOT_DECOMPILED fn_80220090

s32 fn_802200B4(EvtEntry * script, bool isFirstCall);
s32 fn_80220260(EvtEntry * script, bool isFirstCall);

// Returns 1 if Mario is directly next to the NPC, or if there is no surface within 5 units.
// The surface is searched below the NPC, or above it if unitWork[1] is set.
s32 fn_802200B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 width = fn_80130D24();
    f32 lateral;
    f32 depth;
    if (!npc->flippedTo3d)
    {
        lateral = npc->position.x - mario->position.x;
        depth = 0.0f;
    }
    else
    {
        depth = fabsf(npc->position.x - mario->position.x);
        lateral = npc->position.z - mario->position.z;
    }
    s32 result = 0;
    if (depth < 60.0f && lateral > -(20.0f + width) && lateral < 20.0f + width)
        result = 1;
    if (!result)
    {
        HitCheckQuery query;
        query.targetDistance = 5.0f;
        query.userWork = npc;
        query.targetPos.x = npc->position.x;
        query.targetPos.y = npc->position.y;
        query.targetPos.z = npc->position.z;
        if (npc->unitWork[1] == 0)
        {
            query.targetPos.y += 14.0f;
            query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
        }
        else
        {
            query.targetPos.y -= 14.0f;
            query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
        }
        if (!hitCheckVecFilter(&query, fn_801BBC0C))
            result = 1;
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

// Returns where Mario is, if he is at the height of the NPC and in range: 0 on the positive
// side, 1 on the negative side, 2 within 15 units. Otherwise returns 10.
s32 fn_80220260(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 height = fn_80130E40();
    f32 lateral;
    f32 depth;
    if (!npc->flippedTo3d)
    {
        lateral = npc->position.x - mario->position.x;
        depth = 0.0f;
    }
    else
    {
        depth = fabsf(npc->position.x - mario->position.x);
        lateral = npc->position.z - mario->position.z;
    }
    f32 bottom = mario->position.y;
    f32 top = bottom + height;
    BOOL separated;
    if (npc->unitWork[5] == 0)
        separated = 5.0f + npc->position.y >= top || 45.0f + npc->position.y <= bottom;
    else
        separated = npc->position.y - 5.0f <= bottom || npc->position.y - 45.0f >= top;
    f32 range = npc->unitWork[4] ? 80.0f : 120.0f;
    s32 result = 10;
    if (depth < 60.0f && !separated)
    {
        if (lateral < -range || lateral > range)
            result = 10;
        else if (lateral < -15.0f)
            result = 0;
        else if (lateral > 15.0f)
            result = 1;
        else
            result = 2;
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

s32 fn_80220408(EvtEntry * script, bool isFirstCall);
s32 fn_80220478(EvtEntry * script, bool isFirstCall);
s32 fn_802205F4(EvtEntry * script, bool isFirstCall);

// Clears unitWork[2] when the NPC is at most 1 unit away from unknown_0x2e0 along X and Z
s32 fn_80220408(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unitWork[2] == 0)
        return EVT_RET_CONTINUE;
    if (1.0f >= fabsf(npc->position.x - npc->unknown_0x2e0.x) &&
        1.0f >= fabsf(npc->position.z - npc->unknown_0x2e0.z))
        npc->unitWork[2] = 0;
    else
        npc->unitWork[2] = 1;
    return EVT_RET_CONTINUE;
}

// Moves the NPC 12 units down (angle 0) or up (angle 180) within 0.3 seconds
s32 fn_80220478(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->moveAngle = evtGetFloat(script, args[0]);
    if (isFirstCall)
    {
        npc->moveTarget.x = npc->position.x;
        npc->moveTarget.y = npc->position.y;
        npc->moveTarget.z = npc->position.z;
        switch ((s32) npc->moveAngle)
        {
            case 0:
                npc->moveTarget.y -= 12.0f;
                break;
            case 180:
                npc->moveTarget.y += 12.0f;
                break;
        }
        npc->elapsedTicks = 0;
        npc->moveElapsed = 0.0f;
        npc->moveDuration = 0.3f;
        npc->moveSpeed = 12.0f / npc->moveDuration;
        npc->moveResult = 0;
    }
    if (npc->moveDuration <= npc->moveElapsed)
    {
        npc->position.x = npc->moveTarget.x;
        npc->position.y = npc->moveTarget.y;
        npc->position.z = npc->moveTarget.z;
        npc->moveSpeed = 0.0f;
        return EVT_RET_CONTINUE;
    }
    f32 radians = DEG_TO_RAD(npc->moveAngle);
    f32 distance = npc->moveSpeed * npc->deltaSeconds;
    npc->moveDelta.x += distance * sinf(radians);
    radians = DEG_TO_RAD(npc->moveAngle);
    npc->moveDelta.y += distance * -cosf(radians);
    return EVT_RET_BLOCK_WEAK;
}

// Sets flag8 0x80000000 of the NPC whose id is in unitWork[8]
s32 fn_802205F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npcIdToPtr(npc->unitWork[8]);
    if (other != NULL)
        other->flag8 |= 0x80000000;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80220634
// NOT_DECOMPILED fn_802207E4
// NOT_DECOMPILED fn_802207F4
// NOT_DECOMPILED fn_802207F8
// NOT_DECOMPILED fn_80220808

}
