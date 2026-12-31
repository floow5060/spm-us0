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

extern const char * lbl_8044C510[7];

s32 fn_80201908(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_80201988(EvtEntry * script, bool isFirstCall);
void fn_802019C8(NPCEntry * npc, Vec3 * min, Vec3 * max);

s32 fn_80201908(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (u32 i = 0; i < sizeof(lbl_8044C510) / sizeof(lbl_8044C510[0]); i++)
    {
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_8044C510[i]))
            return 1;
    }
    return 0;
}

s32 fn_80201988(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_80201908, npc);
    return EVT_RET_CONTINUE;
}

void fn_802019C8(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 10.0f;
    max->x += 10.0f;
    min->y -= 5.0f;
    max->y += 10.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

void fn_80201AF8(NPCEntry * npc);

void fn_80201AF8(NPCEntry * npc)
{
    if (npc->unitWork[1] != 0)
    {
        evtDeleteID(npc->unitWork[1]);
        npc->unitWork[1] = 0;
    }
}

// NOT_DECOMPILED fn_80201A1C
// NOT_DECOMPILED fn_80201B3C
// NOT_DECOMPILED bowser_spawn_fire

s32 fn_8020240C(EvtEntry * script, bool isFirstCall);

s32 fn_8020240C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.rotation.y = intplGetValue(INTPL_MODE_CUBIC_OUT, 1080.0f, 0.0f,
                                           evtGetValue(script, args[0]), 1000);
    return EVT_RET_CONTINUE;
}

}
