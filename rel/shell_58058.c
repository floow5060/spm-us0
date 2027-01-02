// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/shell_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_58058(EvtEntry * script, bool isFirstCall);
s32 fn_1_58090(EvtEntry * script, bool isFirstCall);

s32 fn_1_58058(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_E90->unknown_0xc88);
    return EVT_RET_CONTINUE;
}

s32 fn_1_58090(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    lbl_1_bss_E90->unknown_0xc88 = evtGetValue(script, args[0]);
    return EVT_RET_CONTINUE;
}

}
