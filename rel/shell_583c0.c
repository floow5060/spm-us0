// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/shell_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_583C0(EvtEntry * script, bool isFirstCall);
s32 fn_1_583F0(EvtEntry * script, bool isFirstCall);

s32 fn_1_583C0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_1_5DE9C(&lbl_1_bss_E90->lives);
    return EVT_RET_CONTINUE;
}

s32 fn_1_583F0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 out = args[0];
    evtSetValue(script, out, fn_1_5DEF8(&lbl_1_bss_E90->lives));
    return EVT_RET_CONTINUE;
}

}
