// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/shell_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_5A90C(EvtEntry * script, bool isFirstCall);

s32 fn_1_5A90C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_E90->unknown_0xb4);
    return EVT_RET_CONTINUE;
}

}
