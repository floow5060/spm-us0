// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/wa1_pose.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <spm/animdrv.h>
#include <msl/string.h>

extern "C" {

s32 fn_1_225B8(EvtEntry * script, bool isFirstCall);
s32 fn_1_23DC8(EvtEntry * script, bool isFirstCall);

s32 fn_1_225B8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    enum { max = 192 };
    s32 num = 0;
    if (isFirstCall)
    {
        lbl_1_data_D00E8 = (Wa1PoseWork *) __memAlloc(HEAP_MAP, sizeof(Wa1PoseWork));
        memset(lbl_1_data_D00E8, 0, sizeof(Wa1PoseWork));
        script->tempU[0] = 0;
    }

    if (!animGroupBaseAsync(lbl_1_data_D00F0[script->tempU[0]], 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    lbl_1_data_D00E8->poseIds[script->tempU[0]] = animPoseEntry(lbl_1_data_D00F0[script->tempU[0]], 0);
    script->tempU[0]++;
    if (script->tempU[0] < MODEL_COUNT)
        return EVT_RET_BLOCK_WEAK;

    lbl_1_data_D00E8->count = 100;
    lbl_1_data_D00E8->entries = (Wa1Actor *) __memAlloc(HEAP_MAP, lbl_1_data_D00E8->count * sizeof(Wa1Actor));
    memset(lbl_1_data_D00E8->entries, 0, lbl_1_data_D00E8->count * sizeof(Wa1Actor));
    lbl_1_data_D00E8->poses = (StagePose *) __memAlloc(HEAP_MAP, max * sizeof(StagePose));
    memset(lbl_1_data_D00E8->poses, 0, max * sizeof(StagePose));

    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRA1;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + R_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[R_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRA2;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + R_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[R_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRA3;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + R_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[R_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 12; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRA1;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + S_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[S_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 12; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRA2;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + S_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[S_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 12; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRA3;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + S_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[S_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRC1;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + R_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[R_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRC2;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + R_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[R_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRC3;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + R_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[R_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 12; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRC1;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + S_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[S_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 12; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRC2;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + S_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[S_FRAME_STEP] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 12; i++)
    {
        lbl_1_data_D00E8->poses[num].model = lbl_1_rodata_2B34C + SMRC3;
        lbl_1_data_D00E8->poses[num].animation = lbl_1_rodata_2B34C + S_1;
        lbl_1_data_D00E8->poses[num].frame = lbl_1_rodata_2B428[S_FRAME_STEP] * (f32) i;
        num++;
    }
    lbl_1_data_D00E8->poses[num].model = NULL;
    if (num >= max)
        __assert2(lbl_1_rodata_2B34C + FILE_NAME, 643, lbl_1_rodata_2B34C + COUNT_CHECK, lbl_1_rodata_2B34C + COUNT_MESSAGE);
    evtSetValue(script, args[0], (s32) lbl_1_data_D00E8->poses);
    return EVT_RET_CONTINUE;
}

s32 fn_1_23DC8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (u32 i = 0; i < MODEL_COUNT; i++)
        animPoseRelease(lbl_1_data_D00E8->poseIds[i]);
    __memFree(HEAP_MAP, lbl_1_data_D00E8);
    return EVT_RET_CONTINUE;
}

}
