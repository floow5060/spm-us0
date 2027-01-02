/* This file is partially decompiled and is not linked into the final DOL. */

#include <common.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/eff/eff_small_star.h>
#include <spm/memory.h>

extern "C" {

#define SMALL_STAR_COLOR_COUNT 36

typedef struct
{
/* 0x0 */ s16 x;
/* 0x2 */ s16 y;
/* 0x4 */ s16 z;
/* 0x6 */ s16 s; // 5 fraction bits
/* 0x8 */ s16 t;
/* 0xA */ GXColor color;
} SmallStarVtx;
SIZE_ASSERT(SmallStarVtx, 0xe)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec3 velocity;
/* 0x1C */ f32 angleZ; // in degrees
/* 0x20 */ f32 angleSpeed;
/* 0x24 */ s32 alpha;
/* 0x28 */ s32 duration; // in frames
/* 0x2C */ s32 frame;
/* 0x30 */ u8 cameraId;
/* 0x31 */ u8 unknown_0x31[3];
} SmallStarWork;
SIZE_ASSERT(SmallStarWork, 0x34)

extern u8 lbl_803CA6A0[SMALL_STAR_COLOR_COUNT]; // color components, three for each step
extern SmallStarVtx lbl_803CA6C8[4];

EffEntry * fn_800615C4();

// US0 advances this counter on each successful entry, independently of angleZ.
static f32 angleCounter;

void fn_800C1E44(SmallStarVtx * vertices);
void fn_800C1F0C(u16 a, u16 b, u16 c, u16, u16 d, u16 e, u16 f, u16);
void fn_800C25AC(EffEntry * entry);
void fn_800C28AC(s32 cameraId, void * param);

void fn_800C1E44(SmallStarVtx * vertices)
{
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 5);
    GXSetArray(GX_VA_POS, &vertices->x, sizeof(SmallStarVtx));
    GXSetArray(GX_VA_CLR0, &vertices->color, sizeof(SmallStarVtx));
    GXSetArray(GX_VA_TEX0, &vertices->s, sizeof(SmallStarVtx));
}

static inline void emitVertex(u16 index)
{
    GXPosition1x16(index);
    GXColor1x16(index);
    GXTexCoord1x16(index);
}

// The fourth and eighth arguments are unused in US0.
void fn_800C1F0C(u16 a, u16 b, u16 c, u16, u16 d, u16 e, u16 f, u16)
{
    emitVertex(a);
    emitVertex(b);
    emitVertex(c);
    emitVertex(d);
    emitVertex(e);
    emitVertex(f);
}

static inline void rotateVelocity(Vec3 * velocity, Mtx34 rotation, f32 dx, f32 dy, f32 dz)
{
    velocity->x = rotation[0][0] * dx + rotation[0][1] * dy + rotation[0][2] * dz;
    velocity->y = rotation[1][0] * dx + rotation[1][1] * dy + rotation[1][2] * dz;
    velocity->z = rotation[2][0] * dx + rotation[2][1] * dy + rotation[2][2] * dz;
}

// Types 0-2 and 4 span a full turn and need at least two stars.
// Type 3 also supports a single star on the input axis.
EffEntry * effSmallStarEntry(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, s32 type, s32 count)
{
    EffEntry * entry = fn_800615C4();
    if (count == 0)
        return NULL;

    f32 lengthSq = dx * dx + dy * dy + dz * dz;
    if (!lengthSq)
        return NULL;
    f32 scale = -1.0f / sqrtf(lengthSq);
    dx *= scale;
    dy *= scale;
    dz *= scale;

    // Choose a perpendicular vector for the ring around the axis.
    f32 px, py, pz;
    if (dx)
    {
        px = -dy / dx;
        py = 1.0f;
        pz = 0.0f;
    }
    else if (dy)
    {
        px = 1.0f;
        py = -dx / dy;
        pz = 0.0f;
    }
    else
    {
        px = 1.0f;
        py = 0.0f;
        pz = -dx / dz;
    }
    lengthSq = px * px + py * py + pz * pz;
    if (!lengthSq)
        return NULL;
    scale = 1.0f / sqrtf(lengthSq);
    px *= scale;
    py *= scale;
    pz *= scale;
    dx *= 8.0f;
    dy *= 8.0f;
    dz *= 8.0f;
    px *= 8.0f;
    py *= 8.0f;
    pz *= 8.0f;

    entry->effName = "SmallStarN64";
    entry->count = count;
    entry->userWork = __memAlloc(HEAP_EFFECT, sizeof(SmallStarWork) * count);
    entry->mainFunc = fn_800C25AC;
    SmallStarWork * work = (SmallStarWork *) entry->userWork;
    for (s32 i = 0; i < count; i++, work++)
    {
        f32 cameraAngle = DEG_TO_RAD(camGetPtr(CAM_ID_3D)->targetAngle);
        work->type = type;
        work->position.x = x;
        work->position.y = y;
        work->position.z = z;
        work->cameraId = CAM_ID_3D;
        Mtx34 rotation;
        Vec3 axis;
        f32 angle;
        switch (type)
        {
            case 0:
            case 1:
            case 2:
                axis = (Vec3) {dx, dy, dz};
                PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(360.0f * i / (count - 1)));
                work->velocity.x = dx + rotation[0][0] * px + rotation[0][1] * py
                                 + rotation[0][2] * pz;
                work->velocity.y = dy + rotation[1][0] * px + rotation[1][1] * py
                                 + rotation[1][2] * pz;
                work->velocity.z = dz + rotation[2][0] * px + rotation[2][1] * py
                                 + rotation[2][2] * pz;
                break;
            case 3:
                axis = (Vec3) {sinf(cameraAngle), 0.0f, -cosf(cameraAngle)};
                angle = count == 1 ? 0.0f : 100.0f * i / (count - 1) - 50.0f;
                PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(angle));
                rotateVelocity(&work->velocity, rotation, dx, dy, dz);
                break;
            case 4:
                axis = (Vec3) {sinf(cameraAngle), 0.0f, -cosf(cameraAngle)};
                PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(360.0f * i / (count - 1)));
                rotateVelocity(&work->velocity, rotation, dx, dy, dz);
                break;
        }
        switch (type)
        {
            case 0:
                work->angleSpeed = 0.0f;
                work->duration = 24;
                break;
            case 1:
                work->angleSpeed = 20.0f;
                work->duration = 24;
                break;
            case 2:
                work->angleSpeed = 20.0f;
                work->velocity.x *= 0.5f;
                work->velocity.y *= 0.5f;
                work->velocity.z *= 0.5f;
                work->duration = 40;
                break;
            case 3:
            case 4:
                work->angleSpeed = 20.0f;
                work->duration = 24;
                break;
        }
        work->angleZ = 0.0f;
        work->frame = 0;
        work->alpha = 255;
    }

    angleCounter += 15.0f;
    if (angleCounter > 360.0f)
        angleCounter = 0.0f;
    return entry;
}

void fn_800C25AC(EffEntry * entry)
{
    SmallStarWork * work = (SmallStarWork *) entry->userWork;
    Vec3 pos = {work->position.x, work->position.y, work->position.z};
    s32 duration = --work->duration;
    work->frame++;
    if (duration < 0)
    {
        effDelete(entry);
        return;
    }

    s32 angle = work->frame * 6;
    for (s32 i = 0; i < entry->count; i++, work++)
    {
        if (work->type == 2)
        {
            // Rises and falls again
            work->velocity.y = 4.0f * cosf(DEG_TO_RAD(angle));
            work->velocity.x *= 0.94f;
            work->velocity.z *= 0.94f;
            if (work->velocity.y < 0.0f)
            {
                work->angleSpeed *= 0.8f;
                work->alpha *= 0.6f;
            }
        }
        else
        {
            if (duration > 5)
            {
                work->velocity.x *= 0.8f;
                work->velocity.y *= 0.8f;
                work->velocity.z *= 0.8f;
            }
            if (duration < 20 && duration > 5)
            {
                if (work->type == 0)
                    work->angleSpeed += 1.0f;
            }
            else if (duration < 5)
            {
                work->angleSpeed *= 0.8f;
                work->alpha *= 0.6f;
                work->velocity.x *= 0.7f;
                work->velocity.y *= 0.7f;
                work->velocity.z *= 0.7f;
            }
        }
        work->position.x += work->velocity.x;
        work->position.y += work->velocity.y;
        work->position.z += work->velocity.z;
        work->angleZ += work->angleSpeed;
    }

    dispEntry(((SmallStarWork *) entry->userWork)->cameraId, 10, dispCalcZ(&pos),
              fn_800C28AC, entry);
}

void fn_800C28AC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    CamEntry * camera = camGetPtr(cameraId);
    SmallStarWork * work = (SmallStarWork *) entry->userWork;
    GXTexObj texture;
    Mtx34 mtx, rotationY, rotationZ;

    GXSetZMode(false, GX_ALWAYS, false);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    effGetTexObjN64(0, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetCullMode(GX_CULL_NONE);
    fn_800C1E44(lbl_803CA6C8);

    // Advance the starting color by one RGB triplet per frame.
    s32 index = (work->frame - 1) * 3 % SMALL_STAR_COLOR_COUNT;
    for (s32 i = 0; i < entry->count; i++, work++)
    {
        GXSetTevColor(GX_TEVREG0, (GXColor) {lbl_803CA6A0[index % SMALL_STAR_COLOR_COUNT],
                                             lbl_803CA6A0[(index + 1) % SMALL_STAR_COLOR_COUNT],
                                             lbl_803CA6A0[(index + 2) % SMALL_STAR_COLOR_COUNT],
                                             (u8) work->alpha});
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(CAM_ID_3D)->targetAngle), rotationY, 'y');
        PSMTXRotRad(DEG_TO_RAD(work->angleZ), rotationZ, 'z');
        PSMTXConcat(mtx, rotationY, mtx);
        PSMTXConcat(mtx, rotationZ, mtx);
        PSMTXConcat(camera->viewMtx, mtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 6);
        fn_800C1F0C(0, 1, 2, 0, 0, 2, 3, 0);
        GXEnd();
        index += 3;
    }
}

}
