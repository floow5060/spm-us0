// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/eff/eff_spm_hit.h>

extern "C" {

s32 fn_1_38504(EvtEntry * script, bool isFirstCall);

s32 fn_1_38504(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    effSpmHitEntry(x, y, z, 0, 0);
    return EVT_RET_CONTINUE;
}

}
