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
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>
#include <spm/wpadmgr.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
f32 fn_801C2834(NPCEntry * npc);
s32 fn_80200D68(EvtEntry * script, bool isFirstCall);

s32 fn_80200D68(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 value = evtGetFloat(script, args[0]);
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
        pos.y += 0.75f * fn_801C2834(npc);
        memset(&data, 0, sizeof(data));
        setup->unknown_0x04 = 4000;
        setup->unknown_0x08 = 4000;
        setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup->unknown_0x54 = (Unk) npc->flippedTo3d;
        setup->unknown_0x58 = 4;
        s32 templateId = npc->tribeId == NPC_DULL_BONES ? 236 : 338;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->unitWork[1] = (s32) value;
        child->unitWork[2] = npc->axisMovementUnit;
        script->tempS[0] = (s32) child;
        child->flag8 |= 0x4000000;
        if (npc->flippedTo3d == 1)
            child->flipAngle = 270.0f;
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

s32 fn_80200A94(EvtEntry * script, bool isFirstCall);
s32 fn_80200D34(EvtEntry * script, bool isFirstCall);
void fn_80200F14(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80200F50(NPCEntry * npc);
s32 fn_80201438(EvtEntry * script, bool isFirstCall);

s32 fn_80200A94(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (!npc->flippedTo3d)
        marioPos.z = pos.z;
    evtSetValue(script, args[0], (s32) angleABf(pos.x, pos.z, marioPos.x, marioPos.z));
    return EVT_RET_CONTINUE;
}

s32 fn_80200D34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->previousMoveMode);
    return EVT_RET_CONTINUE;
}

void fn_80200F14(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CB814(npc, part, pos);
    npc->unitWork[0] = 1;
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
}

void fn_80200F50(NPCEntry * npc)
{
    fn_801CB9C4(npc);
    npc->moveMode = (NPCMoveMode) 12; // not in the enum yet
}

s32 fn_80201438(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    f32 speed = 1320 * npc->axisMovementUnit;
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = reviseAngle(npc->m_Anim.rotation.z + npc->deltaSeconds * speed);
    else
        npc->m_Anim.rotation.x = reviseAngle(npc->m_Anim.rotation.x + npc->deltaSeconds * speed);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80200B48(EvtEntry * script, bool isFirstCall);

// Set the facing direction and select a point near the player or the NPC.
s32 fn_80200B48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    s32 mode = evtGetValue(script, args[0]);
    f32 angle = evtGetValue(script, args[1]);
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
    f32 x, y, z;
    if (mode == 0)
    {
        x = mario->position.x + 10.0f * sinf(DEG_TO_RAD(angle));
        y = npc->position.y;
        z = mario->position.z + 10.0f * -cosf(DEG_TO_RAD(angle));
    }
    else
    {
        x = npc->position.x + 50.0f * sinf(DEG_TO_RAD(angle));
        y = npc->position.y;
        z = npc->position.z + 50.0f * -cosf(DEG_TO_RAD(angle));
    }
    evtSetValue(script, args[2], (s32) x);
    evtSetValue(script, args[3], (s32) y);
    evtSetValue(script, args[4], (s32) z);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80200F84
// NOT_DECOMPILED fn_802010F0

}
