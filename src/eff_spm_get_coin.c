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
/* 0x00 */ bool active;
/* 0x04 */ s32 frame; // nonpositive during the initial delay
/* 0x08 */ f32 x; // relative to the effect
/* 0x0C */ f32 y;
/* 0x10 */ u8 unknown_0x10[4];
} SpmGetCoinPart;
SIZE_ASSERT(SpmGetCoinPart, 0x14)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ GXColor color; // not used by the other functions
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 scale;
/* 0x18 */ s32 animId;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ SpmGetCoinPart parts[4];
} SpmGetCoinWork;
SIZE_ASSERT(SpmGetCoinWork, 0x70)

EffEntry * fn_800A0B3C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A0D00(EffEntry * entry);
void fn_800A0E68(s32 cameraId, void * param);

EffEntry * fn_800A0B3C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_get_coin";
    SpmGetCoinWork * work = (SpmGetCoinWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmGetCoinWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A0D00;
    entry->flags |= 2;
    work->type = type;
    if (type == 0)
        work->color = (GXColor) {255, 239, 63, 255};
    else
        work->color = (GXColor) {255, 175, 175, 255};
    work->animId = fn_8005FB4C("get_coin", NULL);
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animId | 0xffff);
    for (s32 i = 0; i < 4; i++)
    {
        work->parts[i].active = true;
        work->parts[i].frame = -i * 10;
        work->parts[i].x = frand(10.0f) - 5.0f;
        work->parts[i].y = frand(10.0f) - 5.0f;
    }
    return entry;
}

void fn_800A0D00(EffEntry * entry)
{
    SpmGetCoinWork * work = (SpmGetCoinWork *) entry->userWork;
    s32 count = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < 4; i++)
    {
        if (work->parts[i].active)
        {
            if (work->parts[i].frame > work->duration)
            {
                work->parts[i].active = false;
            }
            else
            {
                work->parts[i].frame++;
                count++;
            }
        }
    }
    if (count == 0)
    {
        effDelete(entry);
        return;
    }
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A0E68, entry);
}

void fn_800A0E68(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmGetCoinWork * work = (SpmGetCoinWork *) entry->userWork;
    Mtx34 mtx, move, part, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    for (s32 i = 0; i < 4; i++)
    {
        if (work->parts[i].active && work->parts[i].frame > 0)
        {
            PSMTXTrans(move, work->parts[i].x, work->parts[i].y, 0.0f);
            PSMTXConcat(mtx, move, part);
            PSMTXConcat(part, move, part); // the same translation again
            fn_8005F714(work->animId, part, (f32) (work->parts[i].frame - 1));
        }
    }
}

}
