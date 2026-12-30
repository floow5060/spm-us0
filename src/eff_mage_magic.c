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
/* 0x14 */ s32 type; // selects the color
/* 0x18 */ s32 state; // 0 start, 1 loop, 2 end
/* 0x1C */ u8 unknown_0x1c[0x24 - 0x1c]; // not used by these functions
/* 0x24 */ s32 endMode; // 0 none, 1 with the last animation, 2 shrinks
/* 0x28 */ bool showA;
/* 0x2C */ s32 animIdA;
/* 0x30 */ s32 frameA;
/* 0x34 */ s32 durationA; // in frames
/* 0x38 */ bool showB;
/* 0x3C */ s32 animIdsB[2];
/* 0x44 */ s32 frameB;
/* 0x48 */ s32 durationB; // always 0
/* 0x4C */ bool showC;
/* 0x50 */ s32 animIdsC[2];
/* 0x58 */ s32 frameC;
/* 0x5C */ s32 durationC; // longer of the two C animations
/* 0x60 */ EffTargetUnion target;
} MageMagicWork;
SIZE_ASSERT(MageMagicWork, 0x7c)

void fn_8005F998(GXColor color);

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
EffEntry * fn_800B0484(s32 type, f32 x, f32 y, f32 z);
void fn_800B0608(EffEntry * entry, s32 evtId, const char * name);
void fn_800B0614(EffEntry * entry, s32 mode);
void fn_800B0624(EffEntry * entry);
void fn_800B080C(s32 cameraId, void * param);

static GXColor colors[4] = {
    {231, 0, 0, 255}, {255, 255, 0, 255}, {0, 255, 255, 255}, {0, 0, 0, 0}};

EffEntry * fn_800B0484(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mage_magic";
    MageMagicWork * work = (MageMagicWork *) __memAlloc(HEAP_EFFECT, sizeof(MageMagicWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B0624;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleY = 0.0f;
    work->state = 0;

    work->showA = true;
    work->animIdA = fn_8005FB4C("mage_magic", "A1");
    work->frameA = 0;
    work->durationA = (s32) fn_8005FD6C((u32) work->animIdA);

    work->showB = false;
    work->animIdsB[0] = fn_8005FB4C("mage_magic", "B1");
    work->animIdsB[1] = fn_8005FB4C("mage_magic", "B2");
    work->frameB = 0;
    work->durationB = 0;

    work->showC = false;
    work->animIdsC[0] = fn_8005FB4C("mage_magic", "C1");
    work->animIdsC[1] = fn_8005FB4C("mage_magic", "C2");
    work->frameC = 0;
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdsC[0]);
    if (work->durationC < (s32) fn_8005FD6C((u32) work->animIdsC[1]))
        work->durationC = (s32) fn_8005FD6C((u32) work->animIdsC[1]);

    fn_80063080(&work->target);
    return entry;
}

void fn_800B0608(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((MageMagicWork *) entry->userWork)->target, evtId, name);
}

void fn_800B0614(EffEntry * entry, s32 mode)
{
    ((MageMagicWork *) entry->userWork)->endMode = mode + 1;
}

void fn_800B0624(EffEntry * entry)
{
    MageMagicWork * work = (MageMagicWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B080C, entry);
}

void fn_800B080C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MageMagicWork * work = (MageMagicWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    // Only the first animation of each state is colored
    if (work->showA)
    {
        fn_8005F998(colors[work->type]);
        fn_8005F714(work->animIdA, mtx, (f32) (work->frameA - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
    if (work->showB)
    {
        fn_8005F998(colors[work->type]);
        fn_8005F714(work->animIdsB[0], mtx, (f32) (work->frameB - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
        fn_8005F714(work->animIdsB[1], mtx, (f32) (work->frameB - 1));
    }
    if (work->showC)
    {
        fn_8005F998(colors[work->type]);
        fn_8005F714(work->animIdsC[0], mtx, (f32) (work->frameC - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
        fn_8005F714(work->animIdsC[1], mtx, (f32) (work->frameC - 1));
    }
}

}
