/*
    This file is not linked into the final DOL.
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

extern const Vec3 lbl_803CAC78[15]; // directions, only the first 8 are used here
extern const Vec3 lbl_803CAD2C[15]; // x is a scale, only the first 8 are used here

EffEntry * fn_800615C4();

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 slowVelocity; // replaces velocity near the end
/* 0x18 */ Vec3 velocity;
/* 0x24 */ s32 timer; // of the movement
/* 0x28 */ s32 delay;
/* 0x2C */ f32 angleZ; // in degrees, like angleY
/* 0x30 */ f32 angleSpeed;
/* 0x34 */ f32 angleY;
/* 0x38 */ f32 scale;
/* 0x3C */ s32 endTimer; // starts after timer
/* 0x40 */ f32 unknown_0x40;
} SmallStarWork;
SIZE_ASSERT(SmallStarWork, 0x44)

EffEntry * fn_800CA15C(s32 count, f32 x, f32 y, f32 z, s32 delay, s32 start);
void fn_800CA414(EffEntry * entry);
void fn_800CA5C0(s32 cameraId, void * param);

// A count of 0 or less creates one smaller star. start selects the first direction, and a
// negative value mirrors all directions.
EffEntry * fn_800CA15C(s32 count, f32 x, f32 y, f32 z, s32 delay, s32 start)
{
    EffEntry * entry = fn_800615C4();
    f32 starScale = 0.8f;
    f32 speedScale = 1.0f;
    if (count <= 0)
    {
        starScale = 0.4f;
        count = 1;
        speedScale = 0.7f;
    }
    s32 sign = 1;
    if (start < 0)
    {
        start = -start;
        sign = -1;
    }
    while (start > 5)
        start -= 5;

    entry->effName = "SmallStar";
    entry->count = count;
    SmallStarWork * work =
        (SmallStarWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(SmallStarWork));
    entry->userWork = work;
    entry->mainFunc = fn_800CA414;
    for (s32 i = 0; i < count; i++, work++)
    {
        work->position.x = x;
        work->position.y = y;
        work->position.z = z;
        const Vec3 * direction = &lbl_803CAC78[start++ % 8];
        work->velocity.x = speedScale * (sign * (2.0f * direction->x));
        work->velocity.y = speedScale * (2.0f * direction->y);
        work->velocity.z = speedScale * (2.0f * direction->z);
        work->slowVelocity.x = speedScale * (sign * direction->x);
        work->slowVelocity.y = speedScale * direction->y;
        work->slowVelocity.z = speedScale * direction->z;
        work->scale = starScale * lbl_803CAD2C[i % 8].x;
        work->angleZ = 0.0f;
        work->angleSpeed = (f32) (sign * 107);
        work->angleY = -camGetPtr(CAM_ID_3D)->targetAngle;
        work->timer = 14;
        work->delay = delay;
        work->endTimer = 10;
        work->unknown_0x40 = 255.0f;
    }
    return entry;
}

void fn_800CA414(EffEntry * entry)
{
    SmallStarWork * work = (SmallStarWork *) entry->userWork;
    Vec3 pos;
    pos = work->position;
    for (s32 i = 0; i < entry->count; i++, work++)
    {
        // Stop at the first star whose delay has just expired.
        if (work->delay != 0 && --work->delay == 0)
            break;
        if (work->timer >= 0)
        {
            work->position.x += work->velocity.x;
            work->position.y += work->velocity.y;
            work->position.z += work->velocity.z;
            work->angleY = -camGetPtr(CAM_ID_3D)->targetAngle;
        }
        work->angleZ += work->angleSpeed;
        work->angleZ = reviseAngle(work->angleZ);
        work->angleSpeed *= 0.8f;
        if (work->timer < 10)
        {
            work->slowVelocity.x *= 0.5f;
            work->slowVelocity.y *= 0.5f;
            work->slowVelocity.z *= 0.5f;
            work->velocity = work->slowVelocity;
        }
        if (--work->timer < 0 && --work->endTimer < 0)
        {
            effDelete(entry);
            return;
        }
    }
    dispEntry(CAM_ID_3D, 7, dispCalcZ(&pos), fn_800CA5C0, entry);
}

void fn_800CA5C0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SmallStarWork * work = (SmallStarWork *) entry->userWork;

    GXTexObj texture;
    effGetTexObj(13, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);

    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    for (s32 i = 0; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
            break;
        Mtx34 mtx, scale, rotationY, rotationZ;
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(CAM_ID_3D)->targetAngle), rotationY, 'y');
        PSMTXRotRad(DEG_TO_RAD(work->angleZ), rotationZ, 'z');
        PSMTXScale(scale, work->scale, work->scale, work->scale);
        PSMTXConcat(mtx, rotationY, mtx);
        PSMTXConcat(mtx, rotationZ, mtx);
        PSMTXConcat(mtx, scale, mtx);
        PSMTXConcat(camGetPtr(CAM_ID_3D)->viewMtx, mtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);

        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-16.0f, 16.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(16.0f, 16.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(16.0f, -16.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-16.0f, -16.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
    }
}

}