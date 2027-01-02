// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

extern "C" {

s32 fn_1_9F68(EvtEntry * script, bool isFirstCall);

s32 fn_1_9F68(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 disabled = 0;
    if (marioKeyOffChk())
        disabled = 1;
    if (marioCtrlOffChk())
        disabled = 1;
    evtSetValue(script, args[0], disabled);
    return EVT_RET_CONTINUE;
}

}
