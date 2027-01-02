// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/stdio.h>
#include <spm/system.h>

extern "C" {

extern const char lbl_1_rodata_3EB8[];
extern const f32 lbl_1_rodata_3F30[];
extern char lbl_1_bss_8[32];

enum { NAME_FORMAT = 59 }; // kokingyo%d
enum { DEPTH = 2, SIZE = 8, SURFACE_Y = 12, BASE_X = 24, OFFSET_X, RANGE_X, SPACING };

s32 fn_1_3564(EvtEntry * script, bool isFirstCall);

s32 fn_1_3564(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    sprintf(lbl_1_bss_8, lbl_1_rodata_3EB8 + NAME_FORMAT, index);

    f32 size = lbl_1_rodata_3F30[SIZE];
    f32 x = lbl_1_rodata_3F30[BASE_X] + (lbl_1_rodata_3F30[OFFSET_X] + frand(lbl_1_rodata_3F30[RANGE_X]));
    f32 y = lbl_1_rodata_3F30[SURFACE_Y] - lbl_1_rodata_3F30[SPACING] * (index + 1);
    f32 z = lbl_1_rodata_3F30[DEPTH];
    evtSetValue(script, args[1], (s32) lbl_1_bss_8);
    evtSetFloat(script, args[2], size);
    evtSetFloat(script, args[3], size);
    evtSetFloat(script, args[4], x);
    evtSetFloat(script, args[5], y);
    evtSetFloat(script, args[6], z);
    return EVT_RET_CONTINUE;
}

}
