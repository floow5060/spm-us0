#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mapdrv)

USING(wii::mtx::Vec3)

typedef struct
{
    u8 r, g, b;
    u8 unknown_0x3;
    u8 lineWidth;
    u8 tevR, tevG, tevB;
    u8 unknown_0x8[4];
    f32 thresholds[5];
} MapBoundsStyle;
SIZE_ASSERT(MapBoundsStyle, 0x20)

extern MapBoundsStyle lbl_803C9AE0;

static inline void setBoundsMaterial(u8 alpha)
{
    GXColor colour = {lbl_803C9AE0.r, lbl_803C9AE0.g, lbl_803C9AE0.b, alpha};
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetLineWidth(lbl_803C9AE0.lineWidth, 0);
}

static inline void setBoundsVertices()
{
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
}

static inline void boundsVertex(const Vec3 * x, const Vec3 * y, const Vec3 * z)
{
    GXPosition3f32(x->x, y->y, z->z);
}

static inline void drawBounds(const Vec3 * min, const Vec3 * max)
{
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    boundsVertex(max, max, max);
    boundsVertex(min, max, max);
    boundsVertex(min, min, max);
    boundsVertex(max, min, max);
    boundsVertex(max, max, max);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    boundsVertex(max, max, min);
    boundsVertex(min, max, min);
    boundsVertex(min, min, min);
    boundsVertex(max, min, min);
    boundsVertex(max, max, min);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    boundsVertex(max, max, max);
    boundsVertex(max, max, min);
    boundsVertex(max, min, min);
    boundsVertex(max, min, max);
    boundsVertex(max, max, max);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    boundsVertex(min, max, max);
    boundsVertex(min, max, min);
    boundsVertex(min, min, min);
    boundsVertex(min, min, max);
    boundsVertex(min, max, max);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    boundsVertex(max, max, max);
    boundsVertex(max, max, min);
    boundsVertex(min, max, min);
    boundsVertex(min, max, max);
    boundsVertex(max, max, max);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    boundsVertex(max, min, max);
    boundsVertex(max, min, min);
    boundsVertex(min, min, min);
    boundsVertex(min, min, max);
    boundsVertex(max, min, max);
    GXEnd();
}

CPP_WRAPPER_END()
