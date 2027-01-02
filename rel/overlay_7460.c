// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
    s32 poseId;
    s32 state;
} ControllerPose;
SIZE_ASSERT(ControllerPose, 8)

extern ControllerPose * lbl_1_bss_180;
extern const f32 lbl_1_rodata_9DD8[];
extern const char lbl_1_rodata_9DC0[];
void fn_80040D9C(s32 id, Mtx34 mtx, GXColor colour);

enum
{
    POSE_OPEN = 12, POSE_LOOP = 16, POSE_CLOSE = 20
};

void fn_1_7460(s32 cameraId, void * param);
s32 fn_1_74EC(EvtEntry * script, bool isFirstCall);
s32 fn_1_772C(EvtEntry * script, bool isFirstCall);

void fn_1_7460(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_1_bss_180->poseId != -1)
    {
        Mtx34 mtx;
        PSMTXTrans(mtx, lbl_1_rodata_9DD8[0], lbl_1_rodata_9DD8[1], lbl_1_rodata_9DD8[0]);
        fn_80040D9C(lbl_1_bss_180->poseId, mtx, (GXColor) {255, 255, 255, 255});
    }
}

s32 fn_1_74EC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        lbl_1_bss_180 = (ControllerPose *) __memAlloc(HEAP_MAP, sizeof(ControllerPose));
        memset(lbl_1_bss_180, 0, sizeof(ControllerPose));
        lbl_1_bss_180->poseId = -1;
    }

    switch (lbl_1_bss_180->state)
    {
        case 0:
            if (animGroupBaseAsync(lbl_1_rodata_9DC0, 0, NULL))
            {
                lbl_1_bss_180->poseId = animPoseEntry(lbl_1_rodata_9DC0, 0);
                animPoseSetAnim(lbl_1_bss_180->poseId, lbl_1_rodata_9DC0 + POSE_OPEN, true);
                lbl_1_bss_180->state++;
            }
            break;
        case 1:
            if (animPoseGetLoopTimes(lbl_1_bss_180->poseId) < lbl_1_rodata_9DD8[2])
                break;
            animPoseSetAnim(lbl_1_bss_180->poseId, lbl_1_rodata_9DC0 + POSE_LOOP, true);
            lbl_1_bss_180->state++;
            break;
        case 2:
            if (animPoseGetLoopTimes(lbl_1_bss_180->poseId) < lbl_1_rodata_9DD8[2])
                break;
            animPoseSetAnim(lbl_1_bss_180->poseId, lbl_1_rodata_9DC0 + POSE_LOOP, true);
            break;
        case 3:
            if (animPoseGetLoopTimes(lbl_1_bss_180->poseId) < lbl_1_rodata_9DD8[2])
                break;
            animPoseSetAnim(lbl_1_bss_180->poseId, lbl_1_rodata_9DC0 + POSE_CLOSE, true);
            lbl_1_bss_180->state++;
            break;
        case 4:
            if (animPoseGetLoopTimes(lbl_1_bss_180->poseId) < lbl_1_rodata_9DD8[2])
                break;
            animPoseRelease(lbl_1_bss_180->poseId);
            __memFree(HEAP_MAP, lbl_1_bss_180);
            return EVT_RET_CONTINUE;
    }
    dispEntry(CAM_ID_0, 4, lbl_1_rodata_9DD8[0], fn_1_7460, NULL);
    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_9DD8[0], fn_1_7460, NULL);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_1_772C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    lbl_1_bss_180->state = 3;
    return EVT_RET_CONTINUE;
}

}
