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
/* 0x00 */ Vec2 position; // relative to the effect
/* 0x08 */ Vec2 velocity;
/* 0x10 */ s16 frame; // nonpositive during the initial delay
/* 0x12 */ bool active;
/* 0x14 */ f32 alpha; // based on height
} MapShipwaterDrop;
SIZE_ASSERT(MapShipwaterDrop, 0x18)

typedef struct
{
/* 0x00 */ s32 frame; // current animation frame
/* 0x04 */ s32 durations[3]; // in frames, indexed by state
/* 0x10 */ s32 state; // 0 start, 1 loop, 2 end
/* 0x14 */ Vec3 position;
/* 0x20 */ s32 animIds[3]; // indexed by state
/* 0x2C */ s32 deleting;
/* 0x30 */ bool flip;
/* 0x31 */ bool visible;
/* 0x34 */ s32 dropAnimId;
/* 0x38 */ s16 dropDuration; // in frames
/* 0x3C */ MapShipwaterDrop drops[4];
} MapShipwaterWork;
SIZE_ASSERT(MapShipwaterWork, 0x9c)

void fn_8005F998(GXColor color);
EffEntry * fn_8009F40C(s32 param_1, bool flip, f32 x, f32 y, f32 z);
void fn_8009F5D8(EffEntry * entry, bool flip, bool visible, f32 x, f32 y, f32 z);
void fn_8009F5F4(EffEntry * entry);
void fn_8009F910(s32 cameraId, void * param);

static inline void resetDrop(MapShipwaterDrop * drop, s32 index)
{
    drop->position.x = -14.0f - frand(8.0f);
    drop->position.y = 0.0f;
    drop->frame = (s16) (-index * 6 - irand(4));
    drop->velocity.x = -frand(1.0f) - 0.3f;
    drop->velocity.y = 0.8f + frand(1.2f);
}

EffEntry * fn_8009F40C(s32 param_1, bool flip, f32 x, f32 y, f32 z)
{
    (void) param_1;
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_shipwater";
    MapShipwaterWork * work = (MapShipwaterWork *) __memAlloc(HEAP_EFFECT, sizeof(MapShipwaterWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009F5F4;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("map_shipwater", "A1");
    work->animIds[1] = fn_8005FB4C("map_shipwater", "A2");
    work->animIds[2] = fn_8005FB4C("map_shipwater", "A3");
    work->state = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->flip = flip;
    work->frame = 0;
    work->durations[0] = (s32) fn_8005FD6C((u32) work->animIds[0]);
    work->durations[1] = (s32) fn_8005FD6C((u32) work->animIds[1]);
    work->durations[2] = (s32) fn_8005FD6C((u32) work->animIds[2]);
    work->deleting = false;
    work->visible = true;
    work->dropAnimId = fn_8005FB4C("map_shipwater", "B");
    work->dropDuration = (s16) fn_8005FD6C((u32) work->dropAnimId);
    for (s32 i = 0; i < 4; i++)
    {
        work->drops[i].active = true;
        resetDrop(&work->drops[i], i);
    }
    return entry;
}

void fn_8009F5D8(EffEntry * entry, bool flip, bool visible, f32 x, f32 y, f32 z)
{
    MapShipwaterWork * work = (MapShipwaterWork *) entry->userWork;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->flip = flip;
    work->visible = visible;
}

void fn_8009F5F4(EffEntry * entry)
{
    MapShipwaterWork * work = (MapShipwaterWork *) entry->userWork;
    s32 i;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->deleting = true;
    }
    switch (work->state)
    {
        case 0:
            if (work->frame > work->durations[0])
            {
                work->frame = 0;
                work->state++;
            }
            break;
        case 1:
            if (work->frame > work->durations[1])
            {
                work->frame = 0;
                if (work->deleting)
                    work->state++;
            }
            break;
        case 2:
        {
            // Waits for the last drop
            s32 count = 0;
            for (i = 0; i < 4; i++)
            {
                if (work->drops[i].active)
                    count++;
            }
            if (work->frame > work->durations[2] && count == 0)
            {
                effDelete(entry);
                return;
            }
            break;
        }
    }
    work->frame++;

    for (i = 0; i < 4; i++)
    {
        if (work->drops[i].velocity.y < 0.0f && work->drops[i].position.y <= 0.0f)
        {
            if (work->state == 0 || work->state == 1)
            {
                resetDrop(&work->drops[i], 0);
            }
            else
            {
                work->drops[i].active = false;
            }
        }
        work->drops[i].frame++;
        work->drops[i].alpha = 0.2f * work->drops[i].position.y;
        if (work->drops[i].alpha < 0.0f)
            work->drops[i].alpha = 0.0f;
        else if (work->drops[i].alpha > 1.0f)
            work->drops[i].alpha = 1.0f;
        if (work->drops[i].frame > 0)
        {
            work->drops[i].position.x += work->drops[i].velocity.x;
            work->drops[i].position.y += work->drops[i].velocity.y;
            work->drops[i].velocity.y -= 0.05f;
        }
    }

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009F910, entry);
}

void fn_8009F910(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapShipwaterWork * work = (MapShipwaterWork *) entry->userWork;
    if (work->visible)
    {
        Mtx34 mtx, move, rotation;
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXConcat(mtx, rotation, mtx);
        if (work->flip)
        {
            PSMTXScale(move, -1.0f, 1.0f, -1.0f);
            PSMTXConcat(mtx, move, mtx);
        }
        fn_8005F714(work->animIds[work->state], mtx, (f32) (work->frame - 1));
        for (s32 i = 0; i < 4; i++)
        {
            if (work->drops[i].frame > 0 && work->drops[i].active)
            {
                PSMTXTrans(move, work->drops[i].position.x, work->drops[i].position.y, 3.0f);
                PSMTXConcat(mtx, move, move);
                fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->drops[i].alpha)});
                fn_8005F714(work->dropAnimId, move, (f32) (work->drops[i].frame - 1));
            }
        }
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
}

}
