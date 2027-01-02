// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/animdrv.h>
#include <rel/adventure.h>

extern "C" {

extern const f32 lbl_1_rodata_1C958[];

void fn_1_11C18(s32 cameraId, void * param);

void fn_1_11C18(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_1_bss_218->poseId != -1)
    {
        Mtx34 mtx;
        PSMTXTrans(mtx, lbl_1_rodata_1C958[0], lbl_1_rodata_1C958[4], lbl_1_rodata_1C958[5]);
        animPoseMain(lbl_1_bss_218->poseId);
        animPoseDrawMtx(lbl_1_bss_218->poseId, mtx, 1,
                        lbl_1_rodata_1C958[0], lbl_1_rodata_1C958[6]);
        animPoseDrawMtx(lbl_1_bss_218->poseId, mtx, 2,
                        lbl_1_rodata_1C958[0], lbl_1_rodata_1C958[6]);
        animPoseDrawMtx(lbl_1_bss_218->poseId, mtx, 3,
                        lbl_1_rodata_1C958[0], lbl_1_rodata_1C958[6]);
    }
}

}
