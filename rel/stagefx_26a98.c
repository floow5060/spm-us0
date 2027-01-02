// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario.h>
#include <msl/math.h>

extern "C" {

// Frame divisor and amplitude in the stage constant pool.
static const f32 lbl_1_rodata_33CB0[] = {20.0f, 3.0f};

s32 fn_1_26A98(EvtEntry * script, bool isFirstCall);

s32 fn_1_26A98(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 base = evtGetFloat(script, LW(2));
    f32 phase = gp->frameCounter / lbl_1_rodata_33CB0[0];
    evtSetFloat(script, args[0], base + lbl_1_rodata_33CB0[1] * sinf(phase));
    return EVT_RET_CONTINUE;
}

}
