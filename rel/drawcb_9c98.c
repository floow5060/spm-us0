// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/npcdrv.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {

DispEntry * fn_8005B40C();
extern const char lbl_1_rodata_E9A8[];
extern const f32 lbl_1_rodata_E9B8[];

s32 fn_1_9C98(void * param, s32 grpIdx, Mtx34 mtx);

s32 fn_1_9C98(void * param, s32 grpIdx, Mtx34 mtx)
{
    NPCEntry * npc = (NPCEntry *) param;
    (void) mtx;
    AnimWork * work = animGetPtr();
    AnimPose * pose = work->currentPose;
    AnimPoseData * data = work->currentData;
    AnimPoseGroup * group = &data->groups[grpIdx];
    AnimPoseShape * shape = &data->shapes[group->shapeIndex];
    pose->materialFlag &= ~0x2000;
    pose->materialEvtColor.a = 255;
    switch ((u8) fn_8005B40C()->renderMode)
    {
        case 4:
        case 7:
            if (grpIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_1_rodata_E9A8 + 4))
            {
                pose->materialFlag |= 0x2000;
                pose->materialEvtColor.r = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT,
                    lbl_1_rodata_E9B8[2], lbl_1_rodata_E9B8[3],
                    (s32) gp->frameCounter, 10);
                pose->materialEvtColor.g = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT,
                    lbl_1_rodata_E9B8[4], lbl_1_rodata_E9B8[5],
                    (s32) gp->frameCounter, 10);
                pose->materialEvtColor.b = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT,
                    lbl_1_rodata_E9B8[0], lbl_1_rodata_E9B8[6],
                    (s32) gp->frameCounter, 10);
                pose->materialEvtColor.a = 255;
            }
            break;
        case 10:
            if (shape->stage != 3)
                return 1;
            pose->materialFlag |= 0x2000;
            pose->materialEvtColor.r = 255;
            pose->materialEvtColor.g = 255;
            pose->materialEvtColor.b = 255;
            pose->materialEvtColor.a = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT,
                    lbl_1_rodata_E9B8[0], lbl_1_rodata_E9B8[4],
                    (s32) gp->frameCounter, 60);
            break;
    }
    return 0;
}

}
