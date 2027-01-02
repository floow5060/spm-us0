// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/wa1_pose.h>
#include <spm/system.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/extdrv.h>
#include <msl/string.h>

extern "C" {

void extLoadRenderMode();
void extLoadVertex();
void extLoadTexture();
void extLoadTev();
void extDraw();
void fn_80065A48();

enum
{
    ZERO = 0, SCALE = 1, ONE = 24,
    QUARTER_TURN, THREE_QUARTERS, NEG_ONE
};

s32 fn_1_246C0(EvtEntry * script, bool isFirstCall);
void fn_1_246FC(s32 cameraId, void * param);
void fn_1_248DC();

s32 fn_1_246C0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    Wa1Actor * actor = lbl_1_data_D00E8->entries;
    for (s32 i = 0; i < lbl_1_data_D00E8->count; i++, actor++)
        actor->position.y = actor->target.y;
    return EVT_RET_CONTINUE;
}

void fn_1_246FC(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    extLoadRenderMode();
    extLoadVertex();
    extLoadTexture();
    extLoadTev();
    extDraw();
    fn_80065A48();

    for (s32 i = 0; i < 6; i++)
    {
        if (i < 3)
            animPoseSetAnim(lbl_1_data_D00E8->poseIds[6 + i], lbl_1_rodata_2B34C + S_1, false);
        else
            animPoseSetAnim(lbl_1_data_D00E8->poseIds[6 + i], lbl_1_rodata_2B34C + R_1, false);
        animPoseMain(lbl_1_data_D00E8->poseIds[6 + i]);
    }

    s32 i;
    Wa1Actor * actor;
    ExtPose * pose = fn_80065724();
    actor = lbl_1_data_D00E8->entries;
    for (i = 0; i < lbl_1_data_D00E8->count; i++, pose++, actor++)
    {
        if (pose->flags & 1)
            continue;
        f32 angle = reviseAngle(pose->dispAngle);
        if (angle > lbl_1_rodata_2B428[QUARTER_TURN] && angle <= lbl_1_rodata_2B428[THREE_QUARTERS])
        {
            Mtx34 mirror;
            PSMTXScale(mirror, lbl_1_rodata_2B428[ONE], lbl_1_rodata_2B428[ONE], lbl_1_rodata_2B428[NEG_ONE]);
            PSMTXConcat(*pose->matrix, mirror, *pose->matrix);
        }
        Wa1PoseWork * work = lbl_1_data_D00E8;
        if (strcmp(work->groups[actor->groupIndex].animation, lbl_1_rodata_2B34C + S_1) == 0)
            animPoseDrawMtx(work->poseIds[6 + actor->variant], *pose->matrix, 2, lbl_1_rodata_2B428[ZERO], lbl_1_rodata_2B428[SCALE]);
        else
            animPoseDrawMtx(work->poseIds[9 + actor->variant], *pose->matrix, 2, lbl_1_rodata_2B428[ZERO], lbl_1_rodata_2B428[SCALE]);
    }
}

void fn_1_248DC()
{
    dispEntry(CAM_ID_9, 7, lbl_1_rodata_2B428[ZERO], fn_1_246FC, NULL);
}

}
