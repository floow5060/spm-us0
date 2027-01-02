// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_D580(EvtEntry * script, bool isFirstCall);
s32 fn_1_D604(EvtEntry * script, bool isFirstCall);

s32 fn_1_D580(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 value = (u32) evtGetValue(script, args[0]);
    evtSetValue(NULL, GSW(205), (u8) (value >> 24));
    evtSetValue(NULL, GSW(206), (u8) (value >> 16));
    evtSetValue(NULL, GSW(207), (u8) (value >> 8));
    evtSetValue(NULL, GSW(208), (u8) value);
    return EVT_RET_CONTINUE;
}

s32 fn_1_D604(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 value = 0;
    value |= (u32) evtGetValue(NULL, GSW(205)) << 24;
    value |= (u32) evtGetValue(NULL, GSW(206)) << 16;
    value |= (u32) evtGetValue(NULL, GSW(207)) << 8;
    value |= (u32) evtGetValue(NULL, GSW(208));
    evtSetValue(script, args[0], (s32) value);
    return EVT_RET_CONTINUE;
}

}
