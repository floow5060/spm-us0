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


extern EvtScriptCode lbl_803F8E48[];
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status);
s32 fn_801E146C(NPCEntry * npc, s32 mode);

s32 fn_801E146C(NPCEntry * npc, s32 mode)
{
    s32 result = fn_801E2C64(npc, mode, npcGetPartById(npc, 1), 0);
    switch (mode)
    {
        case 1:
        case 2:
            npc->templateMoveScript = lbl_803F8E48;
            npc->flag8 |= 8;
            break;
    }
    return result;
}

s32 fn_801E14E8(EvtEntry * script, bool isFirstCall);

s32 fn_801E14E8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtVar out = args[0];
    f32 max = evtGetFloat(script, args[1]);
    evtSetValue(script, out, (s32) ((1.0f + max) * (rand() / 32768.0f)));
    return EVT_RET_CONTINUE;
}

NPCEntry * fn_801C8F5C(s32 id);
static inline void initChildSetup(MiscSetupDataV6 * setup, NPCEntry * parent)
{
    memset(setup, 0, sizeof(*setup));
    setup->unknown_0x04 = 4000;
    setup->unknown_0x08 = 4000;
    setup->unknown_0x50 = (u32) parent->axisMovementUnit;
    setup->unknown_0x54 = (u32) parent->flippedTo3d;
}

static inline void startChildScript(NPCEntry * child)
{
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->elapsedTicks = 0;
}

s32 fn_801E1590(EvtEntry * script, bool isFirstCall);

// Spawn a pair with destinations on opposite sides of the owner.
s32 fn_801E1590(EvtEntry * script, bool isFirstCall)
{
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        Vec3 offset;
        if (!npc->flippedTo3d)
            offset = (Vec3) {75.0f, 0.0f, 0.0f};
        else
            offset = (Vec3) {0.0f, 0.0f, 75.0f};
        NPCEntry * first = npcEntryFromSetupEnemy(0, &pos, 117, setup);
        script->tempS[0] = first->id;
        first->unitWork[2] = (s32) (pos.x - offset.x);
        first->unitWork[3] = (s32) (pos.z - offset.z);
        first->unitWork[1] = 1;
        NPCEntry * second = npcEntryFromSetupEnemy(0, &pos, 117, setup);
        script->tempS[1] = second->id;
        second->unitWork[2] = (s32) (pos.x + offset.x);
        second->unitWork[3] = (s32) (pos.z + offset.z);
        second->unitWork[1] = 1;
        script->tempS[2] = first->onSpawnEvtId;
        script->tempS[3] = second->onSpawnEvtId;
    }
    NPCEntry * first = fn_801C8F5C(script->tempS[0]);
    NPCEntry * second = fn_801C8F5C(script->tempS[1]);
    if (script->tempS[2] != 0)
    {
        if (evtCheckID(script->tempS[2]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[2] = 0;
    }
    if (script->tempS[3] != 0)
    {
        if (evtCheckID(script->tempS[3]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[3] = 0;
    }
    if (script->tempS[2] == 0 && script->tempS[3] == 0)
    {
        startChildScript(first);
        startChildScript(second);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
