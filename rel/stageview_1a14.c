// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/math.h>

extern "C" {

extern const f32 lbl_1_rodata_3478[];

enum { RADIANS = 15, HALF_TURN, HEIGHT };

s32 fn_1_1A14(EvtEntry * script, bool isFirstCall);

s32 fn_1_1A14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 t = evtGetFloat(script, args[3]);
    x *= t;
    y *= t;
    z *= t;
    y += lbl_1_rodata_3478[HEIGHT] * sinf(lbl_1_rodata_3478[RADIANS] * (lbl_1_rodata_3478[HALF_TURN] * t));
    evtSetFloat(script, args[4], x);
    evtSetFloat(script, args[5], y);
    evtSetFloat(script, args[6], z);
    return EVT_RET_CONTINUE;
}

}
