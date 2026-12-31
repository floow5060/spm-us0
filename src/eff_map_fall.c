/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

EffEntry * fn_800615CC(s32 type);
s32 fn_8005FB4C(const char * name, const char * anim);
extern const char * const lbl_803C9EA8[3]; // animation names
extern const f32 lbl_803C9EB4[3];

void fn_8005FA68(u32 handle, GXTexMapID map);
u32 fn_80060298(u32 handle, s32 target);

#define MAP_FALL_TRAIL_MAX 30

typedef struct
{
/* 0x000 */ s32 index;
/* 0x004 */ Vec3 position;
/* 0x010 */ u8 unknown_0x10[0x1c - 0x10];
/* 0x01C */ Vec3 velocity;
/* 0x028 */ s32 bounced;
/* 0x02C */ bool checkGround;
/* 0x02D */ u8 unknown_0x2d[3];
/* 0x030 */ Vec3 trailPositions[MAP_FALL_TRAIL_MAX];
/* 0x198 */ Vec3 trailDirections[MAP_FALL_TRAIL_MAX];
/* 0x300 */ s32 trailCount; // total samples, including those overwritten
/* 0x304 */ s32 trailIndex; // next slot in the ring
/* 0x308 */ s32 drawCount; // the same value as trailCount after an update
/* 0x30C */ f32 trailLengths[MAP_FALL_TRAIL_MAX];
/* 0x384 */ f32 trailLength;
/* 0x388 */ s32 trailCapacity; // at most MAP_FALL_TRAIL_MAX
/* 0x38C */ s32 duration; // a negative value ends the effect
/* 0x390 */ u32 handle;
} MapFallWork;
SIZE_ASSERT(MapFallWork, 0x394)
OFFSET_ASSERT(MapFallWork, trailDirections, 0x198)
OFFSET_ASSERT(MapFallWork, trailLengths, 0x30c)
OFFSET_ASSERT(MapFallWork, trailCapacity, 0x388)

EffEntry * fn_800B0ACC(s32 index, f32 x, f32 y, f32 z, f32 destX, f32 destY, f32 destZ, f32 speed);
void fn_800B0CDC(EffEntry * entry);
void fn_800B0FE4(s32 cameraId, void * param);

// The caller selects an animation (A1 to A3) and supplies a positive speed.
// Returns NULL if there is no free entry.
EffEntry * fn_800B0ACC(s32 index, f32 x, f32 y, f32 z, f32 destX, f32 destY, f32 destZ, f32 speed)
{
    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "map_fall";
    entry->count = 1;
    MapFallWork * work = (MapFallWork *) __memAlloc(HEAP_EFFECT, sizeof(MapFallWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B0CDC;
    work->index = index;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;

    f32 dx = destX - x;
    f32 dy = destY - y;
    f32 dz = destZ - z;
    f32 length = dx * dx + dy * dy + dz * dz;
    // A zero-length path has zero velocity.
    f32 factor = length;
    if (length)
    {
        length = (f32) sqrt(length);
        factor = speed / length;
    }
    work->velocity.x = dx * factor;
    work->velocity.y = dy * factor;
    work->velocity.z = dz * factor;
    work->duration = (s32) (length / speed);

    work->handle = fn_80060298((u32) fn_8005FB4C("map_fall", lbl_803C9EA8[work->index]), 0);
    work->trailCapacity = (s32) (8.0f * lbl_803C9EB4[index]);
    if (work->trailCapacity > MAP_FALL_TRAIL_MAX)
        work->trailCapacity = MAP_FALL_TRAIL_MAX;
    work->bounced = 0;
    work->checkGround = true;
    work->trailCount = 0;
    work->drawCount = 0;
    work->trailIndex = 0;
    work->trailLength = 0.0f;
    return entry;
}

// Moves the picture, lets it bounce once and stores its path for the trail.
void fn_800B0CDC(EffEntry * entry)
{
    MapFallWork * work = (MapFallWork *) entry->userWork;
    MarioWork * mp = marioGetPtr();
    f32 speed = gp->gameSpeed;
    GXColor blend;
    mapGetBlend(&blend);
    if (blend.a == 0)
        return;

    if (work->checkGround && work->velocity.y < 0.0f)
    {
        f32 x = work->position.x + work->velocity.x * speed;
        f32 y = work->position.y + work->velocity.y * speed;
        f32 z = work->position.z + work->velocity.z * speed;
        f32 distance = 64.0f;
        // Only the distance is used. The original passes one variable for two results.
        f32 ignored, hitZ, normalX, normalY, normalZ;
        HitObj * hit = hitCheckFilter(x, y, z, 0.0f, -1.0f, 0.0f, NULL,
                                      &ignored, &ignored, &hitZ, &distance,
                                      &normalX, &normalY, &normalZ);
        if (hit != NULL && distance < 10.0f)
        {
            work->velocity.y = 0.7f * -work->velocity.y;
            work->velocity.x *= 0.9f;
            work->bounced++;
            work->checkGround = false;
        }
    }
    if (work->bounced)
    {
        work->velocity.y += -0.1f * speed;
        if (work->velocity.y < -3.0f)
            work->velocity.y = -3.0f;
    }
    // Cull the trail once it falls below Mario.
    if (mp->position.y - work->position.y > 300.0f)
        work->duration = -1;

    work->trailPositions[work->trailIndex] = work->position;
    Vec3 * direction = &work->trailDirections[work->trailIndex];
    direction->x = work->velocity.x;
    direction->y = work->velocity.y;
    direction->z = 0.0f;
    f32 length = direction->x * direction->x + direction->y * direction->y +
                 direction->z * direction->z;
    if (length > 0.01f)
    {
        PSVECNormalize(direction, direction);
        length = (f32) sqrt(length);
    }
    else if (work->trailCount >= 1)
    {
        // Retain the previous direction at low speed.
        *direction = work->trailDirections[(work->trailCount - 1) % work->trailCapacity];
    }
    work->trailLength += length;
    work->trailLengths[work->trailIndex] = work->trailLength;
    work->drawCount = work->trailCount + 1;
    work->trailLength = 0.0f;
    work->trailCount++;
    work->trailIndex++;
    if (work->trailIndex >= work->trailCapacity)
        work->trailIndex = 0;

    work->position.x += work->velocity.x * speed;
    work->position.y += work->velocity.y * speed;
    work->position.z += work->velocity.z * speed;
    if (work->duration < 0)
    {
        effDelete(entry);
        return;
    }
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_800B0FE4, entry);
}
// Draws the trail as a strip along the stored points, starting with the newest.
void fn_800B0FE4(s32 cameraId, void * param)
{
    CamEntry * cam = camGetPtr(cameraId);
    EffEntry * entry = (EffEntry *) param;
    MapFallWork * work = (MapFallWork *) entry->userWork;
    GXColor blend;
    mapGetBlend(&blend);
    if (blend.a == 0)
        return;

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    fn_8005FA68(work->handle, GX_TEXMAP0);
    GXSetChanMatColor(GX_COLOR0A0, blend);

    Mtx34 mtx;
    PSMTXTrans(mtx, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(cam->viewMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    s32 count = work->drawCount;
    s32 last = (count - 1) % work->trailCapacity;
    if (count >= work->trailCapacity)
        count = work->trailCapacity;
    if (count > 1)
    {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16) (count * 2));
        f32 u, du;
        if (work->velocity.x < 0.0f)
        {
            u = 0.0f;
            du = 1.0f;
        }
        else
        {
            u = 1.0f;
            du = -1.0f;
        }
        for (s32 i = 0; i < count; i++)
        {
            s32 index = last - i;
            if (index < 0)
                index += work->trailCapacity;
            // Offset both sides along the normal to the trail.
            Vec3 offset;
            offset.x = 12.0f * work->trailDirections[index].y;
            offset.y = 12.0f * -work->trailDirections[index].x;
            const Vec3 * point = &work->trailPositions[index];
            f32 x1 = offset.x + point->x;
            f32 y1 = offset.y + point->y;
            f32 x2 = point->x - offset.x;
            f32 y2 = point->y - offset.y;
            f32 z = point->z;

            // Emit the upper vertex first.
            if (offset.y > 0.0f)
            {
                GXPosition3f32(x1, y1, z);
                GXTexCoord2f32(u, 0.0f);
                GXPosition3f32(x2, y2, z);
                GXTexCoord2f32(u, 1.0f);
            }
            else
            {
                GXPosition3f32(x2, y2, z);
                GXTexCoord2f32(u, 0.0f);
                GXPosition3f32(x1, y1, z);
                GXTexCoord2f32(u, 1.0f);
            }
            u += du / (work->trailCapacity - 1);
        }
        GXEnd();
    }
}

}
