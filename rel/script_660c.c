// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/camdrv.h>

extern "C" {

s32 fn_1_660C(EvtEntry * script, bool isFirstCall);

s32 fn_1_660C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    Vec3 point = {x, y, z};
    getScreenPoint(&point, &point);
    evtSetFloat(script, args[3], point.x);
    evtSetFloat(script, args[4], point.y);
    return EVT_RET_CONTINUE;
}

}
