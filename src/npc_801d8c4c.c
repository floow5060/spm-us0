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
#include <spm/mapdrv.h>
#include <spm/msgdrv.h>
#include <spm/windowdrv.h>
#include <msl/stdio.h>
#include <wii/gx.h>
#include <evt_cmd.h>

extern "C" {


extern ZunbabaWork * lbl_8056DA10;
DispEntry * fn_8005B40C();
void fn_801DC434(s32 cameraId, void * param);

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

// fn_801D9194 registers the segment, this bounds callback and the pose ID together.
typedef struct ZunbabaSearchRecord
{
/* 0x00 */ u16 flags;
/* 0x02 */ u8 unknown_0x02[2];
/* 0x04 */ const char * groupName;
/* 0x08 */ ZunbabaSegmentDef * segment;
/* 0x0C */ u8 unknown_0x0c[4];
/* 0x10 */ EvtScriptCode * script;
/* 0x14 */ void (*bounds)(struct ZunbabaSearchRecord * record, Vec3 * min, Vec3 * max);
/* 0x18 */ s32 poseId;
} ZunbabaSearchRecord;
SIZE_ASSERT(ZunbabaSearchRecord, 0x1c)

s32 fn_801D8EAC(EvtEntry * script, bool isFirstCall);
void fn_801D8FA8(ZunbabaSearchRecord * record, Vec3 * min, Vec3 * max);

s32 fn_801D8EAC(EvtEntry * script, bool isFirstCall)
{
    ZunbabaSearchRecord * record = (ZunbabaSearchRecord *) script->lw[1];
    const char * model = animPoseGetAnimBaseDataPtr(record->poseId)->modelName;
    if (isFirstCall)
    {
        script->tempS[0] = (s32) __memAlloc(HEAP_MAP, 2048);
        const char * message;
        if (strncmp(model, "e_zun", strlen("e_zun")) == 0)
            message = msgSearch("anna_ehelp_254");
        else
            message = msgSearch("anna_ehelp_255");
        sprintf((char *) script->tempS[0], "<gsearch>\n%s", message);
        script->tempS[1] = msgWindow_Entry((char *) script->tempS[0], NULL, 0);
    }
    if (windowCheckID(script->tempS[1]))
        return EVT_RET_BLOCK_WEAK;

    __memFree(HEAP_MAP, (void *) script->tempS[0]);
    return EVT_RET_CONTINUE;
}

static inline void projectCorner(CamEntry * cam, Vec3 * point)
{
    GXProject(point->x, point->y, point->z, cam->viewMtx, cam->projection, cam->viewport,
              &point->x, &point->y, &point->z);
    point->x -= 304.0f;
    point->y = 240.0f - point->y;
    point->x *= gp->framebufferHeight * cam->aspect / gp->framebufferWidth;
}

void fn_801D8FA8(ZunbabaSearchRecord * record, Vec3 * min, Vec3 * max)
{
    ZunbabaSegmentDef * segment = record->segment;
    AnimPoseData * data = animPoseGetAnimBaseDataPtr(segment->animPoseId);
    Mtx34 mtx, scale;
    PSMTXScale(scale, 10.0f, 10.0f, 10.0f);
    PSMTXConcat(segment->mtx, scale, mtx);
    PSMTXMultVec(mtx, (Vec3 *) data->bboxMin, min);
    PSMTXMultVec(mtx, (Vec3 *) data->bboxMax, max);
    if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
    {
        CamEntry * cam = camGetPtr(CAM_ID_10);
        projectCorner(cam, min);
        projectCorner(cam, max);
    }
    else
    {
        getScreenPoint(min, min);
        getScreenPoint(max, max);
    }
}

// NOT_DECOMPILED fn_801D9194
// NOT_DECOMPILED fn_801D9540
void fn_801DC434(s32 cameraId, void * param)
{
    ZunbabaSegmentDef * segment = (ZunbabaSegmentDef *) param;
    MapEntry * map = mapGetWork()->entries;
    s32 savedFlag = map->flags & 1;
    CamEntry saved;
    f32 projection[GX_PROJECTION_SZ];
    f32 viewport[GX_VIEWPORT_SZ];

    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    saved = *camGetCurPtr();
    if (camGetPtr((CameraId) cameraId)->projectionType == GX_ORTHOGRAPHIC &&
        lbl_8056DA10->unknown_0xc == 3)
    {
        CamEntry * cam = camGetPtr(CAM_ID_10);
        GXSetProjection(cam->projMtx, cam->projectionType);
        *camGetCurPtr() = *cam;
        map->flags &= ~1;
    }

    animPoseDrawMtx(segment->animPoseId, segment->mtx, 1, 0.0f, 10.0f);
    animPoseDrawMtx(segment->animPoseId, segment->mtx, 2, 0.0f, 10.0f);

    GXSetProjectionv(projection);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    *camGetCurPtr() = saved;
    map->flags |= savedFlag;
}
// NOT_DECOMPILED fn_801DD8C8
// NOT_DECOMPILED fn_801DEE74
// NOT_DECOMPILED fn_801DFB58

}
