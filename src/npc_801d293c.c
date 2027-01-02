/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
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
void fn_801D293C(NPCEntry * npc);
void fn_801D2980(NPCEntry * npc);

void fn_801D293C(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_801D2980(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

s32 fn_801D2990(EvtEntry * script, bool isFirstCall);
s32 fn_801D2B24(EvtEntry * script, bool isFirstCall);
s32 fn_801D2CA0(EvtEntry * script, bool isFirstCall);
BOOL fn_801D2D64(NPCEntry * npc);
BOOL fn_801D2E80(NPCEntry * npc);
BOOL fn_801D2EC4(NPCEntry * npc);

// Returns a point 30 units away in the direction of unknown_0x2e0, up to 20 degrees off.
// If unitWork[3] is set, the point is 45 units away once.
s32 fn_801D2990(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 target;
    target.x = npc->unknown_0x2e0.x;
    target.y = npc->unknown_0x2e0.y;
    target.z = npc->unknown_0x2e0.z;
    f32 angle = angleABf(pos.x, pos.z, target.x, target.z);
    angle = reviseAngle(angle + (irand(40) - 20));
    if (npc->flippedTo3d == 0)
        angle = angle < 180.0f ? 90.0f : 270.0f;
    f32 x, z;
    f32 distance = 30.0f;
    if (npc->unitWork[3] != 0)
    {
        distance += 15.0;
        npc->unitWork[3] = 0;
    }
    x = npc->position.x + distance * sinf(DEG_TO_RAD(angle));
    z = npc->position.z + distance * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) z);
    return EVT_RET_CONTINUE;
}

// Like fn_801D258C, but the direction is completely random in 3 of 10 cases
s32 fn_801D2B24(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 target;
    target.x = npc->unknown_0x2e0.x;
    target.y = npc->unknown_0x2e0.y;
    target.z = npc->unknown_0x2e0.z;
    f32 angle = angleABf(pos.x, pos.z, target.x, target.z);
    angle = reviseAngle(angle + (irand(40) - 20));
    if (irand(9) > 6)
        angle = irand(359);
    if (npc->flippedTo3d == 0)
        angle = angle < 180.0f ? 90.0f : 270.0f;
    f32 x = npc->position.x + 30.0f * sinf(DEG_TO_RAD(angle));
    f32 z = npc->position.z + 30.0f * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) z);
    return EVT_RET_CONTINUE;
}

// Returns whether the NPC is more than 25 units away from unknown_0x2e0, without the height
s32 fn_801D2CA0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    EvtScriptCode * args = script->pCurData;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 target;
    target.x = npc->unknown_0x2e0.x;
    target.y = npc->unknown_0x2e0.y;
    target.z = npc->unknown_0x2e0.z;
    if (npc->flippedTo3d == 0)
        pos.z = target.z;
    if (distABf(pos.x, pos.z, target.x, target.z) > 25.0f)
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

// Checks if Mario is within the attack bounds around unknown_0x2e0. Z only counts in 3D.
BOOL fn_801D2D64(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    f32 minX = npc->unknown_0x2e0.x - npc->unknown_0x550.x;
    f32 maxX = npc->unknown_0x2e0.x + npc->unknown_0x550.x;
    f32 minY = npc->unknown_0x2e0.y - npc->unknown_0x550.y;
    f32 maxY = npc->unknown_0x2e0.y + npc->unknown_0x550.y;
    f32 minZ = npc->unknown_0x2e0.z - npc->unknown_0x550.z;
    f32 maxZ = npc->unknown_0x2e0.z + npc->unknown_0x550.z;
    if (mario->position.x < minX || mario->position.x > maxX)
        return false;
    if (mario->position.y < minY || mario->position.y > maxY)
        return false;
    if (npc->flippedTo3d == 1)
    {
        if (mario->position.z < minZ || mario->position.z > maxZ)
            return false;
    }
    return true;
}

s32 fn_801D2E24(EvtEntry * script, bool isFirstCall);

s32 fn_801D2E24(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        npc->timerDuration[1] = 3.0f;
        npc->timerElapsed[1] = 0.0f;
    }
    npc->flag8 |= 0x800;
    if (npc->timerDuration[1] <= npc->timerElapsed[1] && npc->unitWork[4] == 0)
        npc->flag8 &= ~0x800;
    return EVT_RET_BLOCK_WEAK;
}

// fn_801B11C4, but only if Mario is within the bounds
BOOL fn_801D2E80(NPCEntry * npc)
{
    if (fn_801D2D64(npc))
        return fn_801B11C4(npc);
    return false;
}

// fn_801B1728, but also true if Mario is outside of the bounds
BOOL fn_801D2EC4(NPCEntry * npc)
{
    if (fn_801D2D64(npc))
        return fn_801B1728(npc);
    return true;
}

void fn_80148BD8(Vec3 * pos);
s32 fn_8016AFD0();
void fn_801D2F08(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801D2F8C(NPCEntry * npc, NPCPart * part);

void fn_801D2F08(NPCEntry * npc, NPCPart * part, Vec3 * pos)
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

// NOT_DECOMPILED fn_801D2F88

void fn_801D2F8C(NPCEntry * npc, NPCPart * part)
{
    if (fn_8016AFD0())
        npcTakeDamage(NULL, part, 29, marioCalcDamageToEnemy(18, npc->tribeId2), 0, 0);
    else
        npcTakeDamage(NULL, part, 29, 0, 0, 0);
}

// NOT_DECOMPILED fn_801D3014
// NOT_DECOMPILED fn_801D3018
// NOT_DECOMPILED fn_801D301C
// NOT_DECOMPILED fn_801D3020
s32 fn_801E2D1C(Vec3 * a, Vec3 * b, f32 * out1, f32 * out2);
s32 fn_801D3044(EvtEntry * script, bool isFirstCall);

s32 fn_801D3044(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 & angleXY = script->tempF[0];
    f32 & angleZ = script->tempF[1];
    f32 radius = 100.0f;
    Vec3 point, target, origin;
    origin.x = npc->unknown_0x2e0.x;
    origin.y = npc->unknown_0x2e0.y;
    origin.z = npc->unknown_0x2e0.z;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    if (target.y < npc->unknown_0x2e0.y)
        target.y = npc->unknown_0x2e0.y;

    if (npc->flippedTo3d == 0)
    {
        angleXY = angleABf(origin.x, origin.y, target.x, target.y);
        if (angleXY < 360.0f && angleXY > 180.0f)
            angleXY = reviseAngle(angleXY - irand(3) * 10);
        else
            angleXY = reviseAngle(angleXY + irand(3) * 10);
        point.x = npc->unknown_0x2e0.x + radius * sinf(DEG_TO_RAD(angleXY));
        point.y = npc->unknown_0x2e0.y + radius * -cosf(DEG_TO_RAD(angleXY));
        point.z = npc->unknown_0x2e0.z;
    }
    else
    {
        // Coincident points leave the script's previous angles unchanged.
        fn_801E2D1C(&origin, &target, &angleZ, &angleXY);
        angleXY = reviseAngle(angleXY + 10.0f * (irand(6) - 3));
        point.x = npc->unknown_0x2e0.x +
                  radius * sinf(DEG_TO_RAD(angleZ)) * sinf(DEG_TO_RAD(angleXY));
        f32 cosXY = cosf(DEG_TO_RAD(angleXY));
        f32 horizontal = radius * sinf(DEG_TO_RAD(angleZ));
        point.y = npc->unknown_0x2e0.y + horizontal * -cosXY;
        point.z = npc->unknown_0x2e0.z + radius * cosf(DEG_TO_RAD(angleZ));
    }
    // Preserve the two rounding steps before the integer conversion.
    f32 distance = 100.0f * (PSVECDistance(&point, &npc->position) / 100.0f);
    evtSetFloat(script, args[0], point.x);
    evtSetFloat(script, args[1], point.y);
    evtSetFloat(script, args[2], point.z);
    evtSetValue(script, args[3], (s32) distance);
    return EVT_RET_CONTINUE;
}
// NOT_DECOMPILED fn_801D3344
// Constrain the chain in both directions. Keep each link above the lower Y bound.
static inline void constrainLink(NPCEntry * npc, NPCPart * fixed, NPCPart * moving,
                                 f32 length, f32 drop, Vec3 & a, Vec3 & b)
{
    a.x = fixed->position.x;
    a.y = fixed->position.y;
    a.z = fixed->position.z;
    b.x = moving->position.x;
    b.y = moving->position.y;
    b.z = moving->position.z;
    b.y -= drop;
    f32 dist = PSVECDistance(&a, &b);
    f32 blend = dist > 0.0f ? 1.0f - length / dist : 1.0f;
    b.x += blend * (a.x - b.x);
    b.y += blend * (a.y - b.y);
    b.z += blend * (a.z - b.z);
    if (b.y < npc->unknown_0x2e0.y)
        b.y = npc->unknown_0x2e0.y;
    moving->position.x = b.x;
    moving->position.y = b.y;
    moving->position.z = b.z;
}

void fn_801D3358(NPCPart * part);

void fn_801D3358(NPCPart * part)
{
    NPCEntry * npc = part->owner;
    s32 i;
    NPCPart * first = npcGetPartById(npc, 1);
    NPCPart * last = npcGetPartById(npc, 7);
    if (first == NULL || last == NULL)
        return;

    last->position.x = npc->unknown_0x2e0.x;
    last->position.y = npc->unknown_0x2e0.y;
    last->position.z = npc->unknown_0x2e0.z;
    f32 length = PSVECDistance(&first->position, &last->position) / 5.0f;
    if (length < 15.0f)
        length = 15.0f;
    f32 drop = 0.0f;
    if (npc->unitWork[1] == 0)
        drop = 300.0f / (length * length);

    first = npcGetPartById(npc, 1);
    NPCPart * second = npcGetPartById(npc, 2);
    second->position.x = first->position.x;
    second->position.y = first->position.y;
    second->position.z = first->position.z;
    second->position.y += 10.0f;
    second->m_Anim.flags |= 0x80;

    Vec3 a, b;
    for (i = 2; i < 6; i++)
    {
        NPCPart * current = npcGetPartById(npc, i);
        NPCPart * next = npcGetPartById(npc, i + 1);
        constrainLink(npc, current, next, length, drop, a, b);
    }
    for (i = 7; i > 3; i--)
    {
        NPCPart * current = npcGetPartById(npc, i);
        NPCPart * prev = npcGetPartById(npc, i - 1);
        constrainLink(npc, current, prev, length, drop, a, b);
    }
    for (i = 7; i > 1; i--)
    {
        NPCPart * link = npcGetPartById(npc, i);
        if (!npc->flippedTo3d)
            link->position.z -= 0.1f * i;
        else
            link->position.x += 0.1f * i;
    }
}

s32 fn_801D3718(EvtEntry * script, bool isFirstCall);
void fn_801D382C(NPCEntry * npc);

s32 fn_801D3718(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 delta;
    PSVECSubtract(&npc->position, &npc->unknown_0x2e0, &delta);
    f32 distance = PSVecMag(&delta);
    if (distance > 125.0f)
        npc->flag8 |= 0x8000;
    else
        npc->flag8 &= ~0x8000;

    // Limit how far the NPC can be pulled away while held by Thoreau.
    if (mario->caught.npc == npc && mario->catchType == 1 && distance > 125.0f)
    {
        f32 correction = distance - 125.0f;
        f32 limit = 300.0f * npc->deltaSeconds;
        if (correction > limit)
            correction = limit;
        PSVECNormalize(&delta, &delta);
        PSVECScale(&delta, &delta, correction);
        mario->unknown_0x134.x += -delta.x;
        mario->unknown_0x134.z += -delta.z;
    }
    return EVT_RET_BLOCK_WEAK;
}

void fn_801D382C(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

}
