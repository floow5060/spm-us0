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
/* 0x0C */ f32 scale;
/* 0x10 */ f32 angleY; // of the target, in degrees
/* 0x14 */ s32 state; // 0 start, 1 loop, 2 end
/* 0x18 */ u8 unknown_0x18[0x20 - 0x18]; // not used by these functions
/* 0x20 */ s32 endMode; // 0 none, 1 with the last animation, 2 shrinks
/* 0x24 */ bool showA;
/* 0x28 */ s32 animIdsA[2];
/* 0x30 */ s32 frameA;
/* 0x34 */ s32 durationA; // the longer one, in frames
/* 0x38 */ bool showB;
/* 0x3C */ s32 animIdB;
/* 0x40 */ s32 frameB;
/* 0x44 */ s32 durationB;
/* 0x48 */ bool showC;
/* 0x4C */ s32 animIdC;
/* 0x50 */ s32 frameC;
/* 0x54 */ s32 durationC;
/* 0x58 */ EffTargetUnion target;
} KamekMagicWork;
SIZE_ASSERT(KamekMagicWork, 0x74)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
EffEntry * fn_800AA1A0(f32 x, f32 y, f32 z);
void fn_800AA328(EffEntry * entry, s32 evtId, const char * name);
void fn_800AA334(EffEntry * entry, s32 mode);
void fn_800AA344(EffEntry * entry);
void fn_800AA52C(s32 cameraId, void * param);

EffEntry * fn_800AA1A0(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "kamek_magic";
    KamekMagicWork * work = (KamekMagicWork *) __memAlloc(HEAP_EFFECT, sizeof(KamekMagicWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AA344;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleY = 0.0f;
    work->state = 0;

    work->showA = true;
    work->animIdsA[0] = fn_8005FB4C("kamek_magic", "A1");
    work->animIdsA[1] = fn_8005FB4C("kamek_magic", "A2");
    work->frameA = 0;
    work->durationA = (s32) fn_8005FD6C((u32) work->animIdsA[0]);
    if (work->durationA < (s32) fn_8005FD6C((u32) work->animIdsA[1]))
        work->durationA = (s32) fn_8005FD6C((u32) work->animIdsA[1]);

    work->showB = false;
    work->animIdB = fn_8005FB4C("kamek_magic", "B");
    work->frameB = 0;
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);

    work->showC = false;
    work->animIdC = fn_8005FB4C("kamek_magic", "C");
    work->frameC = 0;
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdC);

    fn_80063080(&work->target);
    return entry;
}

void fn_800AA328(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((KamekMagicWork *) entry->userWork)->target, evtId, name);
}

void fn_800AA334(EffEntry * entry, s32 mode)
{
    ((KamekMagicWork *) entry->userWork)->endMode = mode + 1;
}

void fn_800AA344(EffEntry * entry)
{
    KamekMagicWork * work = (KamekMagicWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->endMode = 1;
    }
    switch (work->state)
    {
        case 0:
            if (work->frameA > work->durationA)
            {
                work->state++;
                work->showA = false;
                work->showB = true;
            }
            break;
        case 1:
            if (work->endMode == 1)
            {
                work->state = 2;
                work->showB = false;
                work->showC = true;
            }
            else if (work->endMode == 2)
            {
                work->scale -= 1.0f / 120.0f;
                if (work->scale < 0.0f)
                {
                    effDelete(entry);
                    return;
                }
            }
            break;
        case 2:
            if (work->frameC > work->durationC)
            {
                effDelete(entry);
                return;
            }
            break;
    }
    if (work->showA)
        work->frameA++;
    if (work->showB)
        work->frameB++;
    if (work->showC)
        work->frameC++;

    f32 scaleX, scaleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &angleZ, 0.0f, 0.5f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800AA52C, entry);
}

void fn_800AA52C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    KamekMagicWork * work = (KamekMagicWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    if (work->showA)
    {
        fn_8005F714(work->animIdsA[0], mtx, (f32) (work->frameA - 1));
        fn_8005F714(work->animIdsA[1], mtx, (f32) (work->frameA - 1));
    }
    if (work->showB)
        fn_8005F714(work->animIdB, mtx, (f32) (work->frameB - 1));
    if (work->showC)
        fn_8005F714(work->animIdC, mtx, (f32) (work->frameC - 1));
}

}
