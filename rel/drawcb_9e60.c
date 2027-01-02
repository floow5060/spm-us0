// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/npcdrv.h>
#include <spm/animdrv.h>

extern "C" {

extern const char lbl_1_rodata_E9A8[];
s32 fn_1_9C98(void * param, s32 grpIdx, Mtx34 mtx);

s32 fn_1_9E60(EvtEntry * script, bool isFirstCall);

s32 fn_1_9E60(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCEntry * npc = npcNameToPtr(lbl_1_rodata_E9A8);
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_1_9C98, npc);
    return EVT_RET_CONTINUE;
}

}
