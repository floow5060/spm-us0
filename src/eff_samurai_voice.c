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

// One animation of the effect
typedef struct
{
/* 0x0 */ bool active;
/* 0x1 */ u8 padding_0x1[0x4 - 0x1];
/* 0x4 */ s32 animId;
/* 0x8 */ s32 frame;
/* 0xC */ s32 duration; // in frames
} SamuraiVoiceLayer;
SIZE_ASSERT(SamuraiVoiceLayer, 0x10)

typedef struct
{
/* 0x00 */ Vec3 initialPosition; // A stays here
/* 0x0C */ Vec3 position; // of the target
/* 0x18 */ f32 scale;
/* 0x1C */ f32 angleY; // of the target, in degrees
/* 0x20 */ s32 state; // 0 loop, 1 end
/* 0x24 */ s32 count; // of updates in state 0
/* 0x28 */ s32 endMode; // 0 none, 1 with the last animation, 2 shrinks
/* 0x2C */ SamuraiVoiceLayer layerA;
/* 0x3C */ SamuraiVoiceLayer layerB;
/* 0x4C */ SamuraiVoiceLayer layerC;
/* 0x5C */ EffTargetUnion target;
} SamuraiVoiceWork;
SIZE_ASSERT(SamuraiVoiceWork, 0x78)

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scale;
/* 0x10 */ f32 angleY; // in degrees
/* 0x14 */ s32 animId;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 frame;
} SamuraiVoiceSubWork;
SIZE_ASSERT(SamuraiVoiceSubWork, 0x20)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005FACC(bool enable);
EffEntry * fn_800B3A80(s32 type, f32 x, f32 y, f32 z);
void fn_800B3C5C(EffEntry * entry, s32 evtId, const char * name);
void fn_800B3C68(EffEntry * entry, s32 mode);
void fn_800B3C78(EffEntry * entry);
void fn_800B3F30(s32 cameraId, void * param);
void fn_800B40E8(EffEntry * entry);
void fn_800B419C(s32 cameraId, void * param);

static inline EffEntry * samuraiVoiceSubEntry(f32 x, f32 y, f32 z, f32 scale, f32 angleY)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "samurai_voice_sub1";
    SamuraiVoiceSubWork * work =
        (SamuraiVoiceSubWork *) __memAlloc(HEAP_EFFECT, sizeof(SamuraiVoiceSubWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B40E8;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->angleY = angleY;
    work->animId = fn_8005FB4C("samurai_voice", "D");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    return entry;
}

EffEntry * fn_800B3A80(s32 type, f32 x, f32 y, f32 z)
{
    if (type == 1)
        return samuraiVoiceSubEntry(x, y, z, 1.0f, 0.0f);

    EffEntry * entry = fn_800615C4();
    entry->effName = "samurai_voice";
    SamuraiVoiceWork * work =
        (SamuraiVoiceWork *) __memAlloc(HEAP_EFFECT, sizeof(SamuraiVoiceWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B3C78;
    entry->flags |= 2;
    work->initialPosition.x = x;
    work->initialPosition.y = y;
    work->initialPosition.z = z;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleY = 0.0f;
    work->state = 0;

    work->layerA.active = true;
    work->layerA.animId = fn_8005FB4C("samurai_voice", "A");
    work->layerA.frame = 0;
    work->layerA.duration = (s32) fn_8005FD6C((u32) work->layerA.animId);

    work->layerB.active = true;
    work->layerB.animId = fn_8005FB4C("samurai_voice", "B");
    work->layerB.frame = 0;
    work->layerB.duration = (s32) fn_8005FD6C((u32) work->layerB.animId);

    work->layerC.active = false;
    work->layerC.animId = fn_8005FB4C("samurai_voice", "C");
    work->layerC.frame = 0;
    work->layerC.duration = (s32) fn_8005FD6C((u32) work->layerC.animId);

    work->count = 0;
    fn_80063080(&work->target);
    return entry;
}

void fn_800B3C5C(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((SamuraiVoiceWork *) entry->userWork)->target, evtId, name);
}

void fn_800B3C68(EffEntry * entry, s32 mode)
{
    ((SamuraiVoiceWork *) entry->userWork)->endMode = mode + 1;
}

void fn_800B3C78(EffEntry * entry)
{
    SamuraiVoiceWork * work = (SamuraiVoiceWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->endMode = 1;
    }
    switch (work->state)
    {
        case 0:
            if (work->endMode == 1)
            {
                work->state = 1;
                work->layerA.active = false;
                work->layerB.active = false;
                work->layerC.active = true;
                break;
            }
            if (work->endMode == 2)
            {
                work->scale -= 1.0f / 60.0f;
                if (work->scale < 0.0f)
                {
                    effDelete(entry);
                    return;
                }
            }
            // A new wave every second frame
            if (work->endMode == 0 && !(work->count & 1))
                samuraiVoiceSubEntry(work->position.x, work->position.y, work->position.z, 1.0f,
                                     work->angleY);
            work->count++;
            break;
        case 1:
            if (work->layerC.frame > work->layerC.duration)
            {
                effDelete(entry);
                return;
            }
            break;
    }
    if (work->layerA.frame > work->layerA.duration)
        work->layerA.active = false;
    if (work->layerA.active)
        work->layerA.frame++;
    if (work->layerB.active)
        work->layerB.frame++;
    if (work->layerC.active)
        work->layerC.frame++;

    f32 scaleX, scaleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &angleZ, 0.0f, 0.5f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800B3F30, entry);
}

void fn_800B3F30(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SamuraiVoiceWork * work = (SamuraiVoiceWork *) entry->userWork;
    Mtx34 mtx, move;
    if (work->layerA.active)
    {
        PSMTXTrans(mtx, work->initialPosition.x, work->initialPosition.y, work->initialPosition.z);
        PSMTXScale(move, work->scale, work->scale, work->scale);
        PSMTXConcat(mtx, move, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
        PSMTXConcat(mtx, move, mtx);
        fn_8005FACC(true);
        fn_8005F714(work->layerA.animId, mtx, (f32) (work->layerA.frame - 1));
        fn_8005FACC(false);
    }
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    if (work->layerB.active)
        fn_8005F714(work->layerB.animId, mtx, (f32) (work->layerB.frame - 1));
    if (work->layerC.active)
        fn_8005F714(work->layerC.animId, mtx, (f32) (work->layerC.frame - 1));
}

void fn_800B40E8(EffEntry * entry)
{
    SamuraiVoiceSubWork * work = (SamuraiVoiceSubWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos) - 1.0f, fn_800B419C, entry);
}

void fn_800B419C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SamuraiVoiceSubWork * work = (SamuraiVoiceSubWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    fn_8005FACC(true);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FACC(false);
}

}
