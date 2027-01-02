// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {

extern const char lbl_1_rodata_27964[];
extern const f32 lbl_1_rodata_27970[];

enum { ZERO, ONE, RED_1, RED_2, GREEN_1, GREEN_2, BLUE_1, BLUE_2 };

s32 fn_1_20EE0(EvtEntry * script, bool isFirstCall);

s32 fn_1_20EE0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    f32 t = intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_27970[ZERO], lbl_1_rodata_27970[ONE],
                          (s32) (gp->frameCounter % 180), 90);
    f32 weight = lbl_1_rodata_27970[ONE] - t;
    GXColor colour;
    colour.r = (u8) (lbl_1_rodata_27970[RED_1] * t + lbl_1_rodata_27970[RED_2] * weight);
    colour.g = (u8) (lbl_1_rodata_27970[GREEN_1] * t + lbl_1_rodata_27970[GREEN_2] * weight);
    colour.b = (u8) (lbl_1_rodata_27970[BLUE_1] * t + lbl_1_rodata_27970[BLUE_2] * weight);
    colour.a = 255;
    mapGrpSetColor(lbl_1_rodata_27964, colour);
    return EVT_RET_BLOCK_WEAK;
}

}
