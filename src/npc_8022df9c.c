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

BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status);
void fn_8022DF9C(NPCEntry * npc);
void fn_8022DFE0(NPCEntry * npc);
s32 fn_8022E600(EvtEntry * script, bool isFirstCall);
s32 fn_8022E6E8(NPCEntry * npc, s32 mode);
s32 fn_8022E764(EvtEntry * script, bool isFirstCall);

void fn_8022DF9C(NPCEntry * npc)
{
    if (npc->unitWork[2] != 0)
    {
        evtDeleteID(npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
}

void fn_8022DFE0(NPCEntry * npc)
{
    npcGetPartById(npc, 1); // the original doesn't use the result
    npc->flag8 &= ~0x800;
    npc->unitWork[5] = 0;
    npc->m_Anim.rotation.y = 0.0f;
}

s32 fn_8022E600(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 animId = evtGetValue(script, args[0]);
    f32 previous = npc->m_Anim.rotation.y;
    if (isFirstCall)
        npc->m_Anim.rotation.y = 0.0f;
    npc->m_Anim.rotation.y += 180.0f / npc->unknown_0x614 * npc->deltaSeconds;
    if (previous < 270.0f && npc->m_Anim.rotation.y >= 270.0f)
    {
        if (npcSetAnim(npc, animId, 1))
            fn_801C144C(npc, 1);
    }
    if (npc->m_Anim.rotation.y < 360.0f)
        return EVT_RET_BLOCK_WEAK;
    npc->m_Anim.rotation.y = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 fn_8022E6E8(NPCEntry * npc, s32 mode)
{
    npcGetPartById(npc, 1); // the original doesn't use the result
    if (npc->unitWork[7] != 0)
        return 1;
    return fn_801E2C64(npc, mode, npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc) != 0), 0);
}

s32 fn_8022E764(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], npc->previousMoveMode);
    return EVT_RET_CONTINUE;
}

s32 fn_8022E798(EvtEntry * script, bool isFirstCall);

s32 fn_8022E798(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    EvtScriptCode mask = args[1];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    AnimPose * pose = animPoseGetAnimPosePtr(npc->m_Anim.m_nPoseId);
    if (enable)
        pose->flag |= mask;
    else
        pose->flag &= ~mask;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8022E02C
// NOT_DECOMPILED fn_8022E1B4
// NOT_DECOMPILED fn_8022E1D0
// NOT_DECOMPILED fn_8022E3B4
// NOT_DECOMPILED fn_8022E3D0
// NOT_DECOMPILED fn_8022E4B8
// NOT_DECOMPILED fn_8022E6D4

}
