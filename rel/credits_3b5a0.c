// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/credits.h>
#include <spm/spmario.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_45800[];
void fn_1_3B32C(s32 cameraId, void * param);

s32 fn_1_3B5A0(EvtEntry * script, bool isFirstCall);

s32 fn_1_3B5A0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_45800[2], fn_1_3B32C, NULL);
    return EVT_RET_BLOCK_WEAK;
}

}
