// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/system.h>

extern "C" {

s32 fn_1_26300(EvtEntry * script, bool isFirstCall);

s32 fn_1_26300(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 min = evtGetValue(script, args[0]);
    s32 max = evtGetValue(script, args[1]);
    evtSetFloat(script, args[2], min + frand((f32) (max - min)));
    return EVT_RET_CONTINUE;
}

}
