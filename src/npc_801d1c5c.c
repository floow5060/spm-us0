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

void fn_801D1C5C(NPCPart * part);

void fn_801D1C5C(NPCPart * part)
{
    NPCEntry * npc = part->owner;
    NPCPart * first = npcGetPartById(npc, 1);
    NPCPart * last = npcGetPartById(npc, 9);
    if (first == NULL || last == NULL)
        return;

    if (npc->unitWork[7] == 0)
    {
        for (s32 index = 2; index < 8; index++)
        {
            first = npcGetPartById(npc, index);
            first->position.x = npc->position.x;
            first->position.y = npc->position.y;
            first->position.z = npc->position.z;
        }
        npc->unitWork[7] = 1;
    }
    f32 length = PSVECDistance(&first->position, &last->position) / 7.0f;
    if (length < 15.0f)
        length = 15.0f;
    f32 drop = 0.0f;
    if (npc->unitWork[2] == 0)
        drop = 300.0f / (length * length);

    first = npcGetPartById(npc, 1);
    NPCPart * second = npcGetPartById(npc, 2);
    second->position.x = first->position.x;
    second->position.y = first->position.y;
    second->position.z = first->position.z;
    second->position.y += 10.0f;

    Vec3 a, b;
    s32 i;
    for (i = 2; i < 8; i++)
    {
        NPCPart * current = npcGetPartById(npc, i);
        NPCPart * next = npcGetPartById(npc, i + 1);
        constrainLink(npc, current, next, length, drop, a, b);
    }
    for (i = 9; i > 3; i--)
    {
        NPCPart * current = npcGetPartById(npc, i);
        NPCPart * prev = npcGetPartById(npc, i - 1);
        constrainLink(npc, current, prev, length, drop, a, b);
    }
}

void fn_801D1FCC(NPCEntry * npc);

void fn_801D1FCC(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    NPCPart * last = npcGetPartById(npc, 9);
    Vec3 delta;
    PSVECSubtract(&npc->position, &npc->unknown_0x2e0, &delta);
    f32 distance = PSVecMag(&delta);
    if (distance > 200.0f)
        npc->flag8 |= 0x8000;
    else
        npc->flag8 &= ~0x8000;

    // Limit how far the NPC can be pulled away while held by Thoreau.
    if (mario->caught.npc == npc && mario->catchType == 1 && distance > 200.0f)
    {
        f32 correction = distance - 200.0f;
        f32 limit = 300.0f * npc->deltaSeconds;
        if (correction > limit)
            correction = limit;
        PSVECNormalize(&delta, &delta);
        PSVECScale(&delta, &delta, correction);
        mario->unknown_0x134.x += -delta.x;
        mario->unknown_0x134.z += -delta.z;
    }

    last->m_Anim.flags |= 0x80;
    if (npc->tribeId == NPC_UNDERCHOMP_RED)
        last->m_Anim.flags &= ~0x80;
    else if (npc->tribeId == NPC_UNDERCHOMP_BLUE)
    {
        if (npcIdToPtr(npc->unitWork[3]) == NULL)
            last->m_Anim.flags &= ~0x80;
    }
    else if (npcIdToPtr(npc->unitWork[3]) == NULL && npcIdToPtr(npc->unitWork[4]) == NULL)
        last->m_Anim.flags &= ~0x80;

    if (!marioCheck3d())
    {
        switch (npc->tribeId)
        {
            case NPC_UNDERCHOMP_RED:
                npc->position.z = npc->unknown_0x2e0.z;
                break;
            case NPC_UNDERCHOMP_BLUE:
                npc->position.z = 20.0f + npc->unknown_0x2e0.z;
                break;
            case NPC_UNDERCHOMP_YELLOW:
                npc->position.z = 40.0f + npc->unknown_0x2e0.z;
                break;
        }
    }
}

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
void fn_801D21D0(NPCEntry * npc);
s32 fn_801D21E8(EvtEntry * script, bool isFirstCall);
s32 fn_801D22A8(EvtEntry * script, bool isFirstCall);
BOOL fn_801D2328(NPCEntry * npc);
BOOL fn_801D23E8(NPCEntry * npc);
BOOL fn_801D2440(NPCEntry * npc);

void fn_801D21D0(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    npc->unitWork[2] = 0;
}

// Returns whether unitWork[1] is set for one of the three NPCs in unitWork[3] to [5]
s32 fn_801D21E8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 result = 0;
    NPCEntry * other = npcIdToPtr(npc->unitWork[3]);
    if (other != NULL && other->unitWork[1] != 0)
        result = 1;
    other = npcIdToPtr(npc->unitWork[4]);
    if (other != NULL && other->unitWork[1] != 0)
        result = 1;
    other = npcIdToPtr(npc->unitWork[5]);
    if (other != NULL && other->unitWork[1] != 0)
        result = 1;
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

// Sets unitWork[1] of the three NPCs in unitWork[3] to [5]
s32 fn_801D22A8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 value = evtGetValue(script, args[0]);
    NPCEntry * other = npcIdToPtr(npc->unitWork[3]);
    if (other != NULL)
        other->unitWork[1] = value;
    other = npcIdToPtr(npc->unitWork[4]);
    if (other != NULL)
        other->unitWork[1] = value;
    other = npcIdToPtr(npc->unitWork[5]);
    if (other != NULL)
        other->unitWork[1] = value;
    return EVT_RET_CONTINUE;
}

// Checks if Mario is within the attack bounds around unknown_0x2e0. Z only counts in 3D.
BOOL fn_801D2328(NPCEntry * npc)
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

// fn_801B11C4, but only if unitWork[0] is set and Mario is within the bounds
BOOL fn_801D23E8(NPCEntry * npc)
{
    if (npc->unitWork[0] == 0)
        return false;
    if (fn_801D2328(npc))
        return fn_801B11C4(npc);
    return false;
}

// fn_801B1728, but also true if unitWork[0] isn't set or Mario is outside of the bounds
BOOL fn_801D2440(NPCEntry * npc)
{
    if (npc->unitWork[0] == 0)
        return true;
    if (fn_801D2328(npc))
        return fn_801B1728(npc);
    return true;
}

s32 fn_801D2498(EvtEntry * script, bool isFirstCall);
s32 fn_801D24E4(EvtEntry * script, bool isFirstCall);
s32 fn_801D258C(EvtEntry * script, bool isFirstCall);

// Waits until the NPC is below the height in unknown_0x2bc, then plays a sound
s32 fn_801D2498(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->position.y < npc->unknown_0x2bc.y)
    {
        spsndSFXOn_3D("SFX_E_3WANWAN_WAIT1", &npc->position);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Returns whether the NPC is less than 50 units away from unknown_0x2e0. Z only counts in 3D.
s32 fn_801D24E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    EvtScriptCode * args = script->pCurData;
    f32 distance;
    if (npc->flippedTo3d == 0)
        distance = distABf(npc->unknown_0x2e0.x, npc->unknown_0x2e0.y, npc->position.x,
                           npc->position.y);
    else
        distance = PSVECDistance(&npc->position, &npc->unknown_0x2e0);
    if (distance < 50.0f)
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

// Returns a point 30 units away in the direction of unknown_0x2e0, up to 20 degrees off.
// In 2D, the direction is always exactly right or left.
s32 fn_801D258C(EvtEntry * script, bool isFirstCall)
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
    f32 x = npc->position.x + 30.0f * sinf(DEG_TO_RAD(angle));
    f32 z = npc->position.z + 30.0f * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) z);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801D26E0

s32 fn_801D2904(EvtEntry * script, bool isFirstCall);

s32 fn_801D2904(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 9);
    part->m_Anim.flags |= 0x80;
    return EVT_RET_CONTINUE;
}

}
