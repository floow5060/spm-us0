// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/shell_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_5B548(EvtEntry * script, bool isFirstCall);
s32 fn_1_5B578(EvtEntry * script, bool isFirstCall);

s32 fn_1_5B548(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_1_622C0(&lbl_1_bss_E90->menu);
    return EVT_RET_CONTINUE;
}

s32 fn_1_5B578(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_1_622B4(&lbl_1_bss_E90->menu);
    return EVT_RET_CONTINUE;
}

}
