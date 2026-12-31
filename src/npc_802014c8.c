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

s32 fn_802014C8(EvtEntry * script, bool isFirstCall);

s32 fn_802014C8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 10.0f;
        if (!npc->flippedTo3d)
        {
            pos.x += 32 * npc->axisMovementUnit;
            pos.z += 1.0f;
        }
        else
        {
            pos.x -= 1.0f;
            pos.z += 32 * npc->axisMovementUnit;
        }
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        setup->gravityRotation = npc->gravRotation;
        child = npcEntryFromSetupEnemy(0, &pos, 106, setup);
        script->tempS[0] = (s32) child;
        npc->unitWork[4] = child->id;
        child->unitWork[0] = 180;
        child->unitWork[1] = 1000 * npc->axisMovementUnit;
        child->unitWork[2] = value;
        script->tempS[1] = child->onSpawnEvtId;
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

s32 fn_802016C8(EvtEntry * script, bool isFirstCall);

s32 fn_802016C8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 40.0f;
        if (!npc->flippedTo3d)
        {
            pos.x += 128 * npc->axisMovementUnit;
            pos.z += 1.0f;
        }
        else
        {
            pos.x -= 1.0f;
            pos.z += 128 * npc->axisMovementUnit;
        }
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        setup->gravityRotation = npc->gravRotation;
        child = npcEntryFromSetupEnemy(0, &pos, 108, setup);
        script->tempS[0] = (s32) child;
        child->unitWork[0] = 240;
        child->unitWork[1] = 1000 * npc->axisMovementUnit;
        child->unitWork[2] = value;
        script->tempS[1] = child->onSpawnEvtId;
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

s32 fn_802018C0(EvtEntry * script, bool isFirstCall);

s32 fn_802018C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unitWork[2] > 0)
    {
        NPCEntry * other = npcIdToPtr(npc->unitWork[2]);
        if (other != NULL)
            other->unitWork[3]++;
    }
    return EVT_RET_CONTINUE;
}



}
