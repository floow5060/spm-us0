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
void fn_8021F648(NPCEntry * npc);
void fn_8021F68C(NPCEntry * npc);
void fn_8021F6D0(NPCEntry * npc);
s32 fn_8021F730(EvtEntry * script, bool isFirstCall);
s32 fn_8021F7D4(EvtEntry * script, bool isFirstCall);
BOOL fn_8021F830(NPCEntry * npc);
BOOL fn_8021F8C4(NPCEntry * npc);
s32 fn_8021F950(EvtEntry * script, bool isFirstCall);
s32 fn_8021FB78(EvtEntry * script, bool isFirstCall);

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
void fn_8021F648(NPCEntry * npc)
{
    if (npc->unitWork[2] != 0)
    {
        evtDeleteID(npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
}

// Ends the script whose id is in unitWork[3]
void fn_8021F68C(NPCEntry * npc)
{
    if (npc->unitWork[3] != 0)
    {
        evtDeleteID(npc->unitWork[3]);
        npc->unitWork[3] = 0;
    }
}

void fn_8021F6D0(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    setCheckBounds(npc);
}

// Checks horizontal distance while the camera is in 2D
s32 fn_8021F730(EvtEntry * script, bool isFirstCall)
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

s32 fn_8021F7D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setCheckBounds((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

BOOL fn_8021F830(NPCEntry * npc)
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

BOOL fn_8021F8C4(NPCEntry * npc)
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

s32 fn_8021F950(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        if (npc->flippedTo3d == 0)
            pos.x += 12 * npc->axisMovementUnit;
        else
            pos.z += 12 * npc->axisMovementUnit;
        pos.y += 5.0f;

        MiscSetupDataV6 setup;
        memset(&setup, 0, sizeof(setup));
        setup.unknown_0x04 = 4000;
        setup.unknown_0x08 = 4000;
        setup.unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup.unknown_0x54 = (Unk) npc->flippedTo3d;
        setup.unknown_0x58 = 0xffffff;
        setup.gravityRotation = npc->gravRotation;
        s32 templateId;
        if (npc->tribeId == NPC_SQUIG)
            templateId = 149;
        else if (npc->tribeId == NPC_SQUOINKER)
            templateId = 284;
        else if (npc->tribeId == NPC_SQUOG)
            templateId = 252;
        else
            templateId = 370;
        NPCEntry * child = npcEntryFromSetupEnemy(0, &pos, templateId, &setup);
        script->tempS[0] = (s32) child;
        child->flippedTo3d = npc->flippedTo3d;
        child->axisMovementUnit = npc->axisMovementUnit;
        fn_801C90E4(child);
        if (npc->flippedTo3d == 1)
            child->flipAngle = 270.0f;
        script->tempS[1] = child->onSpawnEvtId;
    }

    // The projectile's own script starts after its spawn script
    NPCEntry * child = (NPCEntry *) script->tempS[0];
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
    return EVT_RET_BLOCK_WEAK;
}

// Returns 1 if Mario is in 3D, otherwise 0
s32 fn_8021FB78(EvtEntry * script, bool isFirstCall)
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

void fn_8021FBE4(NPCEntry * npc, Vec3 * min, Vec3 * max);
void fn_8021FC34(NPCEntry * npc);
void fn_8021FC44(NPCEntry * npc);

void fn_8021FBE4(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 3.0f;
    max->x += 3.0f;
    min->y -= 3.0f;
    max->y += 3.0f;
    min->z -= 3.0f;
    max->z += 3.0f;
}

void fn_8021FC34(NPCEntry * npc)
{
    npc->m_Anim.flags &= ~0x80;
}

void fn_8021FC44(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    npc->unitWork[2] = 1;
    npc->flag10 &= ~3;
    npc->flags_398 |= 1;
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 4);
    typedef void (*HitCallback)(NPCEntry *, NPCPart *);
    HitCallback callback = (HitCallback) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
}

}
