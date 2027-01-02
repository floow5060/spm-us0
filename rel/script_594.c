// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_594(EvtEntry * script, bool isFirstCall);

s32 fn_1_594(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (evtGetValue(NULL, GF(5)))
    {
        evtSetValue(script, args[0], 0);
        return EVT_RET_CONTINUE;
    }
    s32 count = 0;
    if (evtGetValue(NULL, GF(0)))
        count++;
    if (!evtGetValue(NULL, GF(1)))
        count++;
    if (evtGetValue(NULL, GF(2)))
        count++;
    if (!evtGetValue(NULL, GF(3)))
        count++;
    if (evtGetValue(NULL, GF(4)))
        count++;
    if (count >= 5)
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

}
