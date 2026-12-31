/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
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

void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_801E2E58(NPCEntry * npc);
s32 fn_8021E510(EvtEntry * script, bool isFirstCall);
void fn_8021E784(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_8021E790(EvtEntry * script, bool isFirstCall);
s32 fn_8021E7E4(EvtEntry * script, bool isFirstCall);

// Returns the result of fn_801E2E58 for the NPC
s32 fn_8021E510(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], fn_801E2E58(npc));
    return EVT_RET_CONTINUE;
}

s32 fn_8021E560(EvtEntry * script, bool isFirstCall);

// Return a target from unitWork[3..5] and a value proportional to the distance.
// Mode 0 moves it by half the distance along X (2D) or Z (3D), all other modes along Y.
s32 fn_8021E560(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = npc->unitWork[3];
    f32 y = npc->unitWork[4];
    f32 z = npc->unitWork[5];
    f32 mode = evtGetValue(script, args[0]);
    f32 distance = evtGetValue(script, args[1]);
    f32 delta;
    if (mode == 0.0f)
    {
        if (npc->flippedTo3d == 0)
        {
            delta = (x + (distance / 2.0f) * npc->axisMovementUnit) - npc->position.x;
            x = npc->position.x + delta;
        }
        else
        {
            delta = (z + (distance / 2.0f) * npc->axisMovementUnit) - npc->position.z;
            z = npc->position.z + delta;
        }
    }
    else
    {
        delta = (y + (distance / 2.0f) * npc->unitWork[2]) - npc->position.y;
        y = npc->position.y + delta;
    }
    s32 steps = (s32) fabsf(delta);
    evtSetValue(script, args[2], (s32) x);
    evtSetValue(script, args[3], (s32) y);
    evtSetValue(script, args[4], (s32) z);
    evtSetValue(script, args[5], steps * 20);
    return EVT_RET_CONTINUE;
}

void fn_8021E784(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->m_Anim.rotation.y = 0.0f;
    fn_801CB814(npc, part, pos);
}

// Spins the NPC around its vertical axis, 6 turns per second. Never ends by itself.
s32 fn_8021E790(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
        npc->m_Anim.rotation.y = 0.0f;
    npc->m_Anim.rotation.y =
        reviseAngle(2160.0f * npc->deltaSeconds + npc->m_Anim.rotation.y);
    return EVT_RET_BLOCK_WEAK;
}

// Turns the NPC to Mario and returns the point at the given distance in his direction
s32 fn_8021E7E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 npcPos;
    npcPos.x = npc->position.x;
    npcPos.y = npc->position.y;
    npcPos.z = npc->position.z;
    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (npc->flippedTo3d == 0)
        marioPos.z = npcPos.z;
    f32 distance = evtGetValue(script, args[0]);
    f32 angle = angleABf(npcPos.x, npcPos.z, marioPos.x, marioPos.z);
    if (npc->flippedTo3d == 0)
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
    f32 x = npcPos.x + distance * sinf(DEG_TO_RAD(angle));
    f32 y = npcPos.y;
    f32 z = npcPos.z + distance * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[1], (s32) x);
    evtSetValue(script, args[2], (s32) y);
    evtSetValue(script, args[3], (s32) z);
    return EVT_RET_CONTINUE;
}

s32 fn_8021E9D8(EvtEntry * script, bool isFirstCall);
s32 fn_8021EC10(EvtEntry * script, bool isFirstCall);

// Turns the NPC to Mario, saves the angle in unitWork[11], and returns a point 20 units past
// Mario and whether the NPC is at most 26 units away from him
s32 fn_8021E9D8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 npcPos;
    npcPos.x = npc->position.x;
    npcPos.y = npc->position.y;
    npcPos.z = npc->position.z;
    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (npc->flippedTo3d == 0)
        marioPos.z = npcPos.z;
    f32 distance = distABf(npcPos.x, npcPos.z, marioPos.x, marioPos.z);
    f32 angle = angleABf(npcPos.x, npcPos.z, marioPos.x, marioPos.z);
    npc->unitWork[11] = (s32) angle;
    if (npc->flippedTo3d == 0)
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
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
        angle = npc->axisMovementUnit > 0 ? 90.0f : 270.0f;
    f32 x = marioPos.x + 20.0f * sinf(DEG_TO_RAD(angle));
    f32 y = npcPos.y;
    f32 z = marioPos.z + 20.0f * -cosf(DEG_TO_RAD(angle));
    s32 close = distance <= 26.0f;
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) y);
    evtSetValue(script, args[2], (s32) z);
    evtSetValue(script, args[3], close);
    return EVT_RET_CONTINUE;
}

// Returns the point 50 units away from the NPC in the direction saved in unitWork[11]
s32 fn_8021EC10(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    f32 angle = npc->unitWork[11];
    f32 x = npc->position.x + 50.0f * sinf(DEG_TO_RAD(angle));
    f32 y = npc->position.y;
    f32 z = npc->position.z + 50.0f * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) y);
    evtSetValue(script, args[2], (s32) z);
    return EVT_RET_CONTINUE;
}

}
