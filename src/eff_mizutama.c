/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <wii/gx.h>
#include <spm/system.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>

extern "C" {

void fn_8005FA68(u32 handle, GXTexMapID map);
void fn_80060BDC(GXColor * color1, GXColor * color2, f32 y);

// The first record holds the origin and texture for the remaining drops.
typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 speedX;
/* 0x14 */ f32 speedY;
/* 0x18 */ f32 scale;
/* 0x1C */ s32 unknown_0x1c;
/* 0x20 */ s32 unknown_0x20;
/* 0x24 */ s32 delay; // in frames
/* 0x28 */ f32 surfaceY;
/* 0x2C */ u32 handle; // returned by fn_80060298
} MizutamaWork;
SIZE_ASSERT(MizutamaWork, 0x30)

BOOL fn_800CA8E8(HitCheckQuery * query, HitObj * hit);
void fn_800CACE0(EffEntry * entry);
void fn_800CADFC(s32 cameraId, void * param);

BOOL fn_800CA8E8(HitCheckQuery * query, HitObj * hit)
{
    (void) query;
    return (hit->attr & 0x200) != 0;
}

// NOT_DECOMPILED fn_800CA8F4

void fn_800CACE0(EffEntry * entry)
{
    MizutamaWork * work = (MizutamaWork *) entry->userWork;
    Vec3 pos;
    pos = work->position;
    s32 doneCount = 0;
    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
        {
            work->delay--;
        }
        else
        {
            work->position.x += work->speedX;
            work->position.y += work->speedY;
            work->speedX *= 0.97f;
            work->speedY *= 0.97f;
            work->position.y += 0.3f;
            work->scale *= 0.99f;
            if (work->scale < 0.01f)
                doneCount++;
        }
    }
    if (doneCount >= entry->count - 1)
    {
        effDelete(entry);
        return;
    }
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800CADFC, entry);
}

void fn_800CADFC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MizutamaWork * work = (MizutamaWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    f32 surfaceY = work->surfaceY;
    GXColor color1, color2;
    fn_80060BDC(&color1, &color2, work->position.y);
    Mtx34 mtx, scale, rotation, base;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXConcat(mtx, scale, base);

    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    // The texture mixes the two colors
    GXSetTevColor(GX_TEVREG0, color1);
    GXSetTevColor(GX_TEVREG1, color2);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C1, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    fn_8005FA68(work->handle, GX_TEXMAP0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    f32 width = 8.0f;
    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
            continue;
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXScale(scale, work->scale, work->scale, work->scale);
        PSMTXConcat(mtx, scale, mtx);
        PSMTXConcat(base, mtx, mtx);
        // Drops above the surface aren't visible
        if (surfaceY < mtx[1][3])
            continue;
        PSMTXConcat(cam->viewMtx, mtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-width / 2.0f, width / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(width / 2.0f, width / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(width / 2.0f, -width / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-width / 2.0f, -width / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
    }
}

}