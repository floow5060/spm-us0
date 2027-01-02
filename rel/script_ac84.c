// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>
#include <spm/msgdrv.h>

extern "C" {

s32 fn_1_AC84(EvtEntry * script, bool isFirstCall);

s32 fn_1_AC84(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * text = (const char *) evtGetValue(script, args[0]);
    const char * key = (const char *) evtGetValue(script, args[1]);
    if (strcmp(text, msgSearch(key)) == 0)
        evtSetValue(script, args[2], 1);
    else
        evtSetValue(script, args[2], 0);
    return EVT_RET_CONTINUE;
}

}
