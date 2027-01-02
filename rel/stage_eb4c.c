// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_800B6B44();

s32 fn_1_EB4C(EvtEntry * script, bool isFirstCall);

s32 fn_1_EB4C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    (void) script;
    fn_800B6B44();
    return EVT_RET_CONTINUE;
}

}
