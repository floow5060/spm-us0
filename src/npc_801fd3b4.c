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

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status);
s32 fn_801FD624(NPCEntry * npc, s32 mode);
BOOL fn_801FD698(NPCEntry * npc);
BOOL fn_801FD6DC(NPCEntry * npc);
BOOL fn_801FD720(NPCEntry * npc);

s32 fn_801FD624(NPCEntry * npc, s32 mode)
{
    if (!npc->unitWork[1])
        return 1;
    NPCPart * part = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc) != 0);
    return fn_801E2C64(npc, mode, part, 0);
}

// fn_801B11C4, but false if the player is too far away
BOOL fn_801FD698(NPCEntry * npc)
{
    return !fn_801FD720(npc) ? false : fn_801B11C4(npc);
}

// fn_801B1728, but also true if the player is too far away
BOOL fn_801FD6DC(NPCEntry * npc)
{
    return !fn_801FD720(npc) ? true : fn_801B1728(npc);
}

// Returns whether the player is within 250 units, and less than 100 above or 175 below the NPC
BOOL fn_801FD720(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (!npc->flippedTo3d)
    {
        if (250.0f <= fabsf(npc->position.x - mario->position.x))
            return false;
        if (100.0f <= mario->position.y - npc->position.y)
            return false;
        if (-175.0f >= mario->position.y - npc->position.y)
            return false;
    }
    else
    {
        if (100.0f <= mario->position.y - npc->position.y)
            return false;
        if (-175.0f >= mario->position.y - npc->position.y)
            return false;
        if (distABf(npc->position.x, npc->position.z, mario->position.x,
                    mario->position.z) > 250.0f)
            return false;
    }
    return true;
}

s32 npc_jugemu_toss_spiny(EvtEntry * script, bool isFirstCall);
s32 lakitu_count_spinies(EvtEntry * script, bool isFirstCall);

s32 npc_jugemu_toss_spiny(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    s32 templateId = evtGetValue(script, args[0]);
    NPCEntry * child;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        if (!npc->flippedTo3d)
        {
            pos.x += 10.0f * npc->axisMovementUnit;
            pos.y += 35.0f;
            pos.z += 3.0f;
        }
        else
        {
            pos.x += 3.0f;
            pos.y += 35.0f;
            pos.z += 10.0f * npc->axisMovementUnit;
        }
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[0] = 1;
        child->flag8 |= 0x10000;
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        // Store the new ID in the first free slot.
        if (npc->unitWork[3] == 0)
            npc->unitWork[3] = child->id;
        else if (npc->unitWork[4] == 0)
            npc->unitWork[4] = child->id;
        else if (npc->unitWork[5] == 0)
            npc->unitWork[5] = child->id;
        else if (npc->unitWork[6] == 0)
            npc->unitWork[6] = child->id;
        else if (npc->unitWork[7] == 0)
            npc->unitWork[7] = child->id;
        else if (npc->unitWork[8] == 0)
            npc->unitWork[8] = child->id;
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
        EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
        entry->ownerNPC = child;
        child->unkEvtId = entry->id;
        child->unknown_0x42c = 0;
        child->unknown_0x428 = 0;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Discard stale IDs before counting the Spinies of the requested tribe.
s32 lakitu_count_spinies(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 count = 0;
    s32 tribeId = evtGetValue(script, args[0]);
    for (s32 i = 0; i < 6; i++)
    {
        if (npc->unitWork[i + 3] != 0)
        {
            NPCEntry * child = npcIdToPtr(npc->unitWork[i + 3]);
            if (child == NULL || child->tribeId != tribeId)
                npc->unitWork[i + 3] = 0;
            else
                count++;
        }
    }
    evtSetValue(script, args[1], count);
    return EVT_RET_CONTINUE;
}

s32 fn_801FDFE4(EvtEntry * script, bool isFirstCall);

s32 fn_801FDFE4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->previousMoveMode);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801FD3B4
// NOT_DECOMPILED fn_801FD824

}
