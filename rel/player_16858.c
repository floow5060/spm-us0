// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

EffEntry * fn_800AFBD4(s32 type);
void fn_800AFCE8(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);

s32 fn_1_16858(EvtEntry * script, bool isFirstCall);

s32 fn_1_16858(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 dx = evtGetFloat(script, args[4]);
    f32 dy = evtGetFloat(script, args[5]);
    f32 dz = evtGetFloat(script, args[6]);
    fn_800AFCE8(fn_800AFBD4(type), x, y, z, dx, dy, dz);
    return EVT_RET_CONTINUE;
}

}
