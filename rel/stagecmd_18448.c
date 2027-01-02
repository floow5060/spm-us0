// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>

extern "C" {

// Entry 7 supplies the effect scale (1.5).
extern const f32 lbl_1_rodata_244C0[8];
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800C9978(EffEntry * entry, s32 cameraId);

s32 fn_1_18448(EvtEntry * script, bool isFirstCall);

s32 fn_1_18448(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    EffEntry * effect = fn_800C7B40(14, x, y, z, lbl_1_rodata_244C0[7]);
    fn_800C9978(effect, CAM_ID_9);
    return EVT_RET_CONTINUE;
}

}
