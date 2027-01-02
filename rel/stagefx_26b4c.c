// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <msl/math.h>

extern "C" {

// REL constants in load order: frame divisor, base height and amplitude.
static const f32 lbl_1_rodata_33E08[] = {20.0f, 50.0f, 3.0f};

s32 fn_1_26B4C(EvtEntry * script, bool isFirstCall);

s32 fn_1_26B4C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    (void) script;
    NPCEntry * npc = npcNameToPtr("angel");
    f32 phase = gp->frameCounter / lbl_1_rodata_33E08[0];
    npc->position.y = lbl_1_rodata_33E08[1] + lbl_1_rodata_33E08[2] * sinf(phase);
    return EVT_RET_CONTINUE;
}

}
