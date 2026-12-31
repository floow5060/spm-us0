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
/* 0x00 */ Vec3 position; // relative to the middle of the effect
/* 0x0C */ Vec3 velocity;
/* 0x18 */ s32 frame;
} RoboVacuumParticle;
SIZE_ASSERT(RoboVacuumParticle, 0x1c)

typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 unknown_0x4;
/* 0x08 */ Vec3 position;
/* 0x14 */ s32 animIds[2];
/* 0x1C */ f32 alpha; // 0 to 1
/* 0x20 */ RoboVacuumParticle particles[6];
/* 0xC8 */ EffTargetUnion target;
/* 0xE4 */ bool deleting;
} RoboVacuumWork;
SIZE_ASSERT(RoboVacuumWork, 0xe8)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
s32 fn_80062FA0(EffTargetUnion * target, s32 partId, const char * groupName, Mtx34 mtx);
void fn_8005F998(GXColor color);
void fn_80099504(s32 cameraId, void * param);
EffEntry * fn_80099188(f32 x, f32 y, f32 z);
void fn_800992F8(EffEntry * entry, s32 evtId, const char * name);
void fn_80099304(EffEntry * entry);
void fn_800996D8(s32 start, f32 * x, f32 * y, f32 * z, f32 * velocityX, f32 * velocityY,
                 f32 * velocityZ, s32 * frame, s32 duration);

EffEntry * fn_80099188(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_vacuum";
    RoboVacuumWork * work = (RoboVacuumWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboVacuumWork));
    entry->userWork = work;
    entry->mainFunc = fn_80099304;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("robo_vacuum", "AB");
    work->animIds[1] = fn_8005FB4C("robo_vacuum", "C");
    work->unknown_0x4 = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->alpha = 0.0f;
    for (s32 i = 0; i < 6; i++)
    {
        fn_800996D8(i * 5, &work->particles[i].position.x, &work->particles[i].position.y,
                    &work->particles[i].position.z, &work->particles[i].velocity.x,
                    &work->particles[i].velocity.y, &work->particles[i].velocity.z,
                    &work->particles[i].frame, 30);
    }
    work->deleting = false;
    return entry;
}

void fn_800992F8(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((RoboVacuumWork *) entry->userWork)->target, evtId, name);
}

void fn_80099304(EffEntry * entry)
{
    RoboVacuumWork * work = (RoboVacuumWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->deleting = true;
    }
    if (work->deleting)
    {
        work->alpha -= 1.0f / 120.0f;
        if (work->alpha <= 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    else
    {
        work->alpha += 0.05f;
        if (work->alpha > 1.0f)
            work->alpha = 1.0f;
    }
    for (s32 i = 0; i < 6; i++)
    {
        if (work->particles[i].frame > 30)
        {
            fn_800996D8(0, &work->particles[i].position.x, &work->particles[i].position.y,
                        &work->particles[i].position.z, &work->particles[i].velocity.x,
                        &work->particles[i].velocity.y, &work->particles[i].velocity.z,
                        &work->particles[i].frame, 30);
        }
        work->particles[i].position.x += work->particles[i].velocity.x;
        work->particles[i].position.y += work->particles[i].velocity.y;
        work->particles[i].position.z += work->particles[i].velocity.z;
        work->particles[i].frame++;
    }
    work->frame++;

    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80099504, entry);
}

void fn_80099504(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    RoboVacuumWork * work = (RoboVacuumWork *) entry->userWork;
    Mtx34 base, move, result, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    if (!fn_80062FA0(&work->target, 1, NULL, base))
        PSMTXTrans(base, work->position.x, work->position.y, work->position.z);

    fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->alpha)});
    PSMTXTrans(move, -60.0f, 70.0f, 0.0f);
    PSMTXConcat(base, move, base);
    fn_8005F714(work->animIds[0], base, (f32) (work->frame - 1));

    // The particles follow the target but always face the camera.
    for (s32 i = 0; i < 6; i++)
    {
        Vec3 pos;
        PSMTXMultVec(base, &work->particles[i].position, &pos);
        PSMTXTrans(move, pos.x, pos.y, pos.z);
        PSMTXConcat(move, rotation, result);
        fn_8005F714(work->animIds[1], result, (f32) (work->particles[i].frame - 1));
    }
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

void fn_800996D8(s32 start, f32 * x, f32 * y, f32 * z, f32 * velocityX, f32 * velocityY,
                 f32 * velocityZ, s32 * frame, s32 duration)
{
    *frame = start;
    f32 range = 60.0f;
    f32 angle = (frand(range) - 90.0f) - 0.5f * range;
    f32 distance = 200.0f + frand(200.0f);
    f32 remaining = (f32) (duration - *frame + 1);
    f32 ratio = remaining / duration;
    f32 sine, cosine;
    sincosf(angle, &sine, &cosine);
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    pos.x = ratio * (sine * distance);
    pos.y = ratio * (cosine * distance);
    Mtx34 mtx;
    PSMTXRotRad(DEG_TO_RAD(irand(360)), mtx, 'x');
    PSMTXMultVec(mtx, &pos, &pos);
    *x = pos.x;
    *y = pos.y;
    *z = pos.z;
    *velocityX = -pos.x / remaining;
    *velocityY = -pos.y / remaining;
    *velocityZ = -pos.z / remaining;
}

}
