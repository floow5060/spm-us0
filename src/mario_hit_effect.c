/*
    This file is not linked into the final DOL. The .sdata2 literal order differs.
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

EffEntry * fn_800969B4(s32 type, f32 x, f32 y, f32 z, f32 scale);
EffEntry * fn_8009EF5C(s32 type, f32 x, f32 y, f32 z);
void fn_8009F098(EffEntry * effect);
void fn_8009F0F0(EffEntry * effect, f32 scale);
void fn_8009F0D0(EffEntry * effect);
EffEntry * fn_800A8C7C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A8E6C(EffEntry * effect);
EffEntry * fn_800BAA54(s32 character, f32 x, f32 y, f32 z, f32 scale);
void fn_800BABCC(EffEntry * effect);
void fn_800BADF0(EffEntry * effect, f32 scale);
EffEntry * fn_800BB5EC(s32 character, f32 x, f32 y, f32 z, f32 scale);
void fn_800BB71C(EffEntry * effect);
void fn_800BB8EC(EffEntry * effect, f32 scale);

void fn_801415D0();
void fn_80141848();
void fn_801418D0();
void fn_80141A14();
void fn_80141A94();
void fn_80141B70();
void fn_80141D04();
void fn_80141F30();

static inline void updateFootstepEffect();

// The angle is computed and discarded. No effect is created on this surface.
static inline void updateStepAngle()
{
    static s32 counter = 8;
    static BOOL flip;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_DASH && mp->motionId != MOT_WALK)
    {
        counter = 8;
        return;
    }
    if (counter++ > 8)
    {
        counter = 0;
        f32 sine, cosine;
        sincosf(DEG_TO_RAD(reviseAngle(-mp->directionView)), &sine, &cosine);
        flip = !flip;
    }
}

void fn_801415D0()
{
    MarioWork * mp = marioGetPtr();
    u32 attr = 0;
    if (spmarioGetSystemLevel() != 0)
        return;
    if (!marioCtrlOnChk())
        return;
    if (mp->dispFlags & 0x20000000)
        return;
    if (mp->flags & 0x40000000)
        return;

    if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
    {
        fn_80141B70();
        return;
    }

    if (mp->unknown_0x208 != NULL && (hitGetAttr(mp->unknown_0x208) & 0x100000))
        fn_80141A14();

    // In a jump, use the floor the player left
    if (mp->motionId != MOT_JUMP)
    {
        if (mp->hitObjRide != NULL)
            attr = hitGetAttr(mp->hitObjRide);
    }
    else if (mp->hitObjJumpFrom != NULL)
        attr = hitGetAttr(mp->hitObjJumpFrom);

    if (attr & 0x2000)
        return;
    if ((mp->miscFlags & 0x4000) && (attr & 0x200))
    {
        fn_80141A94();
        return;
    }
    if ((mp->miscFlags & 0x800000) && (attr & 0x200))
        return;

    if (attr & 0x100)
    {
        updateFootstepEffect();
        return;
    }
    if (attr & 0x20)
        updateStepAngle();
    else if (attr & 0x100000)
        fn_80141D04();
    else
        fn_80141F30();
}

static inline void createLandingEffect(MarioWork * mp)
{
    EffEntry * effect = fn_800BB5EC(mp->character, 0.0f, 0.0f, 0.0f, 1.0f);
    fn_800BB71C(effect);
    if (mp->flags & MARIO_FLAG_BG_MODE)
        fn_800BB8EC(effect, 0.6f);
    if (mp->miscFlags & 0x4000)
        fn_800BB8EC(effect, 0.35f);
}

void fn_80141848()
{
    MarioWork * mp = marioGetPtr();
    createLandingEffect(mp);
}


static inline void updateFootstepEffect()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_DASH && mp->motionId != MOT_WALK && mp->motionId != MOT_STAY)
        return;
    if ((mp->motionId == MOT_WALK || mp->motionId == MOT_DASH) && gp->frameCounter % 20 == 0)
    {
        fn_800A8E6C(fn_800A8C7C(1, mp->position.x, mp->position.y, mp->position.z, 1.0f));
    }
}

void fn_801418D0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->hitObjRide == NULL)
        return;
    if (mp->trigFlags & 0x20000)
    {
        mp->trigFlags &= ~0x20000;
        return;
    }
    if (mp->hitObjRide->flags & 2)
        return;
    if (hitGetAttr(mp->hitObjRide) & 0x100)
        updateFootstepEffect();
    else
        createLandingEffect(mp);
}

void fn_80141A14()
{
    MarioWork * mp = marioGetPtr();
    EffEntry * effect = fn_8009EF5C(0, mp->position.x, mp->position.y, mp->position.z);
    fn_8009F098(effect);
    if (mp->flags & MARIO_FLAG_BG_MODE)
        fn_8009F0F0(effect, 0.6f);
    if (mp->miscFlags & 0x4000)
        fn_8009F0F0(effect, 0.35f);
}

static inline BOOL isSlidingOnFloor()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SLIDE)
        return false;
    if (mp->hitObjRide == NULL)
        return false;
    return mp->xzSpeed != 0.0f;
}

void fn_80141A94()
{
    static s32 counter = 4;
    MarioWork * mp = marioGetPtr();
    if (mp->previousAirTimer && mp->previousRide == NULL && mp->hitObjRide != NULL)
    {
        if (mp->trigFlags & 0x20000)
        {
            mp->trigFlags &= ~0x20000;
            return;
        }
        if (mp->hitObjRide->flags & 2)
            return;
        f32 x = mp->position.x;
        f32 y = mp->position.y;
        f32 z = mp->position.z;
        fn_800A8E6C(fn_800A8C7C(0, x, y, z, 1.0f));
    }
    else if (mp->motionId != MOT_DASH)
        counter = 13;
    else if (counter++ > 12)
    {
        counter = 0;
        f32 x = mp->position.x;
        f32 y = mp->position.y;
        f32 z = mp->position.z;
        fn_800A8E6C(fn_800A8C7C(0, x, y, z, 1.0f));
    }
}

void fn_80141B70()
{
    static s32 counter;
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & MARIO_MISC_FLAG_0x200)
        counter = 0;
    if ((mp->motionId == MOT_WALK || mp->motionId == MOT_DASH || mp->motionId == MOT_SWIM) &&
        counter > 90)
        counter = 151;
    if (counter++ > 150)
    {
        counter = 0;
        f32 x = mp->position.x;
        f32 y = mp->position.y + 0.7f * fn_80130E40();
        f32 z = mp->position.z;
        if (mp->character == PLAYER_PEACH || mp->character == PLAYER_LUIGI)
            y = mp->position.y + 0.9f * fn_80130E40();
        else if (mp->character == PLAYER_BOWSER)
        {
            f32 angle = DEG_TO_RAD((mp->dispDirectionCurrent - 90.0f));
            x = mp->position.x + 0.4f * (mp->hitboxWidth * sinf(angle));
            y = mp->position.y + fn_80130E40();
            z = mp->position.z + 0.4f * (mp->hitboxWidth * cosf(angle));
        }
        fn_800969B4(0, x, y, z, (mp->miscFlags & 0x4000) ? 0.5f : 1.0f);
    }
}

void fn_80141D04()
{
    static s32 counter = 4;
    MarioWork * mp = marioGetPtr();
    BOOL sliding = isSlidingOnFloor();
    if (mp->previousAirTimer && mp->previousRide == NULL && mp->hitObjRide != NULL)
    {
        if (mp->trigFlags & 0x20000)
        {
            mp->trigFlags &= ~0x20000;
            return;
        }
        if (mp->hitObjRide->flags & 2)
            return;

        f32 x = mp->position.x;
        f32 y = mp->position.y;
        f32 z = mp->position.z;
        EffEntry * effect = fn_8009EF5C(1, x, y, z);
        fn_8009F098(effect);
        if (mp->flags & MARIO_FLAG_BG_MODE)
            fn_8009F0F0(effect, 0.6f);
        if (mp->miscFlags & 0x4000)
            fn_8009F0F0(effect, 0.35f);

        effect = fn_8009EF5C(1, x, y, z);
        fn_8009F098(effect);
        fn_8009F0D0(effect);
        if (mp->flags & MARIO_FLAG_BG_MODE)
            fn_8009F0F0(effect, 0.6f);
        if (mp->miscFlags & 0x4000)
            fn_8009F0F0(effect, 0.35f);
    }
    else if (mp->motionId != MOT_DASH && !sliding)
        counter = 7;
    else if (counter++ > 6)
    {
        counter = 0;
        f32 x = mp->position.x;
        f32 y = mp->position.y;
        f32 z = mp->position.z;
        EffEntry * effect = fn_8009EF5C(1, x, y, z);
        fn_8009F098(effect);
        if (mp->flags & MARIO_FLAG_BG_MODE)
            fn_8009F0F0(effect, 0.6f);
        if (mp->miscFlags & 0x4000)
            fn_8009F0F0(effect, 0.35f);
    }
}

void fn_80141F30()
{
    static s32 counter = 4;
    MarioWork * mp = marioGetPtr();
    BOOL sliding = isSlidingOnFloor();
    if (mp->previousAirTimer && mp->previousRide == NULL && mp->hitObjRide != NULL)
    {
        if (mp->trigFlags & 0x20000)
        {
            mp->trigFlags &= ~0x20000;
            return;
        }
        if (mp->hitObjRide->flags & 2)
            return;
        createLandingEffect(mp);
    }
    else if (mp->motionId != MOT_DASH && !sliding)
        counter = 7;
    else if (counter++ > 6)
    {
        counter = 0;
        EffEntry * effect = fn_800BAA54(mp->character, 0.0f, 0.0f, 0.0f, 1.0f);
        fn_800BABCC(effect);
        if (mp->flags & MARIO_FLAG_BG_MODE)
            fn_800BADF0(effect, 0.6f);
        if (mp->miscFlags & 0x4000)
            fn_800BADF0(effect, 0.35f);
    }
}

}
