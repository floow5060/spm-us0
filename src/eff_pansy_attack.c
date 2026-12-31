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
/* 0x28 */ s32 animIdA;
/* 0x2C */ s32 frameA;
/* 0x30 */ s32 durationA; // in frames
/* 0x34 */ bool showB;
/* 0x38 */ s32 animIdB;
/* 0x3C */ s32 frameB;
/* 0x40 */ s32 durationB;
/* 0x44 */ bool showC;
/* 0x48 */ s32 animIdC;
/* 0x4C */ s32 frameC;
/* 0x50 */ s32 durationC;
/* 0x54 */ EffTargetUnion target;
} PansyAttackWork;
SIZE_ASSERT(PansyAttackWork, 0x70)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
EffEntry * fn_800AF728(s32 type, f32 x, f32 y, f32 z);
void fn_800AF888(EffEntry * entry, s32 evtId, const char * name);
void fn_800AF894(EffEntry * entry, s32 mode);
void fn_800AF8A4(EffEntry * entry);
void fn_800AFA8C(s32 cameraId, void * param);

static const char * names[] = {"B1", "B2", "B3", "B4"};

EffEntry * fn_800AF728(s32 type, f32 x, f32 y, f32 z)
{
    (void) type; // The Dayzee projectile passes zero here.
    EffEntry * entry = fn_800615C4();
    entry->effName = "pansy_attack";
    PansyAttackWork * work = (PansyAttackWork *) __memAlloc(HEAP_EFFECT, sizeof(PansyAttackWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AF8A4;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleY = 0.0f;
    work->state = 0;

    work->showA = true;
    work->animIdA = fn_8005FB4C("pansy_attack", "A");
    work->frameA = 0;
    work->durationA = (s32) fn_8005FD6C((u32) work->animIdA);

    work->showB = false;
    work->animIdB = fn_8005FB4C("pansy_attack", names[irand(3)]);
    work->frameB = 0;
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);

    work->showC = false;
    work->animIdC = fn_8005FB4C("pansy_attack", "C");
    work->frameC = 0;
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdC);

    fn_80063080(&work->target);
    return entry;
}

void fn_800AF888(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((PansyAttackWork *) entry->userWork)->target, evtId, name);
}

void fn_800AF894(EffEntry * entry, s32 mode)
{
    ((PansyAttackWork *) entry->userWork)->endMode = mode + 1;
}

void fn_800AF8A4(EffEntry * entry)
{
    PansyAttackWork * work = (PansyAttackWork *) entry->userWork;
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
                work->scale -= 1.0f / 60.0f;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800AFA8C, entry);
}

void fn_800AFA8C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    PansyAttackWork * work = (PansyAttackWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    if (work->showA)
        fn_8005F714(work->animIdA, mtx, (f32) (work->frameA - 1));
    if (work->showB)
        fn_8005F714(work->animIdB, mtx, (f32) (work->frameB - 1));
    if (work->showC)
        fn_8005F714(work->animIdC, mtx, (f32) (work->frameC - 1));
}

}
