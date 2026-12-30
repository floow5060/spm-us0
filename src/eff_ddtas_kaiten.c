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
/* 0x00 */ s32 frame; // of the current state
/* 0x04 */ s32 durations[3]; // in frames, by the state
/* 0x10 */ s32 state; // 0 start, 1 loop, 2 end
/* 0x14 */ Vec3 position;
/* 0x20 */ s32 animIdsA[3]; // by the state, like the next one
/* 0x2C */ s32 animIdsB[3];
/* 0x38 */ s32 deleting;
/* 0x3C */ f32 angles[2]; // in degrees
/* 0x44 */ EffTargetUnion target;
/* 0x60 */ f32 scale;
} DdtasKaitenWork;
SIZE_ASSERT(DdtasKaitenWork, 0x64)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
EffEntry * fn_80099AD0(f32 x, f32 y, f32 z);
void fn_80099C44(EffEntry * entry, s32 evtId, const char * name);
void fn_80099C50(EffEntry * entry);
void fn_80099DF8(EffEntry * entry, f32 scale);
void fn_80099E04(s32 cameraId, void * param);

EffEntry * fn_80099AD0(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "ddtas_kaiten";
    DdtasKaitenWork * work = (DdtasKaitenWork *) __memAlloc(HEAP_EFFECT, sizeof(DdtasKaitenWork));
    entry->userWork = work;
    entry->mainFunc = fn_80099C50;
    entry->flags |= 2;
    work->animIdsA[0] = fn_8005FB4C("ddtas_kaiten", "A1");
    work->animIdsA[1] = fn_8005FB4C("ddtas_kaiten", "A2");
    work->animIdsA[2] = fn_8005FB4C("ddtas_kaiten", "A3");
    work->animIdsB[0] = fn_8005FB4C("ddtas_kaiten", "B1");
    work->animIdsB[1] = fn_8005FB4C("ddtas_kaiten", "B2");
    work->animIdsB[2] = fn_8005FB4C("ddtas_kaiten", "B3");
    work->state = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angles[0] = 0.0f;
    work->angles[1] = 180.0f;
    work->frame = 0;
    work->durations[0] = (s32) fn_8005FD6C((u32) work->animIdsA[0]);
    work->durations[1] = (s32) fn_8005FD6C((u32) work->animIdsA[1]);
    work->durations[2] = (s32) fn_8005FD6C((u32) work->animIdsA[2]);
    work->deleting = false;
    fn_80063080(&work->target);
    work->scale = 1.0f;
    return entry;
}

void fn_80099C44(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((DdtasKaitenWork *) entry->userWork)->target, evtId, name);
}

void fn_80099C50(EffEntry * entry)
{
    DdtasKaitenWork * work = (DdtasKaitenWork *) entry->userWork;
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
            if (work->frame > work->durations[2])
            {
                effDelete(entry);
                return;
            }
            break;
    }
    work->angles[0] += 9.0f;
    work->angles[1] += 9.0f;
    work->frame++;

    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80099E04, entry);
}

void fn_80099DF8(EffEntry * entry, f32 scale)
{
    ((DdtasKaitenWork *) entry->userWork)->scale = scale;
}

void fn_80099E04(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    DdtasKaitenWork * work = (DdtasKaitenWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angles[0]), move, 'y');
    PSMTXConcat(mtx, move, move);
    fn_8005F714(work->animIdsA[work->state], move, (f32) (work->frame - 1));
    PSMTXRotRad(DEG_TO_RAD(work->angles[1]), move, 'y');
    PSMTXConcat(mtx, move, move);
    fn_8005F714(work->animIdsB[work->state], move, (f32) (work->frame - 1));
}

}
