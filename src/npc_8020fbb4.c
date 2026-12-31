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

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_8020FBB4(EvtEntry * script, bool isFirstCall);
s32 fn_8020FBDC(EvtEntry * script, bool isFirstCall);
s32 fn_8020FC30(EvtEntry * script, bool isFirstCall);

s32 fn_8020FBB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801C90E4((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_8020FBDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    void * work = __memAlloc(HEAP_MAP, 0x180);
    npc->unitWork[0] = (s32) work;
    memset(work, 0, 0x180);
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

s32 fn_8020FC30(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 limit = npc->unitWork[6];
    switch (limit)
    {
        case 0:
            limit = 1;
            break;
        case 1:
            limit = 2;
            break;
        case 2:
            limit = 3;
            break;
    }
    s32 result = 0;
    if (npc->unitWork[9] < limit)
    {
        npc->unitWork[9]++;
        result = 1;
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

s32 fn_8021033C(EvtEntry * script, bool isFirstCall);
void fn_80210610(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80210620(NPCEntry * npc);

s32 fn_8021033C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 marioPos;
    f32 npcPos;
    if (!npc->flippedTo3d)
    {
        npcPos = npc->position.x;
        marioPos = mario->position.x;
    }
    else
    {
        npcPos = npc->position.z;
        marioPos = mario->position.z;
    }
    s32 result = 1;
    if (npc->axisMovementUnit == 1)
    {
        if (npcPos > marioPos)
            result = 0;
    }
    else if (npcPos < marioPos)
    {
        result = 0;
    }
    f32 height = mario->position.y - npc->position.y;
    if (-30.0f > height || 95.0f < height)
        result = 0;
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

void fn_80210610(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[12] = 10;
    fn_801CAEE0(npc, part, pos);
}

void fn_80210620(NPCEntry * npc)
{
    npc->unitWork[12] = 100;
}

// NOT_DECOMPILED fn_8020FCB8
// NOT_DECOMPILED fn_8020FF74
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


s32 fn_80210404(EvtEntry * script, bool isFirstCall);

s32 fn_80210404(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 25.0f;
        if (npc->flippedTo3d == 0)
            pos.x += 30 * npc->axisMovementUnit;
        else
            pos.z += 30 * npc->axisMovementUnit;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        switch (npc->tribeId)
        {
            case NPC_MAGIBLOT_R:
                templateId = 232;
                break;
            case NPC_MAGIBLOT_B:
                templateId = 233;
                break;
            case NPC_MAGIBLOT_Y:
                templateId = 234;
                break;
            default:
                templateId = 395;
                break;
        }
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        child->unitWork[6] = npc->unitWork[6];
        child->unitWork[5] = npc->id;
        npc->unitWork[5] = child->id;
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
// NOT_DECOMPILED fn_8021061C
// NOT_DECOMPILED fn_8021062C
// NOT_DECOMPILED fn_80210630
// NOT_DECOMPILED fn_80210700

}
