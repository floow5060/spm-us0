#include <common.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/fontmgr.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

void fn_8005F8D0(s32 mode, GXColor color1, GXColor color2, f32 value);
void fn_8005F998(GXColor color);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 mode);
extern GXColor lbl_803C9C78[8];
EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ Vec2 position; // starts on a circle with the radius 150
/* 0x0C */ Vec2 velocity; // in the middle after 30 frames
/* 0x14 */ s32 frame; // negative while it waits
/* 0x18 */ s32 index; // of the color
} Event3dGetParticle;
SIZE_ASSERT(Event3dGetParticle, 0x1c)

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ f32 angleX; // in degrees, like the next three
/* 0x08 */ f32 angleY;
/* 0x0C */ f32 angleSpeedX;
/* 0x10 */ f32 angleSpeedY;
/* 0x14 */ s32 frame; // negative while it waits
} Event3dGetPart;
SIZE_ASSERT(Event3dGetPart, 0x18)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ s32 state;
/* 0x008 */ s32 timer; // for state 2
/* 0x00C */ Vec3 position;
/* 0x018 */ s32 animIds[4];
/* 0x028 */ s32 counter; // number of particles so far
/* 0x02C */ u8 hue;
/* 0x030 */ Event3dGetParticle particles[6];
/* 0x0D8 */ s32 burstActive; // second animation
/* 0x0DC */ s16 burstFrame;
/* 0x0DE */ s16 duration; // of the second animation, in frames
/* 0x0E0 */ s16 getActive; // third animation
/* 0x0E2 */ s16 getFrame;
/* 0x0E4 */ f32 alpha; // 0 to 1
/* 0x0E8 */ Event3dGetPart parts[6];
} Event3dGetWork;
SIZE_ASSERT(Event3dGetWork, 0x178)

void fn_800982B8(s32 cameraId, void * param);
EffEntry * fn_80097C38(s32 type, f32 x, f32 y, f32 z);
void fn_80097E88(EffEntry * entry);

static inline void setParticleMotion(Event3dGetParticle * particle)
{
    f32 radius = 150.0f;
    f32 sine, cosine;
    sincosf(frand(360.0f), &sine, &cosine);
    particle->position.x = sine * radius;
    particle->position.y = cosine * radius;
    particle->velocity.x = -particle->position.x / 30.0f;
    particle->velocity.y = -particle->position.y / 30.0f;
}

EffEntry * fn_80097C38(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_3dget";
    Event3dGetWork * work = (Event3dGetWork *) __memAlloc(HEAP_EFFECT, sizeof(Event3dGetWork));
    entry->userWork = work;
    entry->mainFunc = fn_80097E88;
    entry->flags |= 2;
    work->type = type;
    work->state = 0;
    work->animIds[0] = fn_8005FB4C("event_3Dget", "A");
    work->animIds[1] = fn_8005FB4C("event_3Dget", "B");
    work->animIds[2] = fn_8005FB4C("get", "D");
    work->animIds[3] = fn_8005FB4C("event_3Dget", "D");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->counter = 0;
    s32 i;
    for (i = 0; i < 6; i++)
    {
        work->particles[i].active = 1;
        work->particles[i].index = work->counter++ % 8;
        work->particles[i].frame = -i * 5;
        setParticleMotion(&work->particles[i]);
    }
    work->burstActive = 0;
    work->burstFrame = 0;
    work->duration = (s16) fn_8005FD6C((u32) work->animIds[1]);
    work->getActive = 0;
    work->getFrame = 0;
    work->alpha = 1.0f;
    for (i = 0; i < 6; i++)
    {
        work->parts[i].active = 0;
        work->parts[i].frame = -i * 10;
        work->parts[i].angleX = frand(360.0f);
        work->parts[i].angleY = frand(360.0f);
        work->parts[i].angleSpeedX = frand(3.0f) - 1.5f;
        work->parts[i].angleSpeedY = frand(3.0f) - 1.5f;
    }
    work->hue = 0;
    return entry;
}

void fn_80097E88(EffEntry * entry)
{
    Event3dGetWork * work = (Event3dGetWork *) entry->userWork;
    s32 i;
    switch (work->state)
    {
        case 0:
            // The particles start again and again until the entry is deleted
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                work->state++;
            }
            break;
        case 1:
        {
            s32 done = 0;
            for (i = 0; i < 6; i++)
            {
                if (work->particles[i].frame > 30)
                    done++;
            }
            if (done == 6)
            {
                work->state++;
                work->timer = 0;
            }
            break;
        }
        case 2:
            if (work->timer < 10)
            {
                work->timer++;
            }
            else
            {
                for (i = 0; i < 6; i++)
                    work->particles[i].active = false;
                for (i = 0; i < 6; i++)
                    work->parts[i].active = true;
                work->burstActive = true;
                work->getActive = true;
                work->state++;
            }
            break;
        case 3:
            if (work->burstFrame > work->duration - 32)
                work->alpha = (work->duration - work->burstFrame) / 32.0f;
            if (work->burstFrame > work->duration)
            {
                effDelete(entry);
                return;
            }
            break;
    }

    for (i = 0; i < 6; i++)
    {
        if (!work->particles[i].active)
            continue;
        if (work->particles[i].frame > 30)
        {
            if (work->state == 0)
            {
                work->particles[i].index = work->counter++ % 8;
                work->particles[i].frame = 0;
                setParticleMotion(&work->particles[i]);
            }
            else
            {
                work->particles[i].velocity.x = 0.0f;
                work->particles[i].velocity.y = 0.0f;
                work->particles[i].position.x = 0.0f;
                work->particles[i].position.y = 0.0f;
            }
        }
        if (work->particles[i].frame >= 0)
        {
            work->particles[i].position.x += work->particles[i].velocity.x;
            work->particles[i].position.y += work->particles[i].velocity.y;
        }
        work->particles[i].frame++;
    }

    for (i = 0; i < 6; i++)
    {
        if (!work->parts[i].active)
            continue;
        if (work->parts[i].frame > 60)
        {
            work->parts[i].frame = 0;
            work->parts[i].angleX = frand(360.0f);
            work->parts[i].angleY = frand(360.0f);
            work->parts[i].angleSpeedX = frand(3.0f) - 1.5f;
            work->parts[i].angleSpeedY = frand(3.0f) - 1.5f;
        }
        if (work->parts[i].frame >= 0)
        {
            work->parts[i].angleX += work->parts[i].angleSpeedX;
            work->parts[i].angleY += work->parts[i].angleSpeedY;
        }
        work->parts[i].frame++;
    }

    if (work->burstActive)
        work->burstFrame++;
    if (work->getActive)
        work->getFrame++;
    work->hue += 10;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_7, 13, dispCalcZ(&pos), fn_800982B8, entry);
}

void fn_800982B8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    Event3dGetWork * work = (Event3dGetWork *) entry->userWork;
    Mtx34 base, local, partMtx, rotation;
    s32 i;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);

    fn_8005FACC(true);
    fn_8005FB24(4);
    for (i = 0; i < 6; i++)
    {
        if (work->particles[i].active && work->particles[i].frame > 0)
        {
            fn_8005F998(lbl_803C9C78[work->particles[i].index]);
            PSMTXTrans(local, work->particles[i].position.x, work->particles[i].position.y, 0.0f);
            PSMTXConcat(base, local, local);
            fn_8005F714(work->animIds[0], local, (f32) (work->particles[i].frame - 1));
        }
    }
    fn_8005F998(lbl_803C9C78[work->type]);
    if (work->burstActive)
        fn_8005F714(work->animIds[1], base, (f32) (work->burstFrame - 1));
    fn_8005FACC(false);

    fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->alpha)});
    if (work->getActive)
    {
        GXColor white = {255, 255, 255, 255};
        GXColor color = HSV2RGB((GXColor) {work->hue, 127, 255, 255});
        fn_8005F8D0(17, white, color, 3.0f);
        fn_8005F714(work->animIds[2], base, (f32) (work->getFrame - 1));
        fn_8005F8D0(-1, white, white, 1.0f);
    }

    fn_8005F998((GXColor) {255, 255, 255, 255});
    for (i = 0; i < 6; i++)
    {
        if (work->parts[i].active && work->parts[i].frame > 0)
        {
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleY), local, 'y');
            PSMTXConcat(base, local, partMtx);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleX), local, 'x');
            PSMTXConcat(partMtx, local, local);
            fn_8005F714(work->animIds[3], local, (f32) (work->parts[i].frame - 1));
        }
    }
}

}
