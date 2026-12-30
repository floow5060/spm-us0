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
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 scale;
/* 0x18 */ s32 animIds[2];
/* 0x20 */ s32 frame;
/* 0x24 */ s32 duration; // in frames
/* 0x28 */ Vec3 angles[2]; // of the first animation, in degrees
/* 0x40 */ f32 angleY; // of the second animation, in degrees
} DmenExplosionWork;
SIZE_ASSERT(DmenExplosionWork, 0x44)

EffEntry * fn_8009FB1C(f32 x, f32 y, f32 z, f32 scale);
void fn_8009FCC8(EffEntry * entry);
void fn_8009FD74(s32 cameraId, void * param);

EffEntry * fn_8009FB1C(f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_explosion";
    DmenExplosionWork * work =
        (DmenExplosionWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenExplosionWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009FCC8;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("dmen_explosion", "A");
    work->animIds[1] = fn_8005FB4C("dmen_explosion", "B");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale.x = work->scale.y = work->scale.z = scale;
    work->angles[0].x = frand(360.0f);
    work->angles[0].y = frand(360.0f);
    work->angles[0].z = frand(360.0f);
    work->angles[1].x = frand(360.0f);
    work->angles[1].y = frand(360.0f);
    if (irand(1))
        work->angles[1].x *= -1.0f;
    if (irand(1))
        work->angles[1].y *= -1.0f;
    work->angles[1].z = frand(360.0f);
    work->angleY = frand(360.0f);
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    return entry;
}

void fn_8009FCC8(EffEntry * entry)
{
    DmenExplosionWork * work = (DmenExplosionWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009FD74, entry);
}

void fn_8009FD74(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    DmenExplosionWork * work = (DmenExplosionWork *) entry->userWork;
    Mtx34 mtx, move, part;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale.x, work->scale.y, work->scale.z);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, part);
    fn_8005F714(work->animIds[1], part, (f32) (work->frame - 1));
    for (s32 i = 0; i < 2; i++)
    {
        PSMTXRotRad(DEG_TO_RAD(work->angles[i].z), move, 'z');
        PSMTXConcat(mtx, move, part);
        PSMTXRotRad(DEG_TO_RAD(work->angles[i].x), move, 'x');
        PSMTXConcat(part, move, part);
        PSMTXRotRad(DEG_TO_RAD(work->angles[i].y), move, 'y');
        PSMTXConcat(part, move, part);
        fn_8005F714(work->animIds[0], part, (f32) (work->frame - 1));
    }
}

}
