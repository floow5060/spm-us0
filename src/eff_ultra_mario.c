/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/gxsub.h>
#include <spm/memory.h>

#include <spm/dispdrv.h>
#include <spm/mario.h>
#include <spm/system.h>

extern "C" {

#define ULTRA_MARIO_RING_COUNT 3
#define ULTRA_MARIO_PART_COUNT 24
#define ULTRA_MARIO_RING_POINT_COUNT 32

EffEntry * fn_800615C4();

typedef struct
{
/* 0x0 */ s32 active;
/* 0x4 */ f32 scale;
/* 0x8 */ f32 thickness; // relative to the radius
/* 0xC */ s32 delay; // in frames
} UltraMarioRing;
SIZE_ASSERT(UltraMarioRing, 0x10)

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec3 target;
/* 0x1C */ f32 scale;
/* 0x20 */ u8 unknown_0x20[0xc];
/* 0x2C */ s32 timer;
/* 0x30 */ s32 state;
/* 0x34 */ s32 delay; // in frames
/* 0x38 */ s32 poseSelect; // 0: animPoseIds[1], else animPoseIds[0]
/* 0x3C */ s32 trailActive;
/* 0x40 */ f32 trailX;
/* 0x44 */ f32 trailY;
} UltraMarioPart;
SIZE_ASSERT(UltraMarioPart, 0x48)

typedef struct
{
/* 0x000 */ s32 type; // 1: mirrored
/* 0x004 */ Vec3 position;
/* 0x010 */ s32 state;
/* 0x014 */ u8 unknown_0x14[4];
/* 0x018 */ s32 animPoseIds[2];
/* 0x020 */ UltraMarioRing rings[ULTRA_MARIO_RING_COUNT];
/* 0x050 */ UltraMarioPart parts[ULTRA_MARIO_PART_COUNT];
} UltraMarioWork;
SIZE_ASSERT(UltraMarioWork, 0x710)

EffEntry * fn_800CE080(s32 type, f32 x, f32 y, f32 z);
void fn_800CE19C(EffEntry * entry);
void fn_800CE84C(s32 cameraId, void * param);
bool fn_800CECCC(EffEntry * entry);

EffEntry * fn_800CE080(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "UltraMario";
    entry->count = 1;
    UltraMarioWork * work =
        (UltraMarioWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(UltraMarioWork));
    entry->userWork = work;
    entry->mainFunc = fn_800CE19C;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    for (s32 i = 0; i < ULTRA_MARIO_RING_COUNT; i++)
        work->rings[i].active = 0;
    for (s32 i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
    {
        work->parts[i].active = 0;
        work->parts[i].trailActive = 0;
    }
    work->animPoseIds[0] = -1;
    work->animPoseIds[1] = -1;
    return entry;
}

typedef struct
{
    const char * model;
    const char * anims[2];
} UltraMarioPoseSet;
SIZE_ASSERT(UltraMarioPoseSet, 0xc)

extern UltraMarioPoseSet lbl_803CB098[5]; // index character id, 4 for effects of type 1
extern Vec3 lbl_803CAF78[ULTRA_MARIO_PART_COUNT]; // x, y and scale of each part

static inline void startTrail(UltraMarioPart * part)
{
    part->trailActive = 1;
    part->trailX = part->position.x;
    part->trailY = part->position.y;
}

// Rings grow first. Then 12 figures fly in from the left, wait, and fly out to the right. The
// other 12 follow. The figures leave black trails.
void fn_800CE19C(EffEntry * entry)
{
    UltraMarioWork * work = (UltraMarioWork *) entry->userWork;
    s32 character = marioGetPtr()->character;
    if (work->type == 1)
        character = 4;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        if (work->animPoseIds[0] != -1)
            animPoseRelease(work->animPoseIds[0]);
        if (work->animPoseIds[1] != -1)
            animPoseRelease(work->animPoseIds[1]);
        effDelete(entry);
        return;
    }

    switch (work->state)
    {
        case 0: // load the model
            if (animGroupBaseAsync(lbl_803CB098[character].model, 0, NULL))
            {
                work->animPoseIds[0] = animPoseEntry(lbl_803CB098[character].model, 0);
                animPoseSetAnim(work->animPoseIds[0], lbl_803CB098[character].anims[0], true);
                work->animPoseIds[1] = animPoseEntry(lbl_803CB098[character].model, 0);
                animPoseSetAnim(work->animPoseIds[1], lbl_803CB098[character].anims[1], true);
                work->state++;
            }
            break;
        case 1: // start the rings
            for (s32 i = 0; i < ULTRA_MARIO_RING_COUNT; i++)
            {
                work->rings[i].active = 1;
                work->rings[i].scale = 0.0f;
                work->rings[i].thickness = i == 2 ? 1.0f : 0.5f;
                work->rings[i].delay = 40 * i;
            }
            work->state++;
            break;
        case 2: // the rings grow until the last one, a full disc, is large enough
            for (s32 i = 0; i < ULTRA_MARIO_RING_COUNT; i++)
            {
                if (work->rings[i].delay > 0)
                    work->rings[i].delay--;
                else
                    work->rings[i].scale += 15.0f;
            }
            if (work->rings[ULTRA_MARIO_RING_COUNT - 1].scale > 600.0f)
                work->state++;
            break;
        case 3: // start the figures
            for (u32 i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
            {
                f32 stretch = (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9) ? 1.3f : 1.0f;
                work->parts[i].active = 1;
                work->parts[i].target.x = lbl_803CAF78[i].x * stretch;
                work->parts[i].target.y = lbl_803CAF78[i].y;
                work->parts[i].target.z = 0.0f;
                work->parts[i].position.x = work->parts[i].target.x - 800.0f;
                work->parts[i].position.y = work->parts[i].target.y;
                work->parts[i].position.z = work->parts[i].target.z;
                work->parts[i].scale = lbl_803CAF78[i].z;
                work->parts[i].delay = 0;
                work->parts[i].timer = 0;
                work->parts[i].state = 0;
                work->parts[i].poseSelect = 1;
            }
            for (u32 i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
            {
                if (i < 12)
                {
                    work->parts[i].delay = (s32) i;
                    work->parts[i].timer = 0;
                    work->parts[i].state = 0;
                }
                else
                {
                    work->parts[i].state = -1; // waits for the first group
                }
            }
            work->state++;
            break;
        case 4:
            for (u32 i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
            {
                if (work->parts[i].delay > 0)
                {
                    work->parts[i].delay--;
                    continue;
                }
                switch (work->parts[i].state)
                {
                    case 0: // flies in
                        work->parts[i].position.x =
                            work->parts[i].target.x +
                            intplGetValue(INTPL_MODE_QUADRATIC_IN, -800.0f, 0.0f,
                                          work->parts[i].timer, 90);
                        if (++work->parts[i].timer > 90)
                        {
                            work->parts[i].poseSelect = 0;
                            work->parts[i].timer = 0;
                            work->parts[i].state++;
                        }
                        break;
                    case 1:
                        if (++work->parts[i].timer > 30)
                        {
                            work->parts[i].poseSelect = 1;
                            work->parts[i].timer = 0;
                            work->parts[i].state++;
                        }
                        break;
                    case 2:
                        if (++work->parts[i].timer > 30)
                        {
                            work->parts[i].timer = 0;
                            work->parts[i].state++;
                            startTrail(&work->parts[i]);
                        }
                        // The second group starts together with the end of the first one
                        for (u32 j = 0; j < ULTRA_MARIO_PART_COUNT; j++)
                        {
                            if (work->parts[j].state < 0)
                            {
                                work->parts[j].state = 10;
                                work->parts[j].delay = 25 + 5 * (s32) i;
                                startTrail(&work->parts[j]);
                            }
                        }
                        break;
                    case 3: // flies out
                        work->parts[i].position.x =
                            work->parts[i].target.x +
                            intplGetValue(INTPL_MODE_QUADRATIC_IN, 0.0f, 900.0f,
                                          work->parts[i].timer, 40);
                        if (++work->parts[i].timer > 40)
                        {
                            work->parts[i].timer = 0;
                            work->parts[i].state = 100;
                        }
                        break;
                    case 10: // flies through without a stop
                        work->parts[i].position.x =
                            work->parts[i].target.x +
                            intplGetValue(INTPL_MODE_QUADRATIC_IN, -800.0f, 900.0f,
                                          work->parts[i].timer, 80);
                        if (++work->parts[i].timer > 80)
                        {
                            work->parts[i].timer = 0;
                            work->parts[i].state = 100;
                        }
                        break;
                    case 100: // finished, see fn_800CECCC
                        break;
                }
            }
            break;
    }

    if (work->animPoseIds[0] != -1)
        animPoseMain(work->animPoseIds[0]);
    if (work->animPoseIds[1] != -1)
        animPoseMain(work->animPoseIds[1]);
    dispEntry(CAM_ID_2D, 4, 1000.0f, fn_800CE84C, entry);
}

// Draws the rings, the black trails and the small figures.
void fn_800CE84C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    UltraMarioWork * work = (UltraMarioWork *) entry->userWork;
    CamEntry * camera = camGetPtr(cameraId);
    Mtx34 base, mtx, scale, rot;

    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_LEQUAL, false);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {230, 230, 230, 255});
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rot, 'y');
    PSMTXConcat(mtx, rot, base);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    u32 i;
    for (s32 ring = 0; ring < ULTRA_MARIO_RING_COUNT; ring++)
    {
        if (work->rings[ring].active && work->rings[ring].delay <= 0)
        {
            PSMTXScale(scale, work->rings[ring].scale, work->rings[ring].scale,
                       work->rings[ring].scale);
            PSMTXConcat(base, scale, mtx);
            PSMTXConcat(camera->viewMtx, mtx, mtx);
            GXLoadPosMtxImm(mtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, ULTRA_MARIO_RING_POINT_COUNT * 2);
            for (s32 j = 0; j < ULTRA_MARIO_RING_POINT_COUNT; j++)
            {
                f32 x, y;
                f32 angle = 2.0f * PI * j / 31.0f;
                x = sinf(angle);
                y = cosf(angle);
                f32 radius = 1.0f - work->rings[ring].thickness;
                GXPosition3f32(x, y, 0.0f);
                GXPosition3f32(radius * x, radius * y, 0.0f);
            }
            GXEnd();
        }
    }

    gxsubInit();
    for (i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
    {
        if (work->parts[i].trailActive)
        {
            f32 height = -60.0f * work->parts[i].scale;
            f32 x = work->parts[i].trailX;
            f32 y = work->parts[i].trailY;
            f32 width = work->parts[i].position.x - x;
            if (work->type == 1)
            {
                x *= -1.0f;
                width *= -1.0f;
            }
            // Keeps the trail between -180 and 180
            if (y < -180.0f)
                y = -180.0f;
            if (y - height > 180.0f)
                height = y - 180.0f;
            gxsubDrawQuad(x, y, width, height, (GXColor) {0, 0, 0, 255});
        }
    }

    for (i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
    {
        f32 angle = 180.0f;
        if (work->parts[i].active && work->parts[i].delay <= 0)
        {
            if (work->type != 1)
            {
                PSMTXTrans(mtx, work->parts[i].position.x, work->parts[i].position.y,
                           work->parts[i].position.z);
            }
            else
            {
                PSMTXTrans(mtx, -work->parts[i].position.x, work->parts[i].position.y,
                           work->parts[i].position.z);
                PSMTXScale(scale, 0.1f, 0.1f, 0.0f);
                PSMTXConcat(mtx, scale, mtx);
                angle = 0.0f;
            }
            if (!work->parts[i].poseSelect)
            {
                animPoseDrawMtx(work->animPoseIds[1], mtx, 2, angle,
                                10.0f * work->parts[i].scale);
            }
            else
            {
                animPoseDrawMtx(work->animPoseIds[0], mtx, 2, angle,
                                10.0f * work->parts[i].scale);
            }
        }
    }
}

// Returns whether all parts have reached state 100.
bool fn_800CECCC(EffEntry * entry)
{
    UltraMarioWork * work = (UltraMarioWork *) entry->userWork;
    u32 i;
    for (i = 0; i < ULTRA_MARIO_PART_COUNT; i++)
    {
        if (work->parts[i].state != 100)
            break;
    }
    if (i >= ULTRA_MARIO_PART_COUNT)
        return true;
    return false;
}

}
