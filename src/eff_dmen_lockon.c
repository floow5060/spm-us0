#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario_snd.h>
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
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 animId;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 looped; // the end of the animation was reached
/* 0x20 */ EffTargetUnion target;
/* 0x3C */ s32 sfxId; // -1 for none, compared as an unsigned handle
} DmenLockonWork;
SIZE_ASSERT(DmenLockonWork, 0x40)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
EffEntry * fn_80099F3C(s32 type, f32 x, f32 y, f32 z);
BOOL fn_8009A050(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_8009A07C(EffEntry * entry, s32 * state, f32 * x, f32 * y, f32 * z);
void fn_8009A0D4(EffEntry * entry);
void fn_8009A278(s32 cameraId, void * param);

EffEntry * fn_80099F3C(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_lockon";
    DmenLockonWork * work = (DmenLockonWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenLockonWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009A0D4;
    entry->flags |= 2;
    work->type = type;
    if (type == 0)
        work->animId = fn_8005FB4C("dmen_lockon-S", NULL);
    else
        work->animId = fn_8005FB4C("dmen_lockon-L", NULL);
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->looped = false;
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    work->sfxId = -1;
    return entry;
}

BOOL fn_8009A050(EffEntry * entry, f32 x, f32 y, f32 z)
{
    DmenLockonWork * work = (DmenLockonWork *) entry->userWork;
    if (work->frame < 60)
    {
        work->position.x = x;
        work->position.y = y;
        work->position.z = z;
        return true;
    }
    return false;
}

void fn_8009A07C(EffEntry * entry, s32 * state, f32 * x, f32 * y, f32 * z)
{
    DmenLockonWork * work = (DmenLockonWork *) entry->userWork;
    if (work->frame < 60)
        *state = 0;
    else if (work->looped)
        *state = 2;
    else
        *state = 1;
    *x = work->position.x;
    *y = work->position.y;
    *z = work->position.z;
}

void fn_8009A0D4(EffEntry * entry)
{
    DmenLockonWork * work = (DmenLockonWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        if (work->sfxId != 0xffffffff)
            spsndSFXOff(work->sfxId);
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        // Repeats the last 10 frames
        work->frame -= 10;
        work->looped = true;
    }
    work->frame++;

    f32 x, y, z, scaleX, scaleY, angleY, angleZ;
    if (fn_80061DA0(&work->target, 1, &x, &y, &z, NULL, &scaleX, &scaleY, NULL, &angleY, &angleZ,
                    0.0f, 0.5f))
        fn_8009A050(entry, x, y, z);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->type == 1 && work->sfxId == 0xffffffff && work->frame > 60)
    {
        Vec3 soundPos;
        soundPos.x = work->position.x;
        soundPos.y = work->position.y;
        soundPos.z = work->position.z;
        work->sfxId = spsndSFXOn_3D("SFX_BS_DMNL_S_JUMP_ROCKON2", &soundPos);
    }
    dispEntry(CAM_ID_7, 10, dispCalcZ(&pos), fn_8009A278, entry);
}

void fn_8009A278(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DmenLockonWork * work = (DmenLockonWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
