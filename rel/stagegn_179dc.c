// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

EffEntry * fn_800A97F8(s32 type, f32 x, f32 y, f32 z, f32 scale);

s32 fn_1_179DC(EvtEntry * script, bool isFirstCall);

s32 fn_1_179DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    fn_800A97F8(0, x, y, z, 1.0f);
    return EVT_RET_CONTINUE;
}

}
