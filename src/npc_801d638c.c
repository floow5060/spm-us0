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

s32 fn_801D0B64();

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
    child->unknown_0x42c = 0;
    child->unknown_0x428 = 0;
}

s32 fn_801D65D0(EvtEntry * script, bool isFirstCall);

// NOT_DECOMPILED fn_801D638C

s32 fn_801D65D0(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original does not use the result
    MiscSetupDataV6 * setup = &data;
    if (isFirstCall)
    {
        if (fn_801D0B64() <= 1)
            return EVT_RET_CONTINUE;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        setup->gravityRotation = npc->gravRotation;
        Vec3 pos;
        pos.x = script->lwF[10];
        pos.y = script->lwF[11];
        pos.z = script->lwF[12];
        s32 templateId;
        if (npc->tribeId == NPC_BARRIBAD)
            templateId = 87;
        else if (npc->tribeId == NPC_SOBARRIBAD)
            templateId = 299;
        else
            templateId = 384;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        child->unitWorkF[4] = 110.0f;
        child->unitWorkF[2] = script->lwF[8];
        child->unitWorkF[3] = script->lwF[9];
        NPCPart * part = npcGetPartById(child, 1);
        child->unitWorkF[5] = part->hitboxScale.x;
        child->unitWorkF[6] = part->hitboxScale.y;
        part->hitboxScale.y = 0.0f;
        part->hitboxScale.x = 0.0f;
        child->m_Anim.scale.x = 0.2f;
        child->m_Anim.scale.y = 0.2f;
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
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_801D6788

}
