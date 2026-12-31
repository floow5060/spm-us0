#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <spm/spmario.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx.h>

extern "C" {

EffEntry * fn_800615C4();

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ s32 frame;
/* 0x08 */ Vec3 position;
/* 0x14 */ Vec3 scale;
/* 0x20 */ bool drawFaces;
/* 0x21 */ bool deleting; // fades out
/* 0x22 */ u8 padding_0x22[0x24 - 0x22];
/* 0x24 */ f32 alpha; // 0 to 1
} DmenBoxWork;
SIZE_ASSERT(DmenBoxWork, 0x28)

void fn_800C0E74(s32 cameraId, void * param);
void fn_800C1358(s32 cameraId, void * param);
EffEntry * fn_800C0C00(s32 type, f32 x, f32 y, f32 z, f32 x2, f32 y2, f32 z2);
void fn_800C0D50(EffEntry * entry, const Vec3 * scale);
void fn_800C0D70(EffEntry * entry, bool drawFaces);
void fn_800C0D7C(EffEntry * entry);

EffEntry * fn_800C0C00(s32 type, f32 x, f32 y, f32 z, f32 x2, f32 y2, f32 z2)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_box";
    DmenBoxWork * work = (DmenBoxWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenBoxWork));
    entry->userWork = work;
    entry->mainFunc = fn_800C0D7C;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->scale = (Vec3) {x2, y2, z2};
    work->frame = 0;
    work->drawFaces = true;
    work->deleting = false;
    work->alpha = 1.0f;
    return entry;
}

void fn_800C0D50(EffEntry * entry, const Vec3 * scale)
{
    DmenBoxWork * work = (DmenBoxWork *) entry->userWork;
    work->scale = *scale;
}

void fn_800C0D70(EffEntry * entry, bool drawFaces)
{
    ((DmenBoxWork *) entry->userWork)->drawFaces = drawFaces;
}

void fn_800C0D7C(EffEntry * entry)
{
    DmenBoxWork * work = (DmenBoxWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->deleting = true;
    }
    if (work->deleting)
    {
        work->alpha -= 1.0f / 60.0f;
        if (work->alpha <= 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    work->frame++;
    dispEntry(CAM_ID_3D, (s8) (work->alpha == 1.0f ? 4 : 10), dispCalcZ(&work->position), fn_800C0E74,
              entry);
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_800C1358, entry);
}

// The map name determines the outline color.
void fn_800C0E74(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DmenBoxWork * work = (DmenBoxWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    if ((strncmp(gp->mapName, "ls", 2) == 0 && strcmp(gp->mapName, "ls4_12") != 0) ||
        strcmp(gp->mapName, "sp4_17") == 0)
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, (u8) (255.0f * work->alpha)});
    else
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, (u8) (255.0f * work->alpha)});
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTexGens(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    Mtx34 model, scale;
    PSMTXTrans(model, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale.x, work->scale.y, work->scale.z);
    PSMTXConcat(model, scale, model);
    PSMTXConcat(cam->viewMtx, model, model);
    GXLoadPosMtxImm(model, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetLineWidth(16, 0);

    Vec3 min = {-0.5f, 0.0f, -0.5f};
    Vec3 max = {0.5f, 1.0f, 0.5f};

    // Faces perpendicular to the X axis.
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(min.x, min.y, min.z);
    GXPosition3f32(min.x, max.y, min.z);
    GXPosition3f32(min.x, max.y, max.z);
    GXPosition3f32(min.x, min.y, max.z);
    GXPosition3f32(min.x, min.y, min.z);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(max.x, min.y, min.z);
    GXPosition3f32(max.x, max.y, min.z);
    GXPosition3f32(max.x, max.y, max.z);
    GXPosition3f32(max.x, min.y, max.z);
    GXPosition3f32(max.x, min.y, min.z);
    GXEnd();

    // Faces perpendicular to the Y axis.
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(min.x, min.y, min.z);
    GXPosition3f32(max.x, min.y, min.z);
    GXPosition3f32(max.x, min.y, max.z);
    GXPosition3f32(min.x, min.y, max.z);
    GXPosition3f32(min.x, min.y, min.z);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(min.x, max.y, min.z);
    GXPosition3f32(max.x, max.y, min.z);
    GXPosition3f32(max.x, max.y, max.z);
    GXPosition3f32(min.x, max.y, max.z);
    GXPosition3f32(min.x, max.y, min.z);
    GXEnd();

    // Faces perpendicular to the Z axis.
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(min.x, min.y, min.z);
    GXPosition3f32(min.x, max.y, min.z);
    GXPosition3f32(max.x, max.y, min.z);
    GXPosition3f32(max.x, min.y, min.z);
    GXPosition3f32(min.x, min.y, min.z);
    GXEnd();

    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(min.x, min.y, max.z);
    GXPosition3f32(min.x, max.y, max.z);
    GXPosition3f32(max.x, max.y, max.z);
    GXPosition3f32(max.x, min.y, max.z);
    GXPosition3f32(min.x, min.y, max.z);
    GXEnd();
}
static inline s32 faceAlpha(u32 speed)
{
    return 100 + (s32) (100.0f * sinf(3.141592f * (gp->frameCounter * speed) / 180.0f));
}

// Draws the filled faces of the box. The corners pulse at three different speeds.
void fn_800C1358(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DmenBoxWork * work = (DmenBoxWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    if (!work->drawFaces)
        return;

    GXSetCullMode(GX_CULL_NONE);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTexGens(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);

    Mtx34 model, scale;
    PSMTXTrans(model, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale.x, work->scale.y, work->scale.z);
    PSMTXConcat(model, scale, model);
    PSMTXConcat(cam->viewMtx, model, model);
    GXLoadPosMtxImm(model, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    Vec3 min = {-0.5f, 0.0f, -0.5f};
    Vec3 max = {0.5f, 1.0f, 0.5f};
    s32 alpha1 = faceAlpha(4);
    s32 alpha2 = faceAlpha(5);
    s32 alpha3 = faceAlpha(6);
    if (work->alpha != 1.0f)
    {
        alpha1 = (u8) (alpha1 * work->alpha);
        alpha2 = (u8) (alpha2 * work->alpha);
        alpha3 = (u8) (alpha3 * work->alpha);
    }

    // Faces perpendicular to the X axis.
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(min.x, min.y, min.z);
    GXColor4u8(240, 240, 100, (u8) alpha1);
    GXPosition3f32(min.x, max.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXPosition3f32(min.x, max.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha3);
    GXPosition3f32(min.x, min.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXEnd();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(max.x, min.y, min.z);
    GXColor4u8(240, 240, 100, (u8) alpha1);
    GXPosition3f32(max.x, max.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXPosition3f32(max.x, max.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha3);
    GXPosition3f32(max.x, min.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXEnd();

    // Faces perpendicular to the Y axis.
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(min.x, min.y, min.z);
    GXColor4u8(240, 240, 100, (u8) alpha1);
    GXPosition3f32(max.x, min.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXPosition3f32(max.x, min.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha3);
    GXPosition3f32(min.x, min.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXEnd();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(min.x, max.y, min.z);
    GXColor4u8(240, 240, 100, (u8) alpha1);
    GXPosition3f32(max.x, max.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXPosition3f32(max.x, max.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha3);
    GXPosition3f32(min.x, max.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXEnd();

    // Faces perpendicular to the Z axis.
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(min.x, min.y, min.z);
    GXColor4u8(240, 240, 100, (u8) alpha1);
    GXPosition3f32(min.x, max.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXPosition3f32(max.x, max.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha3);
    GXPosition3f32(max.x, min.y, min.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXEnd();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(min.x, min.y, max.z);
    GXColor4u8(240, 240, 100, (u8) alpha1);
    GXPosition3f32(min.x, max.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXPosition3f32(max.x, max.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha3);
    GXPosition3f32(max.x, min.y, max.z);
    GXColor4u8(255, 255, 255, (u8) alpha2);
    GXEnd();
}

}
