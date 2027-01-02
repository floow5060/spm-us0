/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 unknown_0x14;
/* 0x18 */ f32 rotation;
/* 0x1C */ f32 direction;
/* 0x20 */ f32 speed;
/* 0x24 */ f32 velocityY;
/* 0x28 */ f32 gravity;
/* 0x2C */ s32 poseId;
} MObjBrokenWork;
SIZE_ASSERT(MObjBrokenWork, 0x30)

void fn_800CB6A4(EffEntry * entry);
void fn_800CB8D4(s32 cameraId, void * param);
void fn_800CBD5C(s32 stage);
void fn_800CBDD0(s32 cameraId, void * param);

// NOT_DECOMPILED fn_800CB170

static inline void deleteFragments(EffEntry * entry)
{
    MObjBrokenWork * work = (MObjBrokenWork *) entry->userWork;
    if (work->poseId != -1)
        animPoseRelease(work->poseId);
    effDelete(entry);
}

void fn_800CB6A4(EffEntry * entry)
{
    MObjBrokenWork * work = (MObjBrokenWork *) entry->userWork;
    s32 type, i, fallen;
    fallen = 0;
    Vec3 pos;
    pos.x = work->position.x;
    pos.y = work->position.y;
    pos.z = work->position.z;
    type = work->type;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        deleteFragments(entry);
        return;
    }
    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        work->position.x += work->speed * sinf(DEG_TO_RAD(work->direction));
        work->position.z += work->speed * -cosf(DEG_TO_RAD(work->direction));
        work->position.y += work->velocityY;
        work->velocityY -= work->gravity;
        if (type < 6)
            work->rotation += (20.0f - work->rotation) / 8.0f;
        else
            work->rotation += (720.0f - work->rotation) / 32.0f;
        if (work->position.y < -100.0f)
            fallen++;
    }
    if (fallen >= entry->count - 1)
    {
        deleteFragments(entry);
        return;
    }

    if (type < 7)
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800CB8D4, entry);
    else
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800CBDD0, entry);
}

static inline void setFragmentBlend()
{
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_LEQUAL, false);
}

static inline void drawFragment(MObjBrokenWork * work, Mtx34 base, Mtx34 trans, Mtx34 rotation,
                                Mtx34 scale, const Vec3 * axis)
{
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(trans, scale, trans);
    PSMTXRotAxisRad(rotation, axis, DEG_TO_RAD(-work->rotation));
    PSMTXConcat(trans, rotation, trans);
    PSMTXConcat(base, trans, trans);
    GXLoadPosMtxImm(trans, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXDrawCube();
}

void fn_800CB8D4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MObjBrokenWork * work = (MObjBrokenWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    s32 type = work->type;
    s32 i;
    Mtx34 trans, rotation, scale, base;
    GXTexObj texture;

    setFragmentBlend();
    PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(cam->viewMtx, trans, base);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    if (type < 6)
    {
        effGetTexObj(18 + type % 3, &texture);
        GXLoadTexObj(&texture, GX_TEXMAP0);
    }
    else
    {
        effGetTexObj(21, &texture);
        GXLoadTexObj(&texture, GX_TEXMAP0);
    }
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 128});
    work = (MObjBrokenWork *) entry->userWork;
    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        Vec3 axis = {0};
        axis.x = cosf(DEG_TO_RAD(work->direction));
        axis.z = sinf(DEG_TO_RAD(work->direction));
        PSMTXTrans(trans, work->position.x + 5.0f, work->position.y - 5.0f, work->position.z);
        drawFragment(work, base, trans, rotation, scale, &axis);
    }
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
    work = (MObjBrokenWork *) entry->userWork;
    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        Vec3 axis = {0};
        axis.x = cosf(DEG_TO_RAD(work->direction));
        axis.z = sinf(DEG_TO_RAD(work->direction));
        PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
        drawFragment(work, base, trans, rotation, scale, &axis);
    }
}

void fn_800CBD5C(s32 stage)
{
    animGetPtr()->unknown_0xe0 = stage;
    setFragmentBlend();
}

void fn_800CBDD0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MObjBrokenWork * work = (MObjBrokenWork *) entry->userWork;
    s32 i, pass;
    // US0 queries the camera again when computing the rotation.
    camGetPtr(cameraId);
    s32 type = work->type;
    s32 poseId = work->poseId;
    Mtx34 trans, scale, rotation, base;

    PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(trans, rotation, trans);
    PSMTXConcat(trans, scale, base);

    // Draw the shadow first, then the model.
    for (pass = 0; pass < 2; pass++)
    {
        work = (MObjBrokenWork *) entry->userWork;
        work++;
        for (i = 1; i < entry->count; i++, work++)
        {
            if (pass == 0)
            {
                animPoseSetMaterialFlagOn(poseId, 0x2000);
                animPoseSetMaterialEvtColor(poseId, (GXColor) {0, 0, 0, 96});
            }
            else
            {
                animPoseSetMaterialFlagOn(poseId, 0x2000);
                animPoseSetMaterialEvtColor(poseId, (GXColor) {255, 255, 255, 254});
            }
            if (type == 7)
            {
                s32 offset = 4 * (1 - pass);
                PSMTXTrans(trans, work->position.x + offset, work->position.y - offset,
                           work->position.z);
                PSMTXScale(scale, work->scale, work->scale, work->scale);
                PSMTXConcat(base, trans, trans);
                PSMTXConcat(trans, scale, trans);
            }
            else
            {
                s32 offset = 5 * (1 - pass);
                Vec3 axis = {0};
                axis.x = cosf(DEG_TO_RAD(work->direction));
                axis.z = sinf(DEG_TO_RAD(work->direction));
                PSMTXTrans(trans, work->position.x + offset, work->position.y - offset,
                           work->position.z);
                PSMTXScale(scale, work->scale, work->scale, work->scale);
                PSMTXConcat(trans, scale, trans);
                PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(-work->rotation));
                PSMTXConcat(trans, rotation, trans);
                PSMTXConcat(base, trans, trans);
            }
            animPoseSetGXFunc(poseId, fn_800CBD5C, NULL);
            animPoseDrawMtx(poseId, trans, 1, 0.0f, 0.8f);
            animPoseDrawMtx(poseId, trans, 2, 0.0f, 0.8f);
            animPoseDrawMtx(poseId, trans, 3, 0.0f, 0.8f);
        }
    }
}

}
