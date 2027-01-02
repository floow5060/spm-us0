// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_800B6A60(f32 scale, f32 dx, f32 dy, f32 dz);

s32 fn_1_162C(EvtEntry * script, bool isFirstCall);

s32 fn_1_162C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 scale = evtGetFloat(script, args[0]);
    f32 dx = evtGetFloat(script, args[1]);
    f32 dy = evtGetFloat(script, args[2]);
    f32 dz = evtGetFloat(script, args[3]);
    fn_800B6A60(scale, dx, dy, dz);
    return EVT_RET_CONTINUE;
}

}
