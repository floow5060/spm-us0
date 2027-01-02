// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/turn_battle.h>

extern "C" {

s32 fn_1_27BF4(EvtEntry * script, bool isFirstCall);

s32 fn_1_27BF4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_1_bss_920->finished = 1;
    return EVT_RET_CONTINUE;
}

}
