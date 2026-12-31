#pragma once

#include <common.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 frame;
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ Vec3 position; // relative to the effect
/* 0x10 */ f32 angle; // about the z-axis, in degrees
/* 0x14 */ Vec3 velocity;
} BreathParticle;
SIZE_ASSERT(BreathParticle, 0x20)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s32 duration; // in frames
/* 0x008 */ s32 spawnTimer;
/* 0x00C */ s32 count; // of particles
/* 0x010 */ BreathParticle particles[32];
} BreathGroup32;
SIZE_ASSERT(BreathGroup32, 0x410)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s32 duration; // in frames
/* 0x008 */ s32 spawnTimer;
/* 0x00C */ s32 count; // of particles
/* 0x010 */ BreathParticle particles[16];
} BreathGroup16;
SIZE_ASSERT(BreathGroup16, 0x210)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s32 duration; // in frames
/* 0x008 */ s32 spawnTimer;
/* 0x00C */ s32 count; // of particles
/* 0x010 */ BreathParticle particles[8];
} BreathGroup8;
SIZE_ASSERT(BreathGroup8, 0x110)

static inline void updateBreathParticle(BreathParticle * particle, f32 drag, bool rise)
{
    particle->velocity.x *= drag;
    particle->velocity.y *= drag;
    particle->velocity.z *= drag;
    if (rise)
        particle->velocity.y += 0.01f;
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    particle->frame++;
}

static inline void drawBreathParticle(const BreathParticle * particle, const s32 & animId,
                                      Mtx34 base, Mtx34 rotation, Mtx34 temp, Mtx34 mtx)
{
    PSMTXTrans(temp, particle->position.x, particle->position.y, particle->position.z);
    PSMTXConcat(base, temp, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(particle->angle), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
    fn_8005F714(animId, mtx, (f32) (particle->frame - 1));
}
