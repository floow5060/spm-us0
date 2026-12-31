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
#include <spm/hitdrv.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

extern NPCTribeAnimDef lbl_8046CCD0[28];
extern NPCTribeAnimDef lbl_8046CDB0[28];

s32 fn_801E2E58(NPCEntry * npc);
void fn_80214434(NPCEntry * npc);
void fn_80214784(NPCPart * part, Unk updateArg);
s32 fn_80214B4C(EvtEntry * script, bool isFirstCall);
s32 fn_80214F00(EvtEntry * script, bool isFirstCall);
s32 fn_80214F78(EvtEntry * script, bool isFirstCall);
s32 fn_80214FC8(EvtEntry * script, bool isFirstCall);

// Selects the table by unitWork[9], and its second half if one of the lowest two bits of flag10
// is set
static inline void selectAnims(NPCEntry * npc)
{
    if (npc->unitWork[8] == 0)
    {
        if (npc->unitWork[9] != 0)
        {
            npc->m_Anim.tribeAnims = lbl_8046CDB0;
            if (npc->flag10 & 3)
                npc->m_Anim.tribeAnims = &lbl_8046CDB0[14];
        }
        else
        {
            npc->m_Anim.tribeAnims = lbl_8046CCD0;
            if (npc->flag10 & 3)
                npc->m_Anim.tribeAnims = &lbl_8046CCD0[14];
        }
    }
}

// Sets the range of the attack and script checks
static inline void setRange(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x550.x = 100.0f;
        npc->unknown_0x55c.x = 100.0f;
        npc->unknown_0x550.y = 300.0f;
        npc->unknown_0x55c.y = 300.0f;
        npc->unknown_0x550.z = 20.0f;
        npc->unknown_0x55c.z = 20.0f;
    }
    else
    {
        npc->unknown_0x550.x = 100.0f;
        npc->unknown_0x55c.x = 100.0f;
        npc->unknown_0x550.y = 300.0f;
        npc->unknown_0x55c.y = 300.0f;
        npc->unknown_0x550.z = 80.0f;
        npc->unknown_0x55c.z = 80.0f;
    }
}

void fn_80214434(NPCEntry * npc)
{
    if (!(npc->flag8 & 0x40))
        selectAnims(npc);
    npc->flag8 &= ~0x800;
    npc->m_Anim.unknown_0x4c.x = 0.0f;
    setRange(npc);
}

void fn_80214784(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    NPCEntry * npc = part->owner;
    marioGetPtr(); // the original doesn't use the result
    npc->unknown_0x4a4 = 0.0f;
}

s32 fn_80214B4C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    selectAnims((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_80214F00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setRange((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_80214F78(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], fn_801E2E58(npc));
    return EVT_RET_CONTINUE;
}

s32 fn_80214FC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801C90E4((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_802151E8(EvtEntry * script, bool isFirstCall);

s32 fn_802151E8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 angle = evtGetFloat(script, args[0]);
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = reviseAngle(angle);
    else
        npc->m_Anim.rotation.x = reviseAngle(angle);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8021450C
// NOT_DECOMPILED fn_802147C0
// NOT_DECOMPILED fn_80214BB4
// NOT_DECOMPILED fn_80214F64

BOOL fn_801BBC0C(HitCheckQuery * query, HitObj * hit);
s32 fn_80214FF0(EvtEntry * script, bool isFirstCall);

// Check the downward path at both the player and NPC positions.
s32 fn_80214FF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (mario->position.y > npc->position.y)
    {
        npc->flag8 |= 0x800;
        return EVT_RET_BLOCK_WEAK;
    }

    HitCheckQuery query;
    query.targetPos.x = npc->position.x;
    query.targetPos.y = npc->position.y;
    query.targetPos.z = npc->position.z;
    query.targetPos.y -= npc->tribeScaleY;
    query.userWork = npc;
    query.targetDistance = 15.0f;
    query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
    for (s32 i = 0; i < 17; i++)
    {
        if (query.targetPos.y < 30.0f + mario->position.y)
            break;
        if (query.targetPos.y < 0.0f)
        {
            npc->flag8 |= 0x800;
            return EVT_RET_BLOCK_WEAK;
        }
        if (!npc->flippedTo3d)
            query.targetPos.x = npc->position.x;
        else
            query.targetPos.z = npc->position.z;
        if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        {
            npc->flag8 |= 0x800;
            return EVT_RET_BLOCK_WEAK;
        }
        if (!npc->flippedTo3d)
            query.targetPos.x = mario->position.x;
        else
            query.targetPos.z = mario->position.z;
        if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        {
            npc->flag8 |= 0x800;
            return EVT_RET_BLOCK_WEAK;
        }
        query.targetPos.y -= 15.0f;
    }
    npc->flag8 &= ~0x800;
    return EVT_RET_BLOCK_WEAK;
}

}
