#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/hitdrv.h>
#include <spm/eff_sub.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ f32 baseX;
/* 0x04 */ f32 x;
/* 0x08 */ f32 y;
/* 0x0C */ f32 scale; // 0 or less if the bubble is gone
/* 0x10 */ s32 phase; // in frames
} MapBubble;
SIZE_ASSERT(MapBubble, 0x14)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ MapBubble bubbles[3];
/* 0x50 */ f32 speed;
/* 0x54 */ s32 frame;
/* 0x58 */ s32 duration; // in frames, the bubbles shrink after it
/* 0x5C */ s32 animId;
/* 0x60 */ f32 surfaceY; // the bubbles are gone from here on
} MapBubbleWork;
SIZE_ASSERT(MapBubbleWork, 0x64)

void fn_80060BDC(GXColor * color1, GXColor * color2, f32 y);
BOOL fn_800969A8(HitCheckQuery * query, HitObj * hit);
EffEntry * fn_800969B4(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80096BDC(EffEntry * entry);
void fn_80096DF8(s32 cameraId, void * param);

BOOL fn_800969A8(HitCheckQuery * query, HitObj * hit)
{
    (void) query;
    return (hit->attr & 0x200) != 0;
}

EffEntry * fn_800969B4(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_bubble";
    MapBubbleWork * work = (MapBubbleWork *) __memAlloc(HEAP_EFFECT, sizeof(MapBubbleWork));
    entry->userWork = work;
    entry->mainFunc = fn_80096BDC;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("map_bubble", "A");
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    for (s32 i = 0; i < 3; i++)
    {
        work->bubbles[i].x = 0.0f;
        work->bubbles[i].baseX = frand(0.5f) - 0.25f;
    }
    work->bubbles[0].scale = 1.0f;
    work->bubbles[1].scale = 0.6f;
    work->bubbles[2].scale = 0.72f;
    work->bubbles[0].y = 0.0f;
    work->bubbles[1].y = -10.0f;
    work->bubbles[2].y = -13.0f;
    work->bubbles[0].phase = 20;
    work->bubbles[1].phase = 6;
    work->bubbles[2].phase = 16;
    work->speed = 2.0f * (0.3f + frand(0.2f));

    // Looks down from far above for the first surface with 0x200
    f32 normalZ, normalY, normalX;
    f32 distance = 10000.0f;
    f32 hitZ, hitY, hitX;
    HitObj * surface = hitCheckFilter(x, 5000.0f + y, z, 0.0f, -1.0f, 0.0f, fn_800969A8,
                                      &hitX, &hitY, &hitZ, &distance,
                                      &normalX, &normalY, &normalZ);
    work->surfaceY = surface ? hitY : 10000.0f;
    work->duration = 60 + irand(60);
    return entry;
}

void fn_80096BDC(EffEntry * entry)
{
    MapBubbleWork * work = (MapBubbleWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        work->bubbles[0].scale -= 0.01f;
        work->bubbles[1].scale -= 0.01f;
        work->bubbles[2].scale -= 0.01f;
    }
    work->frame++;

    s32 i;
    for (i = 0; i < 3; i++)
    {
        work->bubbles[i].x =
            work->bubbles[i].baseX +
            3.0f * (f32) sin(6.2831855f * (work->frame + work->bubbles[i].phase) / 20.0f);
        work->bubbles[i].y += work->speed;
        if (work->position.y + work->bubbles[i].y >= work->surfaceY)
            work->bubbles[i].scale = 0.0f;
    }
    s32 gone = 0;
    for (i = 0; i < 3; i++)
    {
        if (work->bubbles[i].scale <= 0.0f)
            gone++;
    }
    if (gone == 3)
    {
        effDelete(entry);
        return;
    }

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_80096DF8, entry);
}

void fn_80096DF8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapBubbleWork * work = (MapBubbleWork *) entry->userWork;
    GXColor color1, color2;
    Mtx34 mtx, move, part, rotation;
    fn_80060BDC(&color1, &color2, work->position.y);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    effSubSetColorOverride(true, color1, color2);
    for (s32 i = 0; i < 3; i++)
    {
        f32 scale = work->bubbles[i].scale;
        if (scale <= 0.0f)
            continue;
        PSMTXTrans(move, scale * work->bubbles[i].x, work->bubbles[i].y, 20.9f);
        PSMTXConcat(mtx, move, part);
        PSMTXScale(move, scale, scale, scale);
        PSMTXConcat(part, move, part);
        fn_8005F714(work->animId, part, (f32) (work->frame - 1));
    }
    effSubSetColorOverride(false, (GXColor) {255, 255, 255, 255}, (GXColor) {255, 255, 255, 255});
}

}
