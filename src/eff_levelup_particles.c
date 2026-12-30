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
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 alpha;
/* 0x02 */ s8 rotSpeedX;
/* 0x03 */ s8 rotSpeedY;
/* 0x04 */ s8 rotSpeedZ;
/* 0x05 */ u8 padding_0x05;
/* 0x06 */ s16 age; // in frames
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 speedX;
/* 0x18 */ f32 speedY;
/* 0x1C */ s16 rotationX; // in degrees
/* 0x1E */ s16 rotationY;
/* 0x20 */ s16 rotationZ;
/* 0x22 */ u8 padding_0x22[0x24 - 0x22];
} SpmLevelupParticle;
SIZE_ASSERT(SpmLevelupParticle, 0x24)

typedef struct
{
/* 0x00 */ s32 type; // 0 is a stream, all others a burst
/* 0x04 */ s32 frame;
/* 0x08 */ s32 duration; // in frames
/* 0x0C */ bool deleting; // no new particles
/* 0x0D */ u8 padding_0x0d[0x10 - 0xd];
/* 0x10 */ Vec3 position;
/* 0x1C */ s32 timer; // until the next particle
/* 0x20 */ s32 animId;
/* 0x24 */ s16 lifetime; // of a particle
/* 0x26 */ s16 count;
/* 0x28 */ SpmLevelupParticle particles[];
} SpmLevelupWork;
SIZE_ASSERT(SpmLevelupWork, 0x28)

void fn_8005F998(GXColor color);
void fn_800B45EC(EffEntry * entry);
EffEntry * fn_800B4468(s32 type, s32 duration, f32 x, f32 y, f32 z);
void fn_800B49E4(s32 cameraId, void * param);

static GXColor palette[] = {
    {0xff, 0x00, 0x00, 0xff}, {0xff, 0x80, 0x00, 0xff}, {0xff, 0xff, 0x00, 0xff},
    {0x00, 0xff, 0x00, 0xff}, {0x00, 0xff, 0xff, 0xff}, {0x00, 0x00, 0xff, 0xff},
    {0xff, 0x00, 0xff, 0xff}, {0x80, 0xff, 0x00, 0xff},
};

EffEntry * fn_800B4468(s32 type, s32 duration, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_levelup";
    SpmLevelupWork * work = (SpmLevelupWork *) __memAlloc(
        HEAP_EFFECT, type == 0 ? sizeof(SpmLevelupWork) + 256 * sizeof(SpmLevelupParticle)
                               : sizeof(SpmLevelupWork) + 16 * sizeof(SpmLevelupParticle));
    entry->userWork = work;
    entry->mainFunc = fn_800B45EC;
    entry->flags |= 2;
    work->type = type;
    work->deleting = false;
    work->position = (Vec3) {x, y, z};
    work->duration = duration;
    work->frame = 0;
    work->animId = fn_8005FB4C("explosion", "D");
    work->count = (s16) (type == 0 ? 256 : 16);
    for (s32 i = 0; i < work->count; i++)
        work->particles[i].active = false;
    work->timer = 0;
    if (work->type == 0)
        work->lifetime = 240;
    else
        work->lifetime = 120;
    return entry;
}

// NOT_DECOMPILED fn_800B45EC

void fn_800B49E4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmLevelupWork * work = (SpmLevelupWork *) entry->userWork;
    Mtx34 mtx, move, result;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    for (s32 i = 0; i < work->count; i++)
    {
        if (work->particles[i].active)
        {
            PSMTXTrans(move, work->particles[i].position.x, work->particles[i].position.y,
                       work->particles[i].position.z);
            PSMTXConcat(mtx, move, result);
            PSMTXRotRad(DEG_TO_RAD(work->particles[i].rotationZ), move, 'z');
            PSMTXConcat(result, move, result);
            PSMTXRotRad(DEG_TO_RAD(work->particles[i].rotationY), move, 'y');
            PSMTXConcat(result, move, result);
            PSMTXRotRad(DEG_TO_RAD(work->particles[i].rotationX), move, 'x');
            PSMTXConcat(result, move, result);
            GXColor color = {palette[i & 7].r, palette[i & 7].g, palette[i & 7].b,
                             work->particles[i].alpha};
            fn_8005F998(color);
            fn_8005F714(work->animId, result, 0.0f);
        }
    }
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}
