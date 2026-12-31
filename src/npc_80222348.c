/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_npc.h>
#include <spm/memory.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

extern const char * lbl_80481828[12];

s32 fn_80222348(void * param, s32 groupIdx, Mtx34 model);
s32 fn_802223C8(EvtEntry * script, bool isFirstCall);
void fn_80222408(NPCEntry * npc, Vec3 * min, Vec3 * max);

s32 fn_80222348(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (u32 i = 0; i < sizeof(lbl_80481828) / sizeof(lbl_80481828[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_80481828[i]))
            return 1;
    }
    return 0;
}

s32 fn_802223C8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_80222348, npc);
    return EVT_RET_CONTINUE;
}

// Enlarges the bounding box
void fn_80222408(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 10.0f;
    max->x += 10.0f;
    min->y -= 5.0f;
    max->y += 15.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

}
