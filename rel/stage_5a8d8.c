// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern s32 lbl_1_bss_E9C;

s32 fn_1_5A8D8(EvtEntry * script, bool isFirstCall);

s32 fn_1_5A8D8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_E9C);
    return EVT_RET_CONTINUE;
}

}
