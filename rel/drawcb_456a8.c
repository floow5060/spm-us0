// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <spm/animdrv.h>
#include <spm/icondrv.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];

void fn_1_456A8(s32 cameraId, void * param);

void fn_1_456A8(s32 cameraId, void * param)
{
    (void) cameraId;
    EvtEntry * script = (EvtEntry *) param;
    Mtx34 model, scale;
    PSMTXTrans(model, (f32) script->tempS[4], (f32) script->tempS[5], (f32) script->tempS[6]);
    PSMTXScale(scale, lbl_1_rodata_47A38[9], lbl_1_rodata_47A38[9], lbl_1_rodata_47A38[12]);
    switch (script->tempS[7])
    {
        case 2:
            PSMTXConcat(model, scale, model);
            animPoseDrawMtx(lbl_1_bss_E6C->pose2, model, 1, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[31]);
            animPoseDrawMtx(lbl_1_bss_E6C->pose2, model, 2, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[31]);
            animPoseDrawMtx(lbl_1_bss_E6C->pose2, model, 3, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[31]);
            break;
        case 1:
            PSMTXConcat(model, scale, model);
            animPoseDrawMtx(lbl_1_bss_E6C->pose1, model, 1, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[31]);
            animPoseDrawMtx(lbl_1_bss_E6C->pose1, model, 2, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[31]);
            animPoseDrawMtx(lbl_1_bss_E6C->pose1, model, 3, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[31]);
            break;
        default:
            iconDispGxCol(model, 0, 100, (GXColor){255, 255, 255, 255});
            break;
    }
}

}
