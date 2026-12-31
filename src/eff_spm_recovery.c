#include <common.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <wii/mtx.h>
#include <spm/eff_sub.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

// The whole effect. It starts the single parts with fn_80091A34.
typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 state;
/* 0x08 */ s32 timer;
/* 0x0C */ s32 amount;
/* 0x10 */ Vec3 position;
/* 0x1C */ f32 angle;
/* 0x20 */ Vec3 offset;
/* 0x2C */ s32 count; // the amount, but not more than 32
/* 0x30 */ s32 spawned;
/* 0x34 */ EffTargetUnion target;
} SpmRecoveryWork;
SIZE_ASSERT(SpmRecoveryWork, 0x50)

// One part
typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s32 frame;
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 angle; // not set by the entry function, like offset
/* 0x18 */ f32 scale;
/* 0x1C */ Vec3 offset;
/* 0x28 */ Vec3 start;
/* 0x34 */ Vec3 velocity; // from start to the middle in 30 frames
/* 0x40 */ EffTargetUnion target;
} SpmRecoveryPartWork;
SIZE_ASSERT(SpmRecoveryPartWork, 0x5c)

s32 fn_8005FB4C(const char * name, const char * anim);
EffEntry * fn_80091A34(const EffTargetUnion * target, s32 angle);
EffEntry * fn_80091BC0(const EffTargetUnion * target, s32 amount);
EffEntry * fn_80091E74(const EffTargetUnion * target, f32 x);
u32 fn_8005FD6C(u32 handle);
void fn_800925D8(EffEntry * entry);
EffEntry * fn_800615C4();
void fn_8005F714(s32 id, Mtx34 mtx, f32 time);
void fn_80063080(EffTargetUnion * target);
s32 fn_8006308C(const EffTargetUnion * target); // the type, by its use here
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_80092058(EffEntry * entry);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);

// Points that fly away from the middle
typedef struct
{
/* 0x0 */ Vec2 position;
/* 0x8 */ Vec2 velocity;
} SpmRecoveryPoint;
SIZE_ASSERT(SpmRecoveryPoint, 0x10)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s32 frame;
/* 0x008 */ Vec3 position;
/* 0x014 */ f32 angle; // set by fn_80061DA0, like offset
/* 0x018 */ f32 scale;
/* 0x01C */ Vec3 offset;
/* 0x028 */ s32 count;
/* 0x02C */ SpmRecoveryPoint points[32];
/* 0x22C */ EffTargetUnion target;
} SpmRecoveryPointsWork;
SIZE_ASSERT(SpmRecoveryPointsWork, 0x248)

typedef struct
{
/* 0x0 */ bool active;
/* 0x1 */ s8 frame;
/* 0x2 */ s16 angle;
/* 0x4 */ f32 x;
/* 0x8 */ f32 y;
} SpmRecoveryTrail;
SIZE_ASSERT(SpmRecoveryTrail, 0xc)

typedef struct
{
/* 0x00 */ s32 animIdD;
/* 0x04 */ s32 animIdE;
/* 0x08 */ s32 frame;
/* 0x0C */ Vec3 position;
/* 0x18 */ f32 angle; // not set by the entry function
/* 0x1C */ f32 riseSpeed;
/* 0x20 */ f32 targetX; // second argument of the entry function
/* 0x24 */ f32 targetY;
/* 0x28 */ f32 rise;
/* 0x2C */ f32 rotation; // 0 to 360 at the start
/* 0x30 */ f32 rotationSpeed; // 4 to 6 at the start, with a random sign
/* 0x34 */ f32 scale;
/* 0x38 */ Vec3 offset; // not set by the entry function
/* 0x44 */ s32 trailCount;
/* 0x48 */ s32 timer;
/* 0x4C */ SpmRecoveryTrail trails[5];
/* 0x88 */ EffTargetUnion target;
} SpmRecoveryTrailsWork;
SIZE_ASSERT(SpmRecoveryTrailsWork, 0xa4)

// The part that shows the amount
typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s32 frame;
/* 0x08 */ s32 duration;
/* 0x0C */ s32 amount;
/* 0x10 */ Vec3 position;
/* 0x1C */ f32 angle;
/* 0x20 */ f32 scale;
/* 0x24 */ Vec3 offset;
/* 0x30 */ EffTargetUnion target;
/* 0x4C */ bool firstFrame;
/* 0x50 */ f32 unknown_0x50;
} SpmRecoveryAmountWork;
SIZE_ASSERT(SpmRecoveryAmountWork, 0x54)

void fn_8005F8C4(s32 param_1);
void fn_8005F984(EffSubCallback * callback, void * param);
void fn_800CC67C(Mtx34 mtx, s32 param_2, s32 amount, u8 alpha, s32 param_5);
EffEntry * fn_800918E8(s32 amount, f32 x, f32 y, f32 z);
void fn_80091A1C(EffEntry * entry);
void fn_80091A28(EffEntry * entry, s32 evtId, const char * name);
void fn_80092460(EffEntry * entry);
void fn_80092770(EffEntry * entry);
void fn_80092908(EffEntry * entry);
void fn_80092B8C(s32 mode, Mtx34 src, void * param, f32 time);
void fn_80092C28(s32 cameraId, void * param);
void fn_80092D58(s32 cameraId, void * param);
void fn_80092F1C(s32 cameraId, void * param);
void fn_8009309C(s32 cameraId, void * param);

static inline f32 getRecoveryScale(EffTargetUnion * target)
{
    MarioWork * mp = marioGetPtr();
    if (fn_8006308C(target) == TARGET_MARIO && (mp->flags & MARIO_FLAG_BG_MODE))
        return 0.6f;
    return 1.0f;
}

EffEntry * fn_800918E8(s32 amount, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_recovery";
    SpmRecoveryWork * work = (SpmRecoveryWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmRecoveryWork));
    entry->userWork = work;
    entry->mainFunc = fn_80092058;
    entry->flags |= 2;
    if (amount < 0)
        amount = 100;
    work->state = 0;
    work->timer = 0;
    work->amount = amount;
    work->count = amount > 32 ? 32 : amount;
    if (work->count < 0)
        work->count = 0;
    work->position = (Vec3) {x, y, z};
    work->spawned = 0;
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_80091A1C(EffEntry * entry)
{
    fn_80063094(&((SpmRecoveryWork *) entry->userWork)->target);
}

void fn_80091A28(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((SpmRecoveryWork *) entry->userWork)->target, evtId, name);
}

// Starts one part 50 units away from the middle, in the direction of angle (in degrees).
EffEntry * fn_80091A34(const EffTargetUnion * target, s32 angle)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_recovery";
    SpmRecoveryPartWork * work =
        (SpmRecoveryPartWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmRecoveryPartWork));
    entry->userWork = work;
    entry->mainFunc = fn_80092460;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("recovery", "A");
    work->frame = 0;
    work->position.x = work->position.y = work->position.z = 0.0f;
    f32 sine, cosine;
    sincosf((f32) angle, &sine, &cosine);
    work->start.x = 50.0f * sine;
    work->start.y = 50.0f * cosine;
    work->start.z = 0.0f;
    work->velocity.x = 50.0f * -sine / 30.0f;
    work->velocity.y = 50.0f * -cosine / 30.0f;
    work->velocity.z = 0.0f;
    work->target = *target;
    work->scale = getRecoveryScale(&work->target);
    return entry;
}

static void startRecoveryAmount(const EffTargetUnion * target, s32 amount)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_recovery";
    SpmRecoveryAmountWork * work =
        (SpmRecoveryAmountWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmRecoveryAmountWork));
    entry->userWork = work;
    entry->mainFunc = fn_800925D8;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("recovery", "C");
    work->amount = amount;
    work->position = (Vec3) {0.0f, 0.0f, 0.0f};
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->target = *target;
    work->firstFrame = true;
    work->unknown_0x50 = 0.0f;
    work->scale = getRecoveryScale(&work->target);
}

// Starts one point per unit of the amount, 32 at most. They fly upwards and then fall.
EffEntry * fn_80091BC0(const EffTargetUnion * target, s32 amount)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_recovery";
    SpmRecoveryPointsWork * work =
        (SpmRecoveryPointsWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmRecoveryPointsWork));
    entry->userWork = work;
    entry->mainFunc = fn_80092770;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("recovery", "B");
    work->frame = 0;
    work->position.x = work->position.y = work->position.z = 0.0f;
    work->count = amount > 32 ? 32 : amount;
    if (work->count < 0)
        work->count = 0;
    for (s32 i = 0; i < work->count; i++)
    {
        work->points[i].position.x = 0.0f;
        work->points[i].position.y = 0.0f;

        // Alternate the points to either side of the centre.
        f32 angle = 22.5f / work->count;
        if (i & 1)
            angle = -angle;
        f32 spread = 4.5f;
        f32 speed = (i & 1) ? 2.0f - frand(0.2f) : 1.8f - frand(0.5f);
        angle *= i;
        angle += frand(spread) - 0.5 * spread;

        f32 sine, cosine;
        sincosf(angle, &sine, &cosine);
        work->points[i].velocity.x = sine * speed;
        work->points[i].velocity.y = -cosine * speed; // sincosf returns the negative cosine
    }
    work->target = *target;
    work->scale = getRecoveryScale(&work->target);
    return entry;
}

EffEntry * fn_80091E74(const EffTargetUnion * target, f32 x)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_recovery";
    SpmRecoveryTrailsWork * work =
        (SpmRecoveryTrailsWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmRecoveryTrailsWork));
    entry->userWork = work;
    entry->mainFunc = fn_80092908;
    entry->flags |= 2;
    work->animIdD = fn_8005FB4C("recovery", "D");
    work->animIdE = fn_8005FB4C("recovery", "E");
    work->frame = 0;
    work->trailCount = 0;
    work->timer = 0;
    work->position.x = work->position.y = work->position.z = 0.0f;
    work->targetX = x;
    work->targetY = frand(0.5f);
    work->rise = 0.0f;
    work->riseSpeed = 2.0f * (0.5f + frand(0.1f));
    work->rotation = frand(360.0f);
    work->rotationSpeed = 4.0f + frand(2.0f);
    if (irand(1))
        work->rotationSpeed *= -1.0f;
    for (s32 i = 0; i < 5; i++)
    {
        work->trails[i].active = false;
        work->trails[i].x = 0.0f;
        work->trails[i].y = 0.0f;
        work->trails[i].frame = 0;
        work->trails[i].angle = (s16) irand(360);
    }
    work->target = *target;
    work->scale = getRecoveryScale(&work->target);
    return entry;
}

// Sideways positions of the five trails, before the factor 0.5
static const f32 trailOffsets[5] = {-1.0f, 1.0f, 0.5f, -0.75f, 0.75f};

// Non-matching. US0 inlines startRecoveryAmount and also copies the target position.
void fn_80092058(EffEntry * entry)
{
    SpmRecoveryWork * work = (SpmRecoveryWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    f32 scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                &work->offset, &scaleX, &scaleY, NULL, &angleY, &work->angle, 0.0f, 0.5f);
    switch (work->state)
    {
        case 0:
            // The effect heap zeroes each allocation, so frame starts at 0.
            if (work->spawned < work->count)
            {
                s32 total = work->count * work->frame / 20;
                if (total > work->count)
                    total = work->count;
                s32 count = total - work->spawned;
                for (s32 i = 0; i < count; i++)
                    fn_80091A34(&work->target, irand(360));
                work->spawned = total;
            }
            else
            {
                work->state++;
                work->timer = 0;
                if (work->amount < 11)
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_EFFECT_SMALL1", &work->position);
                else if (work->amount < 50)
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_EFFECT_MIDDLE1", &work->position);
                else
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_EFFECT_BIG1", &work->position);
            }
            break;
        case 1:
            if (work->timer < 20)
                work->timer++;
            else
            {
                startRecoveryAmount(&work->target, work->amount);
                work->state++;
                work->timer = 0;
                if (work->amount < 11)
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_SMALL1", &work->position);
                else if (work->amount < 50)
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_MIDDLE1", &work->position);
                else
                    spsndSFXOn_3D("SFX_I_RECOVER_HP_BIG1", &work->position);
            }
            break;
        case 2:
            if (work->timer < 4)
                work->timer++;
            else
            {
                fn_80091BC0(&work->target, work->amount);
                work->state++;
                work->timer = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (work->timer < 18)
                work->timer++;
            else
            {
                fn_80091E74(&work->target, 0.5f * trailOffsets[work->state - 3]);
                work->state++;
                work->timer = 0;
            }
            break;
        case 8:
            if (work->timer < 30)
                work->timer++;
            else
            {
                work->state++;
                work->timer = 0;
                effDelete(entry);
                return;
            }
            break;
    }
    work->frame++;
}

void fn_80092460(EffEntry * entry)
{
    SpmRecoveryPartWork * work = (SpmRecoveryPartWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    f32 scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                &work->offset, &scaleX, &scaleY, NULL, &angleY, &work->angle, 0.0f, 0.5f);
    f32 scale = getRecoveryScale(&work->target);
    work->scale += 0.2f * (scale - work->scale);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->frame > 30)
    {
        effDelete(entry);
        return;
    }
    work->start.x += work->velocity.x;
    work->start.y += work->velocity.y;
    work->start.z += work->velocity.z;
    work->frame++;
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80092C28, entry);
}

// NOT_DECOMPILED fn_800925D8

void fn_80092770(EffEntry * entry)
{
    SpmRecoveryPointsWork * work =
        (SpmRecoveryPointsWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    f32 scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                &work->offset, &scaleX, &scaleY, NULL, &angleY, &work->angle, 0.0f, 0.5f);
    f32 scale = getRecoveryScale(&work->target);
    work->scale += 0.2f * (scale - work->scale);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->frame > 40)
    {
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < work->count; i++)
    {
        work->points[i].position.x += work->points[i].velocity.x;
        work->points[i].position.y += work->points[i].velocity.y;
        work->points[i].velocity.y += -0.1f;
    }
    work->frame++;
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80092F1C, entry);
}

void fn_80092908(EffEntry * entry)
{
    SpmRecoveryTrailsWork * work = (SpmRecoveryTrailsWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    f32 scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                &work->offset, &scaleX, &scaleY, NULL, &angleY, &work->angle, work->targetX, work->targetY);
    f32 scale = getRecoveryScale(&work->target);
    work->scale += 0.2f * (scale - work->scale);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    switch (work->trailCount)
    {
        case 5:
            if (work->timer > 0)
                work->timer--;
            else if (work->frame > 35)
            {
                effDelete(entry);
                return;
            }
            break;
        default:
            if (work->timer > 0)
                work->timer--;
            else
            {
                work->trails[work->trailCount].active = true;
                work->trails[work->trailCount].x = 2.0f * (frand(1.2f) - 0.6f);
                work->trails[work->trailCount].y = work->rise;
                work->trailCount++;
                work->timer = 5;
            }
            break;
    }
    for (s32 i = 0; i < 5; i++)
    {
        if (work->trails[i].active)
            work->trails[i].frame++;
    }
    work->rise += work->riseSpeed;
    work->rotation += work->rotationSpeed;
    work->frame++;
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009309C, entry);
}

void fn_80092B8C(s32 mode, Mtx34 src, void * param, f32 time)
{
    (void) time;
    EffEntry * entry = (EffEntry *) param;
    SpmRecoveryAmountWork * work = (SpmRecoveryAmountWork *) entry->userWork;
    if (mode == 1)
    {
        Mtx34 move, mtx;
        PSMTXScale(move, 0.124f, 0.124f, 0.124f);
        PSMTXConcat(src, move, mtx);
        PSMTXTrans(move, 0.0f, 40.0f, 0.0f);
        PSMTXConcat(mtx, move, mtx);
        fn_800CC67C(mtx, 0, work->amount, 255, 0);
    }
}

void fn_80092C28(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmRecoveryPartWork * work = (SpmRecoveryPartWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, work->offset.x + work->start.x, work->offset.y + work->start.y,
               5.9f + (work->offset.z + work->start.z));
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

void fn_80092D58(s32 cameraId, void * param)
{
    SpmRecoveryAmountWork * work = (SpmRecoveryAmountWork *) ((EffEntry *) param)->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);

    PSMTXTrans(move, work->offset.x, work->offset.y, 6.1f + work->offset.z);
    PSMTXConcat(mtx, move, move);
    fn_8005F8C4(12);
    fn_8005F714(work->animId, move, (f32) (work->frame - 1));
    fn_8005F8C4(-1);
    // Skip the number for amounts of 100 or more.
    if (work->amount < 100)
    {
        PSMTXTrans(move, work->offset.x, work->offset.y, 6.15f + work->offset.z);
        PSMTXConcat(mtx, move, move);
        fn_8005F984(fn_80092B8C, param);
        fn_8005F714(work->animId, move, (f32) (work->frame - 1));
        fn_8005F984(NULL, NULL);
    }
}

void fn_80092F1C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmRecoveryPointsWork * work =
        (SpmRecoveryPointsWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    for (s32 i = 0; i < work->count; i++)
    {
        PSMTXTrans(move, work->offset.x + work->points[i].position.x,
                   work->offset.y + work->points[i].position.y, 6.0f + work->offset.z);
        PSMTXConcat(mtx, move, move);
        fn_8005F714(work->animId, move, (f32) (work->frame - 1));
    }
}

void fn_8009309C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmRecoveryTrailsWork * work = (SpmRecoveryTrailsWork *) entry->userWork;
    Mtx34 mtx, move, trail, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, work->offset.x, work->offset.y + work->rise, 6.2f + work->offset.z);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->rotation), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animIdD, mtx, (f32) (work->frame - 1));

    // The trails do not rise or turn with it, so the matrix is built again
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    for (s32 i = 0; i < 5; i++)
    {
        if (work->trails[i].active)
        {
            PSMTXTrans(move, work->offset.x + work->trails[i].x,
                       work->offset.y + work->trails[i].y, 6.3f + work->offset.z);
            PSMTXConcat(mtx, move, trail);
            PSMTXRotRad(DEG_TO_RAD(work->trails[i].angle), move, 'z');
            PSMTXConcat(trail, move, trail);
            fn_8005F714(work->animIdE, trail, (f32) (work->trails[i].frame - 1));
        }
    }
}

}
