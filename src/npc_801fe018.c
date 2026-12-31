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

BOOL fn_801B1944(NPCEntry * npc);
BOOL fn_801CEEB0(NPCPart * part);
s32 fn_801FE614(EvtEntry * script, bool isFirstCall);
s32 fn_801FE8E0(EvtEntry * script, bool isFirstCall);
s32 fn_801FE9F0(EvtEntry * script, bool isFirstCall);
void fn_801FEA7C(NPCEntry * npc);

// Compare the saved position with the current one and check for animation 2.
s32 fn_801FE614(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    BOOL moving = false;
    if (npc->unknown_0x2bc.x != npc->position.x || npc->unknown_0x2bc.y != npc->position.y ||
        npc->unknown_0x2bc.z != npc->position.z || npc->m_Anim.currentAnim == 2)
        moving = true;
    evtSetValue(script, args[0], moving);
    return EVT_RET_CONTINUE;
}

// Moves x (2D) or z (3D) of the point in args 0 and 1 by a distance to the side of an angle
s32 fn_801FE8E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode zVar;
    EvtScriptCode xVar = args[0];
    zVar = args[1];
    f32 angle = evtGetFloat(script, args[2]);
    f32 distance = evtGetFloat(script, args[3]);
    if (!npc->flippedTo3d)
    {
        f32 x = evtGetFloat(script, xVar);
        x += angle < 180.0f ? distance : -distance;
        evtSetFloat(script, xVar, x);
    }
    else
    {
        f32 z = evtGetFloat(script, zVar);
        z += angle >= 90.0f && angle < 270.0f ? distance : -distance;
        evtSetFloat(script, zVar, z);
    }
    return EVT_RET_CONTINUE;
}

// Returns fn_801CEEB0 for the part held by the player
s32 fn_801FE9F0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, npc->grabbedPartId);
    evtSetValue(script, result, 0);
    if (part != NULL && fn_801CEEB0(part))
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

void fn_801FEA7C(NPCEntry * npc)
{
    if (fn_801B1944(npc))
        npc->flags_398 &= ~1;
}

void fn_801FE320(NPCPart * part, Unk updateArg);

// Shows a part and places it on the line between base and part 4
static inline void placeSegment(NPCPart * part, Vec3 * base, Vec3 * difference, s32 index,
                                s32 count, Vec3 &pos)
{
    pos.x = base->x + difference->x * (index + 1) / (count + 1);
    pos.y = base->y + difference->y * (index + 1) / (count + 1);
    pos.z = index + (1.0f + (base->z + difference->z * (index + 1) / (count + 1)));
    part->m_Anim.flags &= ~0x80;
    part->flag2c &= ~6;
    part->positionDelta.x = pos.x;
    part->positionDelta.y = pos.y;
    part->positionDelta.z = pos.z;
}

// Fills the space below part 4 with 3 to 6 of the parts 5 to 10, depending on its height
void fn_801FE320(NPCPart * part, Unk updateArg)
{
    s32 index = part->id - 5;
    NPCPart * part4 = npcGetPartById(part->owner, 4);
    Vec3 base, difference, pos;
    base = (Vec3) {0.0f, 34.800003f, 0.0f};
    PSVECSubtract(&part4->positionDelta, &base, &difference);
    BOOL all = false;
    s32 count = (s32) fabsf((11.0f + difference.y) / 12.0f);
    if (count < 3)
    {
        count = 3;
    }
    else if (count > 6)
    {
        count = 6;
        all = true;
    }

    if (all)
    {
        placeSegment(part, &base, &difference, index, count, pos);
    }
    else if (index >= count)
    {
        part->m_Anim.flags |= 0x80;
        part->flag2c |= 6;
    }
    else
    {
        placeSegment(part, &base, &difference, index, count, pos);
    }
    fn_801C14D8(part, updateArg);
}


s32 fn_801FE688(EvtEntry * script, bool isFirstCall);

s32 fn_801FE688(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part2 = npcGetPartById(npc, 2);
    NPCPart * part4 = npcGetPartById(npc, 4);
    if (isFirstCall)
    {
        script->blocked = 10;
        npc->unitWork[1] = 3;
        script->tempF[0] = 0.0f;
    }
    BOOL active = true;
    switch (script->blocked)
    {
        case 10:
            script->tempF[0] += npc->deltaSeconds;
            if (script->tempF[0] >= 0.5f)
            {
                script->tempF[0] = 0.5f;
                script->blocked++;
            }
            part2->positionDelta.x = 32.4f +
                intplGetValue(INTPL_MODE_CUBIC_OUT, 0.0f, 80.0f,
                              (s32) (1024.0f * script->tempF[0]), 512);
            part2->positionDelta.y =
                intplGetValue(INTPL_MODE_CUBIC_OUT, 84.0f, -12.0f,
                              (s32) (1024.0f * script->tempF[0]), 512);
            break;
        case 11:
            script->blocked++;
            script->tempF[0] = 0.0f;
            // fall through
        case 12:
            script->tempF[0] += npc->deltaSeconds;
            part2->positionDelta.x = 112.4f;
            if (script->tempF[0] > 0.5f)
            {
                script->tempF[0] = 0.0f;
                script->blocked++;
            }
            break;
        case 13:
            script->tempF[0] += npc->deltaSeconds;
            if (script->tempF[0] >= 0.5f)
            {
                script->tempF[0] = 0.5f;
                active = false;
            }
            part2->positionDelta.x = 32.4f +
                intplGetValue(INTPL_MODE_CUBIC_IN, 80.0f, 0.0f,
                              (s32) (1024.0f * script->tempF[0]), 512);
            part2->positionDelta.y =
                intplGetValue(INTPL_MODE_CUBIC_IN, -12.0f, 84.0f,
                              (s32) (1024.0f * script->tempF[0]), 512);
            break;
    }
    part4->positionDelta.x = part2->positionDelta.x - 18.0f;
    part4->positionDelta.y = part2->positionDelta.y - (-12.0f);
    return active ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

BOOL fn_801B11C4(NPCEntry * npc);
void fn_801FE018(NPCEntry * npc, s32 eventArg);
BOOL fn_801FEABC(NPCEntry * npc);

void fn_801FE018(NPCEntry * npc, s32 eventArg)
{
    s32 i;
    NPCPart * part = npcGetPartById(npc, 4);
    part->m_Anim.rotation = (Vec3) {0.0f, 0.0f, 0.0f};
    part = npcGetPartById(npc, 2);
    part->m_Anim.rotation = (Vec3) {0.0f, 0.0f, 0.0f};
    for (i = 5; i < 11; i++)
    {
        part = npcGetPartById(npc, i);
        part->m_Anim.rotation = (Vec3) {0.0f, 0.0f, 0.0f};
    }
    if (eventArg == 4 && (npc->unitWork[0] == 0 || npc->unitWork[0] == 3))
    {
        npc->unitWork[1] = 0;
        for (i = 5; i < 11; i++)
        {
            part = npcGetPartById(npc, i);
            part->m_Anim.flags |= 0x80;
            part->flag2c |= 6;
        }
        NPCPart * part2 = npcGetPartById(npc, 2);
        part2->m_Anim.flags |= 0x80;
        part2->flag2c |= 6;
        part2->positionDelta.x = 18.0f;
        part2->positionDelta.y = 22.800003f;
        NPCPart * part4 = npcGetPartById(npc, 4);
        part4->positionDelta.x = part2->positionDelta.x - 18.0f;
        part4->positionDelta.y = part2->positionDelta.y - (-12.0f);
    }
}

BOOL fn_801FEABC(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return false;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    npcGetPartById(npc, 3); // the original does not use the result
    f32 direction;
    if (!npc->flippedTo3d)
    {
        pos.x += 10.0f * npc->axisMovementUnit;
        direction = pos.x >= mario->position.x ? -1.0f : 1.0f;
    }
    else
    {
        pos.z += 10.0f * npc->axisMovementUnit;
        direction = pos.z >= mario->position.z ? -1.0f : 1.0f;
    }
    if (direction != npc->axisMovementUnit)
        return false;
    return fn_801B11C4(npc);
}

void fn_801FE1B8(NPCPart * part, Unk updateArg);

void fn_801FE1B8(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    MarioWork * mario = marioGetPtr();
    f32 y = part->owner->position.y + part->positionDelta.y;
    f32 deltaY;
    switch (npc->unitWork[1])
    {
        case 1:
            if (mario->ridePart != NULL && mario->ridePart->owner == npc)
                deltaY = 0.0f;
            else
                deltaY = 30.0f + mario->position.y - y;
            break;
        case 2:
            deltaY = 84.0f + part->owner->position.y - y;
            break;
        case 0:
        case 3:
        default:
            fn_801C14D8(part, updateArg);
            return;
    }
    if (fabsf(deltaY) > 300.0f * npc->deltaSeconds)
        deltaY = npc->deltaSeconds * (300.0f * (deltaY / fabsf(deltaY)));
    part->positionDelta.y += deltaY;
    if (part->positionDelta.y < 84.0f)
        part->positionDelta.y = 84.0f;
    else if (part->positionDelta.y > 192.000015f)
        part->positionDelta.y = 192.000015f;
    part->positionDelta.z = 0.0f;
    NPCPart * part4 = npcGetPartById(npc, 4);
    part4->positionDelta.x = part->positionDelta.x - 18.0f;
    part4->positionDelta.y = part->positionDelta.y - (-12.0f);
    part4->positionDelta.z = part->positionDelta.z;
    fn_801C14D8(part, updateArg);
}

}
