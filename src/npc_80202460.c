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

s32 fn_80202460(EvtEntry * script, bool isFirstCall);
s32 fn_802024F0(EvtEntry * script, bool isFirstCall);

s32 fn_80202460(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.pivotPoint.x = 0.0f;
    npc->m_Anim.pivotPoint.y = 20.0f;
    npc->m_Anim.pivotPoint.z = 0.0f;
    f32 speed = npc->unitWork[3] == -1 ? 120.0f : -120.0f;
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = reviseAngle(npc->deltaSeconds * speed + npc->m_Anim.rotation.z);
    else
        npc->m_Anim.rotation.x = reviseAngle(npc->deltaSeconds * speed + npc->m_Anim.rotation.x);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_802024F0(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        script->tempF[0] = npc->position.x;
        script->tempF[1] = npc->position.y;
    }
    if (distABf(script->tempF[0], script->tempF[1], npc->position.x, npc->position.y) > 25.0)
    {
        script->tempF[0] = npc->position.x;
        script->tempF[1] = npc->position.y;
        spsndSFXOn_3D("SFX_E_KORON_MOVE1", &npc->position);
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80202584(EvtEntry * script, bool isFirstCall);

// Plays a sound and shakes the camera if the NPC in unknown_0x724 is a Spiky Tromp
s32 fn_80202584(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unknown_0x724 != NULL && npc->unknown_0x724->tribeId == NPC_SPIKY_TROMP)
    {
        spsndSFXOn_3D("SFX_E_KORON_CRASH1", &npc->position);
        camShakeInit(1.0f, 1.0f, 0.0f, CAM_ID_3D, 200);
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802025EC

}
