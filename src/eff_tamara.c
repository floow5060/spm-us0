/*
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <wii/gx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();

// The first record contains the values of the whole effect.
typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position; // of a part: relative to the effect
/* 0x10 */ f32 angleZ; // in degrees
/* 0x14 */ f32 scaleX;
/* 0x18 */ f32 scaleY;
/* 0x1C */ s32 alpha;
/* 0x20 */ s32 timer;
/* 0x24 */ s32 delay; // in frames
} TamaraWork;
SIZE_ASSERT(TamaraWork, 0x28)

EffEntry * fn_800D0680(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800D0824(EffEntry * entry);
void fn_800D0CB8(s32 cameraId, void * param);

EffEntry * fn_800D0680(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "Tamara";
    entry->count = 7;
    TamaraWork * work =
        (TamaraWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(TamaraWork));
    entry->userWork = work;
    entry->mainFunc = fn_800D0824;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scaleX = work->scaleY = scale;
    work->timer = 0;

    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        work->position.x = 0.0f;
        work->position.y = 0.0f;
        work->position.z = 0.0f;
        work->alpha = 255;
        work->timer = 0;
        work->scaleX = work->scaleY = 0.0f;
        if (i == 1)
        {
            work->type = 2;
            work->delay = 5;
            work->angleZ = frand(360.0f);
        }
        else if (i < entry->count - 1)
        {
            work->type = 1;
            work->delay = irand(4);
            work->angleZ = frand(360.0f);
        }
        else
        {
            work->type = 0;
            work->delay = 0;
            work->angleZ = 0.0f;
        }
    }
    return entry;
}

static inline void updateParts(EffEntry * entry)
{
    s32 i;
    TamaraWork * work = (TamaraWork *) entry->userWork;
    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        switch (work->type)
        {
            case 0:
                work->scaleX = work->scaleY = 0.8f - 0.4f * work->timer / 9.0f;
                work->angleZ += 15.0f;
                if (++work->timer > 9)
                    work->timer = 0;
                break;
            case 1:
                if (work->delay != 0)
                {
                    work->delay--;
                    break;
                }
                work->scaleX = work->scaleY = 0.8f - 0.4f * work->timer / 9.0f;
                if (++work->timer > 9)
                {
                    work->timer = 0;
                    work->delay = irand(4);
                    work->angleZ = frand(360.0f);
                }
                break;
            case 2:
                if (work->delay != 0)
                {
                    work->delay--;
                    break;
                }
                work->scaleX = work->scaleY = 1.0f - 0.5f * work->timer / 9.0f;
                if (++work->timer > 9)
                {
                    work->timer = 0;
                    work->angleZ = frand(360.0f);
                }
                break;
            case 10:
                work->scaleX = work->scaleY = 1.5f - 1.5f * work->timer / 7.0f;
                work->angleZ += 15.0f;
                if (++work->timer > 7)
                    work->delay = 1000;
                break;
            case 11:
                work->scaleX = 1.0f - work->timer / 8.0f;
                work->scaleY = 0.5f + 1.5f * work->timer / 8.0f;
                work->scaleX *= 1.8f;
                work->scaleY *= 1.8f;
                if (++work->timer > 8)
                    work->delay = 1000;
                break;
            case 12:
                work->scaleX = work->scaleY = 1.0f + 2.0f * work->timer / 5.0f;
                work->alpha = 255 - work->timer * 50;
                if (++work->timer > 5)
                    work->delay = 1000;
                break;
        }
    }
}

// After a soft delete, every part changes to its end animation (type 10 to 12) for 10 frames.
void fn_800D0824(EffEntry * entry)
{
    TamaraWork * work = (TamaraWork *) entry->userWork;
    Vec3 pos = {work->position.x, work->position.y, work->position.z};
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work = (TamaraWork *) entry->userWork;
        work->timer = 10;
        work++;
        for (s32 i = 1; i < entry->count; i++, work++)
        {
            work->type += 10;
            work->timer = 0;
            if (work->type == 11)
                work->angleZ = frand(360.0f);
        }
    }
    work = (TamaraWork *) entry->userWork;
    if (work->timer != 0 && --work->timer == 0)
    {
        effDelete(entry);
        return;
    }

    updateParts(entry);
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800D0CB8, entry);
}

void fn_800D0CB8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    TamaraWork * work = (TamaraWork *) entry->userWork;
    CamEntry * camera = camGetPtr(cameraId);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);

    Mtx34 base, mtx, scale, rotation;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(scale, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    PSMTXConcat(camera->viewMtx, mtx, base);

    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
            continue;
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, (u8) work->alpha});
        GXTexObj tex;
        effGetTexObj(work->type % 10 + 35, &tex);
        GXLoadTexObj(&tex, GX_TEXMAP0);
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXRotRad(DEG_TO_RAD(work->angleZ), rotation, 'z');
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXScale(scale, work->scaleX, work->scaleY, 1.0f);
        PSMTXConcat(mtx, scale, mtx);
        PSMTXConcat(base, mtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        f32 width = GXGetTexObjWidth(&tex);
        f32 height = GXGetTexObjHeight(&tex);
        if (work->type != 1)
        {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXEnd();
        }
        else
        {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-width / 2.0f, height, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(width / 2.0f, height, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(width / 2.0f, 0.0f, 0.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(-width / 2.0f, 0.0f, 0.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXEnd();
        }
    }
}

}
