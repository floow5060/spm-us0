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
/* 0x00 */ Vec3 position; // relative to the effect
/* 0x0C */ Vec3 velocity;
/* 0x18 */ s32 frame; // nonpositive during the initial delay
/* 0x1C */ bool active;
} MapWhirlPart;
SIZE_ASSERT(MapWhirlPart, 0x20)

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 frame;
/* 0x10 */ s32 duration; // in frames
/* 0x14 */ s32 animId;
/* 0x18 */ s32 partAnimId;
/* 0x1C */ s32 partDuration; // in frames
/* 0x20 */ MapWhirlPart parts[4];
} MapWhirlWork;
SIZE_ASSERT(MapWhirlWork, 0xa0)

EffEntry * fn_8009FF1C(f32 x, f32 y, f32 z);
void fn_800A0104(EffEntry * entry);
void fn_800A035C(s32 cameraId, void * param);

static inline void resetPart(MapWhirlPart * part, s32 index)
{
    f32 angle, radius;
    angle = frand(360.0f);
    radius = 100.0f + frand(50.0f);
    f32 sine, cosine;
    sincosf(angle, &sine, &cosine);
    part->position.x = radius * sine;
    part->position.y = 130.0f + frand(20.0f);
    part->position.z = radius * cosine;
    part->frame = -index * 6 - irand(4);
    part->velocity.x = 3.0f * -sine;
    part->velocity.y = -1.0f;
    part->velocity.z = 3.0f * -cosine;
}

EffEntry * fn_8009FF1C(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_whirl";
    MapWhirlWork * work = (MapWhirlWork *) __memAlloc(HEAP_EFFECT, sizeof(MapWhirlWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A0104;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->animId = fn_8005FB4C("map_whirl", "A");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->partAnimId = fn_8005FB4C("map_whirl", "B");
    work->partDuration = (s32) fn_8005FD6C((u32) work->partAnimId);
    for (s32 i = 0; i < 4; i++)
    {
        work->parts[i].active = true;
        resetPart(&work->parts[i], i);
    }
    return entry;
}

void fn_800A0104(EffEntry * entry)
{
    MapWhirlWork * work = (MapWhirlWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    work->frame++;
    for (s32 i = 0; i < 4; i++)
    {
        if (work->parts[i].frame > work->partDuration)
        {
            resetPart(&work->parts[i], 0);
        }
        if (++work->parts[i].frame > 0)
        {
            work->parts[i].position.x += work->parts[i].velocity.x;
            work->parts[i].position.y += work->parts[i].velocity.y;
            work->parts[i].position.z += work->parts[i].velocity.z;
            work->parts[i].velocity.x *= 0.98f;
            work->parts[i].velocity.y *= 1.04f;
            work->parts[i].velocity.z *= 0.98f;
        }
    }
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A035C, entry);
}

void fn_800A035C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapWhirlWork * work = (MapWhirlWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    // Only the parts turn to the camera
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    for (s32 i = 0; i < 4; i++)
    {
        if (work->parts[i].frame > 0 && work->parts[i].active)
        {
            PSMTXTrans(move, work->parts[i].position.x, work->parts[i].position.y,
                       work->parts[i].position.z);
            PSMTXConcat(mtx, move, move);
            PSMTXConcat(move, rotation, move);
            fn_8005F714(work->partAnimId, move, (f32) (work->parts[i].frame - 1));
        }
    }
}

}
