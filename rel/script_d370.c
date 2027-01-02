// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_D370(EvtEntry * script, bool isFirstCall);
s32 fn_1_D3F4(EvtEntry * script, bool isFirstCall);

s32 fn_1_D370(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 value = (u32) evtGetValue(script, args[0]);
    evtSetValue(NULL, GSW(201), (u8) (value >> 24));
    evtSetValue(NULL, GSW(202), (u8) (value >> 16));
    evtSetValue(NULL, GSW(203), (u8) (value >> 8));
    evtSetValue(NULL, GSW(204), (u8) value);
    return EVT_RET_CONTINUE;
}

s32 fn_1_D3F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 value = 0;
    value |= (u32) evtGetValue(NULL, GSW(201)) << 24;
    value |= (u32) evtGetValue(NULL, GSW(202)) << 16;
    value |= (u32) evtGetValue(NULL, GSW(203)) << 8;
    value |= (u32) evtGetValue(NULL, GSW(204));
    evtSetValue(script, args[0], (s32) value);
    return EVT_RET_CONTINUE;
}

}
