/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/system.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {


s32 fn_801F9740(EvtEntry * script, bool isFirstCall);
s32 fn_801F982C(EvtEntry * script, bool isFirstCall);
s32 fn_801F9890(EvtEntry * script, bool isFirstCall);

s32 fn_801F9740(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 target;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    if (!npc->flippedTo3d)
        target.z = pos.z;
    f32 angle = angleABf(pos.x, pos.z, target.x, target.z);
    if (!npc->flippedTo3d)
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
    return EVT_RET_CONTINUE;
}

// Sets the distances for the attack and misc script checks, short in the depth of the NPC's view
static inline void setCheckBounds(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x550.x = 150.0f;
        npc->unknown_0x55c.x = 150.0f;
        npc->unknown_0x550.y = 80.0f;
        npc->unknown_0x55c.y = 80.0f;
        npc->unknown_0x550.z = 20.0f;
        npc->unknown_0x55c.z = 20.0f;
    }
    else
    {
        npc->unknown_0x550.x = 20.0f;
        npc->unknown_0x55c.x = 20.0f;
        npc->unknown_0x550.y = 80.0f;
        npc->unknown_0x55c.y = 80.0f;
        npc->unknown_0x550.z = 150.0f;
        npc->unknown_0x55c.z = 150.0f;
    }
}

s32 fn_801F982C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setCheckBounds((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_801F9890(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    s32 result = 0;
    if (!(mario->dispFlags & 0x800000))
        result = 1;
    if (npc->unitWork[2] != 0)
        result = 1;
    if (npcIdToPtr(npc->unitWork[1]) != NULL)
        result = 0;
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F9928(NPCEntry * npc, NPCPart * part, Vec3 * pos);

void fn_801F9928(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    if (npc->unitWork[3] != 0)
        npc->unitWork[5] = 1;
    fn_801CAEE0(npc, part, pos);
}

void fn_801CB16C(NPCEntry * npc);
void fn_801F9940(NPCEntry * npc);

void fn_801F9940(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F9944(NPCEntry * npc, NPCPart * part, Vec3 * pos);

void fn_801F9944(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    if (npc->unitWork[3] != 0)
        npc->unitWork[5] = 1;
    fn_801CB814(npc, part, pos);
}

void fn_801CB9C4(NPCEntry * npc);
void fn_801F995C(NPCEntry * npc);

void fn_801F995C(NPCEntry * npc)
{
    fn_801CB9C4(npc);
}

BOOL fn_801B15A8(NPCEntry * npc);
BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_801F9960(NPCEntry * npc);
BOOL fn_801F99F4(NPCEntry * npc);

BOOL fn_801F9960(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (!fn_801B15A8(npc))
    {
        if (75.0f <= mario->position.y - npc->position.y)
            return false;
        if (-25.0f >= mario->position.y - npc->position.y)
            return false;
        return fn_801B11C4(npc);
    }
    return false;
}

BOOL fn_801F99F4(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (!fn_801B15A8(npc))
    {
        if (75.0f < mario->position.y - npc->position.y)
            return true;
        if (-25.0f > mario->position.y - npc->position.y)
            return true;
        return fn_801B1728(npc);
    }
    return true;
}

}
