#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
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
/* 0x0 */ bool active;
/* 0x4 */ s32 frame;
/* 0x8 */ f32 x;
/* 0xC */ f32 y;
} LevelupFlash;
SIZE_ASSERT(LevelupFlash, 0x10)

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 alpha;
/* 0x02 */ s16 age; // in frames
/* 0x04 */ f32 x;
/* 0x08 */ f32 y;
/* 0x0C */ f32 speedX;
/* 0x10 */ f32 speedY;
/* 0x14 */ s16 rotationX; // in degrees
/* 0x16 */ s16 rotationY;
/* 0x18 */ s16 rotationZ;
/* 0x1A */ s16 rotSpeedX;
/* 0x1C */ s16 rotSpeedY;
/* 0x1E */ s16 rotSpeedZ;
} LevelupParticle;
SIZE_ASSERT(LevelupParticle, 0x20)

typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 duration; // longer animation in frames
/* 0x08 */ s32 type; // only stored
/* 0x0C */ s32 animIds[2];
/* 0x14 */ s32 state; // 0 loading, 1 waiting, 2 running, 3 end
/* 0x18 */ bool start; // not set to true by these functions
/* 0x19 */ bool loaded;
/* 0x1A */ bool ending;
/* 0x1C */ f32 x;
/* 0x20 */ f32 y;
/* 0x24 */ s32 flashAnimId;
/* 0x28 */ s32 flashDuration; // in frames
/* 0x2C */ s32 timer; // until the next flash
/* 0x30 */ LevelupFlash flashes[3];
/* 0x60 */ s32 particleAnimId;
/* 0x64 */ s32 particleLifetime; // in frames
/* 0x68 */ LevelupParticle particles[60];
} LevelupWork;
SIZE_ASSERT(LevelupWork, 0x7e8)

bool fn_80060B40(const char * name);
void fn_8005FB30(bool enable, f32 a, f32 b);
void fn_8005F998(GXColor color);
EffEntry * fn_800AC138(s32 type, f32 x, f32 y);
BOOL fn_800AC1E0(EffEntry * entry);
void fn_800AC208(EffEntry * entry);
void fn_800AC890(s32 cameraId, void * param);

static GXColor palette[] = {
    {0xff, 0x00, 0x00, 0xff}, {0xff, 0x80, 0x00, 0xff}, {0xff, 0xff, 0x00, 0xff},
    {0x00, 0xff, 0x00, 0xff}, {0x00, 0xff, 0xff, 0xff}, {0x00, 0x00, 0xff, 0xff},
    {0xff, 0x00, 0xff, 0xff}, {0x80, 0xff, 0x00, 0xff},
};

EffEntry * fn_800AC138(s32 type, f32 x, f32 y)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_levelup";
    LevelupWork * work = (LevelupWork *) __memAlloc(HEAP_EFFECT, sizeof(LevelupWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AC208;
    entry->flags |= 2;
    work->state = 0;
    work->type = type;
    work->start = false;
    work->loaded = false;
    work->ending = false;
    work->x = x;
    work->y = y;
    return entry;
}

BOOL fn_800AC1E0(EffEntry * entry)
{
    LevelupWork * work = (LevelupWork *) entry->userWork;
    if (work->state == 1)
    {
        work->state++;
        return true;
    }
    return false;
}

void fn_800AC208(EffEntry * entry)
{
    LevelupWork * work = (LevelupWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->ending = true;
    }
    switch (work->state)
    {
        case 0:
            if (fn_80060B40("effdata_sub_levelup"))
            {
                work->animIds[0] = fn_8005FB4C("Level_Up", "A1");
                work->animIds[1] = fn_8005FB4C("Level_Up", "A2");
                work->frame = 0;
                work->duration = (s32) fn_8005FD6C((u32) work->animIds[0]);
                if (work->duration < (s32) fn_8005FD6C((u32) work->animIds[1]))
                    work->duration = (s32) fn_8005FD6C((u32) work->animIds[1]);
                work->flashAnimId = fn_8005FB4C("Level_Up", "C");
                work->flashDuration = (s32) fn_8005FD6C((u32) work->flashAnimId);
                work->particleAnimId = fn_8005FB4C("Level_Up", "D");
                work->particleLifetime = 120;
                for (s32 i = 0; i < 3; i++)
                    work->flashes[i].active = false;
                for (s32 i = 0; i < 60; i++)
                    work->particles[i].active = false;
                work->timer = irand(30);
                work->state++;
                work->loaded = true;
            }
            else if (work->ending)
            {
                work->state++;
            }
            break;
        case 1:
            if (work->ending)
                work->state++;
            else if (work->start)
                work->state++;
            break;
        case 2:
            if (work->ending)
            {
                work->animIds[0] = fn_8005FB4C("Level_Up", "B1");
                work->animIds[1] = fn_8005FB4C("Level_Up", "B2");
                work->frame = 0;
                work->duration = (s32) fn_8005FD6C((u32) work->animIds[0]);
                if (work->duration < (s32) fn_8005FD6C((u32) work->animIds[1]))
                    work->duration = (s32) fn_8005FD6C((u32) work->animIds[1]);
                work->state++;
            }
            else if (--work->timer <= 0)
            {
                bool found = false;
                f32 x, y;
                s32 i;
                for (i = 0; i < 3; i++)
                {
                    if (!work->flashes[i].active)
                    {
                        x = frand(486.4f) - 243.2f;
                        y = frand(384.0f) - 192.0f;
                        found = true;
                        break;
                    }
                }
                if (found)
                {
                    work->flashes[i].active = true;
                    work->flashes[i].x = x;
                    work->flashes[i].y = y;
                    work->flashes[i].frame = 0;
                    // Four particles for each flash
                    s32 remaining = 4;
                    for (i = 0; i < 60; i++)
                    {
                        if (!work->particles[i].active)
                        {
                            work->particles[i].active = true;
                            work->particles[i].x = x;
                            work->particles[i].y = y;
                            work->particles[i].rotationX = (s16) irand(360);
                            work->particles[i].rotationY = (s16) irand(360);
                            work->particles[i].rotationZ = (s16) irand(360);
                            work->particles[i].speedX = frand(10.0f) - 5.0f;
                            work->particles[i].speedY = frand(10.0f) - 5.0f;
                            work->particles[i].rotSpeedX = (s16) (frand(20.0f) - 10.0f);
                            work->particles[i].rotSpeedY = (s16) (frand(20.0f) - 10.0f);
                            work->particles[i].rotSpeedZ = (s16) (frand(20.0f) - 10.0f);
                            work->particles[i].age = 0;
                            work->particles[i].alpha = 255;
                            if (--remaining <= 0)
                                break;
                        }
                    }
                    work->timer = irand(5) + 5;
                }
            }
            break;
        case 3:
            if (work->frame > work->duration)
            {
                fn_80060B40(NULL);
                effDelete(entry);
                return;
            }
            break;
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (work->flashes[i].active)
        {
            if (work->flashes[i].frame > work->flashDuration)
                work->flashes[i].active = false;
            else
                work->flashes[i].frame++;
        }
    }
    for (s32 i = 0; i < 60; i++)
    {
        if (work->particles[i].active)
        {
            if (work->particles[i].age > work->particleLifetime)
            {
                work->particles[i].active = false;
            }
            else
            {
                work->particles[i].x += work->particles[i].speedX;
                work->particles[i].y += work->particles[i].speedY;
                work->particles[i].speedX *= 0.99f;
                work->particles[i].speedY *= 0.99f;
                work->particles[i].speedY -= 0.04f;
                work->particles[i].rotationX =
                    (s16) (work->particles[i].rotationX + work->particles[i].rotSpeedX);
                work->particles[i].rotationY =
                    (s16) (work->particles[i].rotationY + work->particles[i].rotSpeedY);
                work->particles[i].rotationZ =
                    (s16) (work->particles[i].rotationZ + work->particles[i].rotSpeedZ);
                // Fades out at the end
                if (work->particleLifetime - work->particles[i].age < 32)
                    work->particles[i].alpha =
                        (u8) (8 * (work->particleLifetime - work->particles[i].age));
                work->particles[i].age++;
            }
        }
    }
    if (work->loaded)
    {
        work->frame++;
        dispEntry(CAM_ID_2D, 4, 800.0f, fn_800AC890, entry);
    }
}

void fn_800AC890(s32 cameraId, void * param)
{
    s32 i;
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    LevelupWork * work = (LevelupWork *) entry->userWork;
    if (fn_80060B40("effdata_sub_levelup"))
    {
        Mtx34 mtx, scale, temp, result;
        PSMTXTrans(mtx, work->x, work->y, 0.0f);
        PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
        PSMTXConcat(mtx, scale, mtx);
        fn_8005FB30(true, 0.0f, 0.02f * -(f32) work->frame);
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        fn_8005FB30(false, 0.0f, 0.0f);
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));

        for (i = 0; i < 3; i++)
        {
            if (work->flashes[i].active)
            {
                PSMTXTrans(mtx, work->flashes[i].x, work->flashes[i].y, 0.0f);
                PSMTXConcat(mtx, scale, temp);
                fn_8005F714(work->flashAnimId, temp, (f32) (work->flashes[i].frame - 1));
            }
        }
        for (i = 0; i < 60; i++)
        {
            if (work->particles[i].active)
            {
                PSMTXTrans(mtx, work->particles[i].x, work->particles[i].y, 0.0f);
                PSMTXConcat(mtx, scale, result);
                PSMTXRotRad(DEG_TO_RAD(work->particles[i].rotationZ), temp, 'z');
                PSMTXConcat(result, temp, result);
                PSMTXRotRad(DEG_TO_RAD(work->particles[i].rotationY), temp, 'y');
                PSMTXConcat(result, temp, result);
                PSMTXRotRad(DEG_TO_RAD(work->particles[i].rotationX), temp, 'x');
                PSMTXConcat(result, temp, result);
                GXColor color = {palette[i & 7].r, palette[i & 7].g, palette[i & 7].b,
                                 work->particles[i].alpha};
                fn_8005F998(color);
                fn_8005F714(work->particleAnimId, result, 0.0f);
            }
        }
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
}

}
