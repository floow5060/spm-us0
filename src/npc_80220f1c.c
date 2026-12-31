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

EffEntry * fn_800AF728(s32 type, f32 x, f32 y, f32 z);
f32 fn_801C2834(NPCEntry * npc);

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

s32 fn_80220F1C(EvtEntry * script, bool isFirstCall);

s32 fn_80220F1C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc;
    EvtScriptCode * args = script->pCurData;
    npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    s32 mode = evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_CRAZEE_DAYZEE)
            templateId = 218;
        else if (npc->tribeId == NPC_AMAZY_DAYZEE)
            templateId = 303;
        else
            templateId = 352;
        pos.y += 0.4f * fn_801C2834(npc);
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        switch (mode)
        {
            case 0:
            case 1:
                child->position.z += 2.0f;
                break;
            case 2:
            case 3:
                child->position.x -= 2.0f;
                break;
        }
        child->position.y += 10.0f;
        child->dayzeeSong.effect = fn_800AF728(0, child->position.x, child->position.y,
                                              child->position.z);
        NPCPart * part = npcGetPartById(child, 1);
        child->dayzeeSong.hitboxScaleX = part->hitboxScale.x;
        child->dayzeeSong.hitboxScaleY = part->hitboxScale.y;
        child->dayzeeSong.soundActive = 1;
        child->dayzeeSong.soundId = spsndSFXOn_3D("SFX_E_PANSY_SING1", &child->position);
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

// NOT_DECOMPILED fn_80221138

}
