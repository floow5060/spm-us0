// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

EffEntry * fn_8024E0B0(s32 unused, f32 x, f32 y, f32 z);
EffEntry * fn_8024DD50(s32 unused, f32 x, f32 y, f32 z);

s32 fn_1_D12C(EvtEntry * script, bool isFirstCall);
s32 fn_1_D1B0(EvtEntry * script, bool isFirstCall);

s32 fn_1_D12C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_8024E0B0(0, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_D1B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_8024DD50(0, x, y, z);
    return EVT_RET_CONTINUE;
}

}
