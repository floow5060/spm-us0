/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <evt_cmd.h>

extern "C" {

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_801B15A8(NPCEntry * npc);
void fn_80249118(NPCEntry * npc);
void fn_8024915C(NPCEntry * npc);
void fn_802491A0(NPCEntry * npc);
s32 fn_80249200(EvtEntry * script, bool isFirstCall);
s32 fn_802492A4(EvtEntry * script, bool isFirstCall);
BOOL fn_80249300(NPCEntry * npc);
BOOL fn_80249394(NPCEntry * npc);
s32 fn_80249420(EvtEntry * script, bool isFirstCall);
s32 fn_80249740(EvtEntry * script, bool isFirstCall);

// Sets the distances for the attack and misc script checks, short in the depth of the NPC's view
static inline void setCheckBounds(NPCEntry * npc)
{
    if (npc->flippedTo3d == 0)
    {
        npc->unknown_0x550.x = 120.0f;
        npc->unknown_0x55c.x = 120.0f;
        npc->unknown_0x550.y = 120.0f;
        npc->unknown_0x55c.y = 120.0f;
        npc->unknown_0x550.z = 20.0f;
        npc->unknown_0x55c.z = 20.0f;
    }
    else
    {
        npc->unknown_0x550.x = 20.0f;
        npc->unknown_0x55c.x = 20.0f;
        npc->unknown_0x550.y = 120.0f;
        npc->unknown_0x55c.y = 120.0f;
        npc->unknown_0x550.z = 120.0f;
        npc->unknown_0x55c.z = 120.0f;
    }
}

// Ends the script whose id is in unitWork[2]
void fn_80249118(NPCEntry * npc)
{
    if (npc->unitWork[2] != 0)
    {
        evtDeleteID(npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
}

// Ends the script whose id is in unitWork[3]
void fn_8024915C(NPCEntry * npc)
{
    if (npc->unitWork[3] != 0)
    {
        evtDeleteID(npc->unitWork[3]);
        npc->unitWork[3] = 0;
    }
}

void fn_802491A0(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    setCheckBounds(npc);
}

// Checks horizontal distance while the camera is in 2D
s32 fn_80249200(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode out = args[0];
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, out, 0);
    if (!camCheck3d(mario->camId) && fabsf(mario->position.x - npc->position.x) > 400.0f)
        evtSetValue(script, out, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_802492A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setCheckBounds((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

BOOL fn_80249300(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (!fn_801B15A8(npc))
    {
        if (25.0f <= mario->position.y - npc->position.y)
            return false;
        if (-50.0f >= mario->position.y - npc->position.y)
            return false;
        return fn_801B11C4(npc);
    }
    return false;
}

BOOL fn_80249394(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (!fn_801B15A8(npc))
    {
        if (25.0f < mario->position.y - npc->position.y)
            return true;
        if (-50.0f > mario->position.y - npc->position.y)
            return true;
        return fn_801B1728(npc);
    }
    return true;
}

s32 fn_80249420(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], script->id);
    return EVT_RET_CONTINUE;
}

s32 fn_80249450(EvtEntry * script, bool isFirstCall);

// Waits for a time, then spawns an NPC in front of the owner and starts its script.
// Ends early if the given script has ended.
s32 fn_80249450(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    s32 evtId = evtGetValue(script, args[0]);
    f32 time = 0.001f * evtGetValue(script, args[1]); // milliseconds to seconds
    if (isFirstCall)
    {
        script->tempS[3] = 0;
        script->tempF[2] = 0.0f;
    }
    switch (script->tempS[3])
    {
        case 0:
            if (!evtCheckID(evtId))
                return EVT_RET_CONTINUE;
            script->tempF[2] += npc->deltaSeconds;
            if (script->tempF[2] < time)
                break;
            script->tempS[3]++;
            // Falls through
        case 1:
            if (!evtCheckID(evtId))
                return EVT_RET_CONTINUE;
            if (npc->moveMode != NPC_MOVE_WALK)
                return EVT_RET_CONTINUE;
            script->tempS[3]++;
            // Falls through
        case 2:
        {
            Vec3 pos;
            pos.x = npc->position.x;
            pos.y = npc->position.y;
            pos.z = npc->position.z;
            if (npc->flippedTo3d == 0)
                pos.x += 12 * npc->axisMovementUnit;
            else
                pos.z += 12 * npc->axisMovementUnit;
            pos.y += 8.0f;

            memset(&data, 0, sizeof(data));
            setup->unknown_0x04 = 4000;
            setup->unknown_0x08 = 4000;
            setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
            setup->unknown_0x54 = (Unk) npc->flippedTo3d;
            setup->unknown_0x58 = 0xffffff;
            setup->gravityRotation = npc->gravRotation;
            child = npcEntryFromSetupEnemy(0, &pos, 421, setup);
            script->tempS[0] = (s32) child;
            child->flippedTo3d = npc->flippedTo3d;
            child->axisMovementUnit = npc->axisMovementUnit;
            fn_801C90E4(child);
            if (npc->flippedTo3d == 1)
                child->flipAngle = 270.0f;
            script->tempS[1] = child->onSpawnEvtId;
            script->tempS[3]++;
            break;
        }
        case 3:
        {
            // The NPC's own script starts after its spawn script
            child = (NPCEntry *) script->tempS[0];
            if (script->tempS[1] != 0)
            {
                if (evtCheckID(script->tempS[1]))
                    return EVT_RET_BLOCK_WEAK;
                script->tempS[1] = 0;
            }
            if (script->tempS[1] == 0)
            {
                EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
                entry->ownerNPC = child;
                child->unkEvtId = entry->id;
                child->unknown_0x42c = 0;
                child->unknown_0x428 = 0;
                return EVT_RET_CONTINUE;
            }
            break;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

// Returns 1 if Mario is in 3D, otherwise 0
s32 fn_80249740(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode out = args[0];
    if (!marioCheck3d())
        evtSetValue(script, out, 0);
    else
        evtSetValue(script, out, 1);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802497AC
// NOT_DECOMPILED fn_802497BC

}
