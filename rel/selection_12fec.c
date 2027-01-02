// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/system.h>

extern "C" {

extern const f32 lbl_1_rodata_1C958[];
EffEntry * fn_80098A38(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80098E20(EffEntry * entry, s32 cameraId);

enum
{
    ZERO = 0, MIN_SCALE = 9, MIN_X = 19, WIDTH = 20, MIN_Y = 21, HEIGHT = 22, SCALE_RANGE = 23
};

s32 fn_1_12FEC(EvtEntry * script, bool isFirstCall);

s32 fn_1_12FEC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    f32 x = lbl_1_rodata_1C958[MIN_X] + frand(lbl_1_rodata_1C958[WIDTH]);
    f32 y = lbl_1_rodata_1C958[MIN_Y] + frand(lbl_1_rodata_1C958[HEIGHT]);
    f32 scale = lbl_1_rodata_1C958[MIN_SCALE] + frand(lbl_1_rodata_1C958[SCALE_RANGE]);
    EffEntry * effect = fn_80098A38(0, x, y, lbl_1_rodata_1C958[ZERO], scale);
    fn_80098E20(effect, CAM_ID_2D);
    return EVT_RET_CONTINUE;
}

}
