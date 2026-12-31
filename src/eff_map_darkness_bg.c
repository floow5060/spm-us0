/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/mapdrv.h>
#include <spm/offscreendrv.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

#define MAP_DARKNESS_PARTICLE_COUNT 55

typedef struct
{
/* 0x00 */ s16 active;
/* 0x02 */ s16 frame;
/* 0x04 */ f32 x; // relative to the effect
/* 0x08 */ f32 y;
/* 0x0C */ u8 unknown_0xc[0x14 - 0xc];
} MapDarknessParticle;
SIZE_ASSERT(MapDarknessParticle, 0x14)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ u8 unknown_0x4[0xa - 0x4];
/* 0x00A */ s16 count;
/* 0x00C */ MapDarknessParticle particles[MAP_DARKNESS_PARTICLE_COUNT];
} MapDarknessGroup;
SIZE_ASSERT(MapDarknessGroup, 0x458)

typedef struct
{
/* 0x00 */ s16 active;
/* 0x02 */ s16 frame;
/* 0x04 */ f32 x; // relative to the effect
/* 0x08 */ f32 y;
/* 0x0C */ f32 scale;
/* 0x10 */ s16 angleZ; // in degrees
/* 0x12 */ s16 animIndex;
} MapDarknessScaledParticle;
SIZE_ASSERT(MapDarknessScaledParticle, 0x14)

// Same size as EffMapDarknessBg in spm/eff/eff_map_darkness.h, which doesn't have all fields yet
typedef struct
{
/* 0x000 */ s32 unknown_0x0; // fn_800B6950 returns it plus 1
/* 0x004 */ u8 unknown_0x4[0x10 - 0x4];
/* 0x010 */ bool unknown_0x10;
/* 0x011 */ u8 unknown_0x11[0x14 - 0x11];
/* 0x014 */ f32 scale;
/* 0x018 */ Vec3 position;
/* 0x024 */ u8 unknown_0x24[0x28 - 0x24];
/* 0x028 */ f32 unknown_0x28;
/* 0x02C */ f32 unknown_0x2c;
/* 0x030 */ MapDarknessGroup groupA; // drawn last
/* 0x488 */ MapDarknessGroup groupB; // each particle is a quarter turn further
/* 0x8E0 */ s32 animIds[3]; // of scaledParticles
/* 0x8EC */ s16 durations[3]; // in frames
/* 0x8F2 */ u8 unknown_0x8f2[0x8f8 - 0x8f2];
/* 0x8F8 */ MapDarknessScaledParticle scaledParticles[2];
/* 0x920 */ s32 animId;
/* 0x924 */ s32 frame;
/* 0x928 */ f32 animScale; // of animId, in addition to scale
/* 0x92C */ u8 unknown_0x92c[0x930 - 0x92c];
/* 0x930 */ bool shouldVoidGrow;
/* 0x931 */ u8 unknown_0x931[0x938 - 0x931];
/* 0x938 */ Vec3 unknown_0x938;
} MapDarknessBgWork;
SIZE_ASSERT(MapDarknessBgWork, 0x944)

extern EffEntry * lbl_8056D8D0;

void fn_800B6934();
s32 fn_800B6950();
void fn_800B6974(f32 scale, f32 dx, f32 dy, f32 dz);
void fn_800B6A60(f32 scale, f32 dx, f32 dy, f32 dz);
void fn_800B6B44();
void fn_800B6B78(s32 arg);

// NOT_DECOMPILED fn_800B6164
// NOT_DECOMPILED fn_800B6268

void fn_800B6934()
{
    if (lbl_8056D8D0 != NULL)
        ((MapDarknessBgWork *) lbl_8056D8D0->userWork)->shouldVoidGrow = true;
}

// 0 without an effect
s32 fn_800B6950()
{
    if (lbl_8056D8D0 != NULL)
        return ((MapDarknessBgWork *) lbl_8056D8D0->userWork)->unknown_0x0 + 1;
    return 0;
}

void fn_800B6974(f32 scale, f32 dx, f32 dy, f32 dz)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    if (lbl_8056D8D0 != NULL)
    {
        MapDarknessBgWork * work = (MapDarknessBgWork *) lbl_8056D8D0->userWork;
        Vec3 pos;
        pos.x = cam->target.x - 0.8f * cam->target.x;
        pos.y = cam->target.y - (cam->target.y * work->unknown_0x2c +
                                 (40.0f * (1.0f - work->unknown_0x28) + 50.0f));
        pos.z = 0.0f;
        pos.x += dx;
        pos.y += dy;
        pos.z += dz;
        work->unknown_0x938.x = pos.x * scale;
        work->unknown_0x938.y = pos.y * scale;
        work->unknown_0x938.z = pos.z * scale;
    }
}

// Like fn_800B6974, but x doesn't depend on the camera
void fn_800B6A60(f32 scale, f32 dx, f32 dy, f32 dz)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    if (lbl_8056D8D0 != NULL)
    {
        MapDarknessBgWork * work = (MapDarknessBgWork *) lbl_8056D8D0->userWork;
        Vec3 pos;
        pos.x = 0.0f;
        pos.y = cam->target.y - (cam->target.y * work->unknown_0x2c +
                                 (40.0f * (1.0f - work->unknown_0x28) + 50.0f));
        pos.z = 0.0f;
        pos.x += dx;
        pos.y += dy;
        pos.z += dz;
        work->unknown_0x938.x = pos.x * scale;
        work->unknown_0x938.y = pos.y * scale;
        work->unknown_0x938.z = pos.z * scale;
    }
}

void fn_800B6B44()
{
    if (lbl_8056D8D0 != NULL)
    {
        effSoftDelete(lbl_8056D8D0);
        lbl_8056D8D0 = NULL;
    }
}

void fn_800B6B78(s32 arg)
{
    if (lbl_8056D8D0 != NULL)
    {
        MapDarknessBgWork * work = (MapDarknessBgWork *) lbl_8056D8D0->userWork;
        if (arg)
            work->unknown_0x10 = false;
        else
            work->unknown_0x10 = true;
    }
}

// NOT_DECOMPILED fn_800B6BA8

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F998(GXColor color);
void fn_8005FA50(s32 mode);
s32 fn_800632E4();
void fn_800B7440(s32 cameraId, void * param);
void fn_800B77F0(s32 cameraId, void * param);

void fn_800B7440(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MapDarknessBgWork * work = (MapDarknessBgWork *) entry->userWork;
    GXColor color;
    mapGetBlend(&color);
    if (color.a == 0)
        return;
    fn_8005F998(color);

    Mtx34 trans, temp, result, scaleMtx;
    s32 i;
    PSMTXScale(scaleMtx, work->scale, work->scale, 1.0f);
    fn_8005FA50(0);
    PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, work->animScale * work->scale, work->animScale * work->scale, 1.0f);
    PSMTXConcat(trans, temp, result);
    fn_8005F714(work->animId, result, (f32) (work->frame - 1));

    if (work->scale > 0.0f)
    {
        for (i = 0; i < work->groupB.count; i++)
        {
            if (work->groupB.particles[i].active && work->groupB.particles[i].frame > 0)
            {
                PSMTXTrans(trans, work->position.x + work->groupB.particles[i].x,
                           work->position.y + work->groupB.particles[i].y, work->position.z);
                PSMTXConcat(trans, scaleMtx, result);
                PSMTXRotRad(DEG_TO_RAD((f32) (i * 90)), temp, 'z');
                PSMTXConcat(result, temp, result);
                fn_8005F714(work->groupB.animId, result,
                            (f32) (work->groupB.particles[i].frame - 1));
            }
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (work->scaledParticles[i].active)
        {
            PSMTXTrans(trans, work->position.x + work->scaledParticles[i].x,
                       work->position.y + work->scaledParticles[i].y, work->position.z);
            PSMTXScale(temp, work->scaledParticles[i].scale, work->scaledParticles[i].scale, 1.0f);
            PSMTXConcat(trans, temp, result);
            PSMTXRotRad(DEG_TO_RAD((f32) work->scaledParticles[i].angleZ), temp, 'z');
            PSMTXConcat(result, temp, result);
            fn_8005F714(work->animIds[work->scaledParticles[i].animIndex], result,
                        (f32) (work->scaledParticles[i].frame - 1));
        }
    }

    if (work->scale >= 0.0f)
    {
        for (i = 0; i < work->groupA.count; i++)
        {
            if (work->groupA.particles[i].active && work->groupA.particles[i].frame > 0)
            {
                PSMTXTrans(trans, work->position.x + work->groupA.particles[i].x,
                           work->position.y + work->groupA.particles[i].y, work->position.z);
                PSMTXConcat(trans, scaleMtx, temp);
                fn_8005F714(work->groupA.animId, temp,
                            (f32) (work->groupA.particles[i].frame - 1));
            }
        }
    }
    fn_8005FA50(-1);
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

// Draws the effect and adds the screen area it covers to its offscreen entry
void fn_800B77F0(s32 cameraId, void * param)
{
    if (fn_800632E4() != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_800B7440(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(fn_800632E4(), left, top, right, bottom);
    }
}

}
