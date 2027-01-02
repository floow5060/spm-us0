// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>

extern "C" {

s32 fn_1_1796C(EvtEntry * script, bool isFirstCall);

s32 fn_1_1796C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * text = (const char *) evtGetValue(script, args[0]);
    if (text)
        evtSetValue(script, args[1], (s32) (strlen(text) / 2));
    else
        evtSetValue(script, args[1], 0);
    return EVT_RET_CONTINUE;
}

}
