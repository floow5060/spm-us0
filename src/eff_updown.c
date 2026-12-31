/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

#include <wii/gx.h>
#include <spm/icondrv.h>

extern "C" {

#define UPDOWN_DURATION_OFF 1000 // the effect stays until the soft delete

extern u8 lbl_803CAF54[][2]; // scale along X and Y in percent for each frame

EffEntry * fn_800615C4();
extern u16 lbl_803CAF40[10]; // icon ids of the digits

void fn_800CDA10(s32 mode, u8 alpha, f32 x, f32 y, f32 width, f32 height, f32 u, f32 v);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ f32 angleZ;
/* 0x1C */ s32 value;
/* 0x20 */ s32 duration; // in frames
/* 0x24 */ s32 frame;
/* 0x28 */ u8 alpha;
/* 0x29 */ u8 unknown_0x29[3];
} UpdownWork;
SIZE_ASSERT(UpdownWork, 0x2c)

EffEntry * fn_800CD754(s32 type, f32 x, f32 y, f32 z, s32 value, s32 duration);
void fn_800CD85C(EffEntry * entry);
void fn_800CDC00(s32 cameraId, void * param);

EffEntry * fn_800CD754(s32 type, f32 x, f32 y, f32 z, s32 value, s32 duration)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "Updown";
    entry->count = 1;
    UpdownWork * work =
        (UpdownWork *) __memAlloc(HEAP_EFFECT, sizeof(UpdownWork));
    entry->userWork = work;
    entry->mainFunc = fn_800CD85C;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleZ = 0.0f;
    work->scaleX = work->scaleY = 1.0f;
    work->value = value;
    work->duration = duration;
    work->frame = 0;
    work->alpha = 255;
    return entry;
}

void fn_800CD85C(EffEntry * entry)
{
    UpdownWork * work = (UpdownWork *) entry->userWork;
    s32 type = work->type;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->duration = 16;
    }
    if (work->duration < UPDOWN_DURATION_OFF)
        work->duration--;
    if (work->duration < 0)
    {
        effDelete(entry);
        return;
    }
    if (work->duration < 16)
        work->alpha = (u8) (work->duration * 16);

    if ((u32) type <= 1)
    {
        if ((u32) work->frame < 15)
        {
            work->scaleX = lbl_803CAF54[work->frame][0] / 100.0f;
            work->scaleY = lbl_803CAF54[work->frame][1] / 100.0f;
        }
        else
        {
            f32 time = (f32) (work->frame - 15);
            work->scaleX = 1.0f;
            work->scaleY = 1.0f - 0.1f * sinf(time / 4.0f);
        }
    }
    work->frame++;

    Vec3 pos = {work->position.x, work->position.y, work->position.z};
    s32 layer = 7;
    if (work->alpha != 255)
        layer = 10;
    dispEntry(CAM_ID_3D, layer, dispCalcZ(&pos), fn_800CDC00, entry);
}

// Draws a picture with a vertical color gradient. x and y are the upper left corner.
void fn_800CDA10(s32 mode, u8 alpha, f32 x, f32 y, f32 width, f32 height, f32 u, f32 v)
{
    GXColor top, bottom;
    switch (mode)
    {
        case 0:
            top = (GXColor) {255, 255, 255, alpha};
            bottom = (GXColor) {255, 255, 255, alpha};
            break;
        case 1:
            top = (GXColor) {233, 74, 63, alpha};
            bottom = (GXColor) {254, 230, 62, alpha};
            break;
        case 2:
            top = (GXColor) {63, 63, 233, alpha};
            bottom = (GXColor) {116, 201, 255, alpha};
            break;
        default:
            // All four US0 call sites use modes 0 through 2.
            return;
    }

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXColor4u8(top.r, top.g, top.b, top.a);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x + width, y, 0.0f);
    GXColor4u8(top.r, top.g, top.b, top.a);
    GXTexCoord2f32(u, 0.0f);
    GXPosition3f32(x + width, y - height, 0.0f);
    GXColor4u8(bottom.r, bottom.g, bottom.b, bottom.a);
    GXTexCoord2f32(u, v);
    GXPosition3f32(x, y - height, 0.0f);
    GXColor4u8(bottom.r, bottom.g, bottom.b, bottom.a);
    GXTexCoord2f32(0.0f, v);
    GXEnd();
}

void fn_800CDC00(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    UpdownWork * work = (UpdownWork *) entry->userWork;
    CamEntry * camera = camGetPtr(cameraId);
    s32 value = work->value;
    s32 type = work->type;
    u8 alpha = work->alpha;
    Mtx34 mtx, rot, scale, view, base, scaled;
    GXTexObj texture;

    // Background picture, upside down for a negative value
    effGetTexObj(14, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    if (value < 0)
        PSMTXRotRad(PI, rot, 'z');
    else
        PSMTXIdentity(rot);
    GXLoadTexMtxImm(rot, GX_TEXMTX0, GX_MTX_2x4);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rot, 'y');
    PSMTXConcat(mtx, rot, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), rot, 'z');
    PSMTXConcat(mtx, rot, base);
    PSMTXScale(scale, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(base, scale, scaled);
    PSMTXConcat(camera->viewMtx, base, view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    if (type == 0 || type == 2)
        fn_800CDA10(1, alpha, -12.0f, 24.0f, 24.0f, 24.0f, 1.0f, 1.0f);
    else
        fn_800CDA10(2, alpha, -12.0f, 24.0f, 24.0f, 24.0f, 1.0f, 1.0f);

    // Last digit of the value
    iconGetTexObj(&texture, lbl_803CAF40[abs(value) % 10]);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    if (value >= 0)
        PSMTXTrans(mtx, 5.0f, 0.0f, 1.0f);
    else
        PSMTXTrans(mtx, 5.0f, 7.0f, 1.0f);
    if ((u32) work->frame < 15)
        PSMTXConcat(base, mtx, view);
    else
        PSMTXConcat(scaled, mtx, view);
    PSMTXConcat(camera->viewMtx, view, view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    fn_800CDA10(0, alpha, -8.0f, 16.0f, 16.0f, 16.0f, 1.0f, 1.0f);

    // Sign
    if (value >= 0)
    {
        iconGetTexObj(&texture, ICON_PLUS);
        GXLoadTexObj(&texture, GX_TEXMAP0);
        PSMTXTrans(mtx, -5.0f, 0.0f, 1.0f);
    }
    else
    {
        iconGetTexObj(&texture, ICON_MINUS);
        GXLoadTexObj(&texture, GX_TEXMAP0);
        PSMTXTrans(mtx, -5.0f, 7.0f, 1.0f);
    }
    if ((u32) work->frame < 15)
        PSMTXConcat(base, mtx, view);
    else
        PSMTXConcat(scaled, mtx, view);
    PSMTXConcat(camera->viewMtx, view, view);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    fn_800CDA10(0, alpha, -8.0f, 16.0f, 16.0f, 16.0f, 1.0f, 1.0f);
}

}
