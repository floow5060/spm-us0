// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_80058728(f32 value);

s32 fn_1_1AC2C(EvtEntry * script, bool isFirstCall);

s32 fn_1_1AC2C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    fn_80058728(evtGetFloat(script, args[0]));
    return EVT_RET_CONTINUE;
}

}
