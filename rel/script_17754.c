// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_17754(EvtEntry * script, bool isFirstCall);
s32 fn_1_177E0(EvtEntry * script, bool isFirstCall);

s32 fn_1_17754(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 result;
    switch (evtGetValue(script, args[0]))
    {
        case 30:
            result = 1;
            break;
        case 31:
            result = 2;
            break;
        case 32:
            result = 3;
            break;
        default:
            result = 0;
            break;
    }
    evtSetValue(script, args[1], result);
    return EVT_RET_CONTINUE;
}

s32 fn_1_177E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 result;
    switch (evtGetValue(script, args[0]))
    {
        case 1:
            result = 30;
            break;
        case 2:
            result = 31;
            break;
        case 3:
            result = 32;
            break;
        default:
            result = 0;
            break;
    }
    evtSetValue(script, args[1], result);
    return EVT_RET_CONTINUE;
}

}
