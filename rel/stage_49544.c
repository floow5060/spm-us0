// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

extern s32 lbl_1_bss_E74;
extern s32 lbl_1_bss_E78;

s32 fn_1_49544(EvtEntry * script, bool isFirstCall);
s32 fn_1_49578(EvtEntry * script, bool isFirstCall);

s32 fn_1_49544(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_E74);
    return EVT_RET_CONTINUE;
}

s32 fn_1_49578(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_E78);
    return EVT_RET_CONTINUE;
}

}
