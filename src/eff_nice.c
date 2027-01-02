/* This file is not linked into the final DOL. */

#include <common.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff/eff_nice.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

EffEntry * fn_800615C4();

extern const char * const * const lbl_803CAF20[8]; // model names, index language and type

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 unknown_0x10;
/* 0x14 */ f32 unknown_0x14;
/* 0x18 */ f32 unknown_0x18;
/* 0x1C */ f32 scale;
/* 0x20 */ u8 unknown_0x20[0x10];
/* 0x30 */ s32 animPoseId;
/* 0x34 */ u8 unknown_0x34[0x30];
} NiceWork;
SIZE_ASSERT(NiceWork, 0x64)

s32 fn_800CC114(s32 param);
void fn_800CC198(s32 stage);
void fn_800CC39C(EffEntry * entry);
void fn_800CC570(s32 cameraId, void * param);

s32 fn_800CC114(s32 param)
{
    s32 i;
    s32 ready = 1;
    for (i = 0; i < 7; i++)
    {
        const char * name = lbl_803CAF20[gp->language][i];
        if (name != NULL && !animGroupBaseAsync(name, param, NULL))
            ready = 0;
    }
    return ready;
}

void fn_800CC198(s32 stage)
{
    AnimWork * anim = animGetPtr();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_LEQUAL, false);
    anim->unknown_0xe0 = stage;
}

// Feedback for stylish moves
EffEntry * effNiceEntry(f32 x, f32 y, f32 z, f32 scale, int type)
{
    EffEntry * entry = fn_800615C4();
    if (type >= 5)
        type = 0;
    entry->effName = "Nice";
    entry->count = 1;
    NiceWork * work = (NiceWork *) __memAlloc(HEAP_EFFECT, sizeof(NiceWork));
    entry->userWork = work;
    memset(work, 0, sizeof(NiceWork));
    entry->mainFunc = fn_800CC39C;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->unknown_0x10 = 1.0f;
    work->unknown_0x14 = 1.0f;
    work->unknown_0x18 = 1.0f;
    work->scale = scale;
    work->animPoseId = -1;
    work->animPoseId =
        animPoseEntry(lbl_803CAF20[gp->language][type], gp->unknown_0xc4 != 0);
    animPoseSetAnim(work->animPoseId, "A_1", true);
    animPoseSetMaterialFlagOn(work->animPoseId, 0x60000000);
    animPoseSetGXFunc(work->animPoseId, fn_800CC198, NULL);
    return entry;
}

void fn_800CC39C(EffEntry * entry)
{
    NiceWork * work = (NiceWork *) entry->userWork;
    Vec3 pos = {work->position.x, work->position.y, work->position.z};
    s32 type = work->type;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        if (work->animPoseId != -1)
            animPoseRelease(work->animPoseId);
        effDelete(entry);
        return;
    }

    if (work->animPoseId != -1)
    {
        AnimPose * pose = animPoseGetAnimPosePtr(work->animPoseId);
        AnimPoseData_AnimData * anim = animPoseGetAnimDataPtr(work->animPoseId);
        animPoseMain(work->animPoseId);
        f32 end = anim->loopData->unknown_0x8;
        // Animation time at which the fading starts, index type and language
        f32 fadeStarts[7][6] = {
            {32.0f, 34.0f, 34.0f, 34.0f, 34.0f, 36.0f},
            {32.0f, 34.0f, 39.0f, 34.0f, 34.0f, 41.0f},
            {35.0f, 37.0f, 39.0f, 35.0f, 35.0f, 39.0f},
            {45.0f, 40.0f, 42.0f, 46.0f, 39.0f, 40.0f},
            {48.0f, 40.0f, 80.0f, 40.0f, 58.0f, 58.0f},
            {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {1000.0f, 37.0f, 46.0f, 42.0f, 39.0f, 62.0f}
        };
        f32 start = fadeStarts[type][gp->language];
        if (pose->unknown_0x24 > start)
        {
            f32 ratio = 1.0f - (pose->unknown_0x24 - start) / (end - start);
            if (ratio < 0.0f)
                ratio = 0.0f;
            animPoseSetMaterialFlagOn(work->animPoseId, 0x2000);
            animPoseSetMaterialEvtColor(work->animPoseId,
                                        (GXColor) {255, 255, 255, (u8) (255.0f * ratio)});
        }
        if (animPoseGetLoopTimes(work->animPoseId) >= 1.0f)
        {
            animPoseRelease(work->animPoseId);
            effDelete(entry);
            return;
        }
    }
    dispEntry(CAM_ID_2D, 13, dispCalcZ(&pos), fn_800CC570, entry);
}

void fn_800CC570(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    NiceWork * work = (NiceWork *) entry->userWork;
    Mtx34 trans, rot, scale, mtx;
    PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rot, 'y');
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(trans, rot, mtx);
    PSMTXConcat(mtx, scale, mtx);
    PSMTXScale(scale, 8.0f, 8.0f, 8.0f);
    PSMTXConcat(mtx, scale, mtx);
    animPoseDrawMtx(work->animPoseId, mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(work->animPoseId, mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(work->animPoseId, mtx, 3, 0.0f, 1.0f);
}

}
