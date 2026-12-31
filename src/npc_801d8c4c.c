/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/npc_zunbaba.h>
#include <spm/dispdrv.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {


extern ZunbabaWork * lbl_8056DA10;
DispEntry * fn_8005B40C();

s32 fn_801D8C4C(ZunbabaSegmentDef * segment, s32 grpIdx, Mtx34 mtx);
s32 fn_801D8E04(ZunbabaSegmentDef * segment, s32 grpIdx, Mtx34 mtx);

// Adjust the antenna color in modes 4 and 7 and stage 3 opacity in mode 10.
s32 fn_801D8C4C(ZunbabaSegmentDef * segment, s32 grpIdx, Mtx34 mtx)
{
    (void) segment;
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
            if (strcmp(group->name, "antena_naka") == 0)
            {
                pose->materialFlag |= 0x2000;
                pose->materialEvtColor.r = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT, 190.0f, 46.0f,
                                                              (s32) gp->frameCounter, 10);
                pose->materialEvtColor.g = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT, 255.0f, 61.0f,
                                                              (s32) gp->frameCounter, 10);
                pose->materialEvtColor.b = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, 5.0f,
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
            pose->materialEvtColor.a = (u8) intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, 255.0f,
                                                          (s32) gp->frameCounter, 60);
            break;
    }
    return 0;
}

// Also moves the NPC to the antenna when its light is drawn
s32 fn_801D8E04(ZunbabaSegmentDef * segment, s32 grpIdx, Mtx34 mtx)
{
    if (grpIdx == segment->antennaLightGroupIdx)
    {
        NPCEntry * npc = lbl_8056DA10->npcEntry;
        Mtx34 antenna;
        PSMTXTrans(antenna, -11.7f, 20.9f, 0.0f);
        PSMTXConcat(mtx, antenna, antenna);
        npc->position.x = antenna[0][3];
        npc->position.y = antenna[1][3];
        npc->position.z = antenna[2][3];
    }
    return fn_801D8C4C(segment, grpIdx, mtx);
}

// NOT_DECOMPILED fn_801D8EAC
// NOT_DECOMPILED fn_801D8FA8
// NOT_DECOMPILED fn_801D9194
// NOT_DECOMPILED fn_801D9540
// NOT_DECOMPILED fn_801DC434
// NOT_DECOMPILED fn_801DD8C8
// NOT_DECOMPILED fn_801DEE74
// NOT_DECOMPILED fn_801DFB58

}
