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
/* 0x04 */ s32 frame;
/* 0x08 */ f32 x; // relative to the effect
/* 0x0C */ f32 y;
/* 0x10 */ u8 unknown_0x10[4];
} DotKirakiraPart;
SIZE_ASSERT(DotKirakiraPart, 0x14)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale; // not used by the other functions
/* 0x14 */ s32 animId;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ DotKirakiraPart parts[1];
} DotKirakiraWork;
SIZE_ASSERT(DotKirakiraWork, 0x30)

EffEntry * fn_800AB884(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800AB9C0(EffEntry * entry);
void fn_800ABA98(s32 cameraId, void * param);

EffEntry * fn_800AB884(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dot_kirakira";
    DotKirakiraWork * work = (DotKirakiraWork *) __memAlloc(HEAP_EFFECT, sizeof(DotKirakiraWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AB9C0;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("dot_kirakira", "A");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    for (s32 i = 0; i < 1; i++)
    {
        work->parts[i].active = true;
        work->parts[i].frame = -i * 10;
        work->parts[i].x = frand(10.0f) - 5.0f;
        work->parts[i].y = frand(10.0f) - 5.0f;
    }
    return entry;
}

void fn_800AB9C0(EffEntry * entry)
{
    DotKirakiraWork * work = (DotKirakiraWork *) entry->userWork;
    s32 count = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < 1; i++)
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800ABA98, entry);
}

void fn_800ABA98(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    DotKirakiraWork * work = (DotKirakiraWork *) entry->userWork;
    Mtx34 mtx, move, part;
    PSMTXTrans(mtx, work->position.x, work->position.y, 50.0f + work->position.z);
    for (s32 i = 0; i < 1; i++)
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
