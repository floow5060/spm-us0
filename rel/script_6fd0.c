// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_6FD0(EvtEntry * script, bool isFirstCall);

s32 fn_1_6FD0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 found = 0;
    if (evtGetValue(NULL, GSWF(530)))
        found = 1;
    if (evtGetValue(NULL, GSWF(531)))
        found = 1;
    if (evtGetValue(NULL, GSWF(532)))
        found = 1;
    evtSetValue(script, args[0], found);
    return EVT_RET_CONTINUE;
}

}
