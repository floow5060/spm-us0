/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/eff/eff_mario_balloon.h>
#include <spm/effdrv.h>
#include <spm/hitdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mario_sbr.h>
#include <spm/mobjdrv.h>
#include <spm/mot_jump.h>
#include <spm/mot_walk.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

void fn_801759D0();
void fn_80111F44();
void fn_801748E4(MarioWork * mp);

extern f32 lbl_803E8A50[10];
extern f32 lbl_803E8A78[10];
extern const char * lbl_803E8AF8[4][4];

static inline f32 springParam(s32 index)
{
    if (marioGetPtr()->motTempS[0])
        return lbl_803E8A78[index];
    return lbl_803E8A50[index];
}

void fn_801730C4();
bool fn_80173CAC();
void fn_80173BA0(MarioWork * mp);
void fn_80174408(MarioWork * mp);
void fn_80174A30(MarioWork * mp);
void fn_80174CB0(MarioWork * mp);

void fn_801730C4()
{
    MarioWork * mp = marioGetPtr();
    mp->flags &= ~0x20000;
    mp->flags |= 0x10000;
    mp->miscFlags &= ~1;
    mp->airTimer = 0.0f;
    mp->jumpPeakAirTime = 0.0f;
    mp->hitObjJumpFrom = mp->hitObjRide;
    clear_hitobj_ride();
    marioSetJumpPara();
    mp->lastJumpStartEndPos = mp->position;
    mp->lastGroundSpeed = mp->xzSpeed;
    if (mp->motionId == MOT_CROUCH)
        mp->lastGroundSpeed = marioGetDashSpd();
}

void fn_8017315C(MarioWork * mp);
void fn_8014F7C4();
void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir);
bool fn_801508B0();
bool fn_80150A88();
EffEntry * fn_8009EF5C(s32 type, f32 x, f32 y, f32 z);

// Character changes are limited to the four players. irand(3) returns 0 through 3.
static inline void playSpringVoice(MarioWork * mp)
{
    const char * voice;
    switch (mp->character)
    {
        case PLAYER_MARIO:
            switch (irand(3))
            {
                case 0:
                    voice = "SFX_P_V_MARIO_ACRO1";
                    break;
                case 1:
                    voice = "SFX_P_V_MARIO_ACRO2";
                    break;
                case 2:
                    voice = "SFX_P_V_MARIO_ACRO3";
                    break;
                case 3:
                    voice = "SFX_P_V_MARIO_ACRO4";
                    break;
            }
            break;
        case PLAYER_PEACH:
            switch (irand(3))
            {
                case 0:
                    voice = "SFX_P_V_PEACH_ACRO1";
                    break;
                case 1:
                    voice = "SFX_P_V_PEACH_ACRO2";
                    break;
                case 2:
                    voice = "SFX_P_V_PEACH_ACRO3";
                    break;
                case 3:
                    voice = "SFX_P_V_PEACH_ACRO4";
                    break;
            }
            break;
        case PLAYER_BOWSER:
            switch (irand(3))
            {
                case 0:
                    voice = "SFX_P_V_KOOPA_ACRO1";
                    break;
                case 1:
                    voice = "SFX_P_V_KOOPA_ACRO2";
                    break;
                case 2:
                    voice = "SFX_P_V_KOOPA_ACRO3";
                    break;
                case 3:
                    voice = "SFX_P_V_KOOPA_ACRO4";
                    break;
            }
            break;
        case PLAYER_LUIGI:
            switch (irand(3))
            {
                case 0:
                    voice = "SFX_P_V_LUIGI_ACRO1";
                    break;
                case 1:
                    voice = "SFX_P_V_LUIGI_ACRO2";
                    break;
                case 2:
                    voice = "SFX_P_V_LUIGI_ACRO3";
                    break;
                case 3:
                    voice = "SFX_P_V_LUIGI_ACRO4";
                    break;
            }
            break;
    }
    spsndSFXOn_3D(voice, &mp->position);
}

// The spring reuses the jump parameters to keep the last whole frame of the ascent.
static inline void startSpringDeceleration(MarioWork * mp)
{
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    mp->subMotionId = 8;
    jump->initJumpSpeed = jump->nextSpeedY;
    jump->jumpAccel = 0.0f;
    jump->param_3 = mp->position.y;
    jump->param_4 = mp->jumpDistanceXZ;
}

void fn_8017315C(MarioWork * mp)
{
    f32 speed, accel, param3, param4;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        fn_801730C4();
        mp->subMotionId = 0;
        mp->jumpDistanceXZ = 0.0f;
        mp->motTime = 0.0f;
        mp->miscFlags |= 0x20000000;
        mp->motTempS[0] = 0;
    }
    f32 delta = fn_801213F4();
    if ((mp->flags & 0x10000) && (mp->subMotionId >= 8 || mp->jumpDistanceXZ >= 50.0f) &&
        (!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & MARIO_FLAG_MOVE_POS))
        fn_80148134(mp, fn_801508B0() ? 2 : 1, true);

    switch (mp->subMotionId)
    {
        case 0:
            mp->motTime += delta;
            if (mp->motTime >= 3.0f)
            {
                mp->subMotionId = 4;
                speed = springParam(0);
                accel = springParam(1);
                param3 = springParam(2);
                param4 = springParam(3);
                if (!fn_80150A88())
                {
                    speed *= 0.5f;
                    accel *= 0.5f;
                    param3 *= 0.5f;
                    param4 *= 0.5f;
                    mp->motTempF[6] = 50.0f;
                }
                else
                {
                    spsndSFXOn_3D("SFX_MOBJ_JUMPSTAND1_BIG1", &mp->position);
                    if (mp->hitObjJumpFrom != NULL && (hitGetAttr(mp->hitObjJumpFrom) & 0x100000))
                    {
                        fn_8009EF5C(0, mp->position.x, mp->position.y, mp->position.z);
                        mp->motTempS[0] = 1;
                        speed = springParam(0);
                        accel = springParam(1);
                        param3 = springParam(2);
                        param4 = springParam(3);
                        playSpringVoice(mp);
                    }
                }
                marioSetJumpParaDirect(speed, accel, param3, param4);
                if (mp->unknown_0x3ac == 3)
                    mp->unknown_0x3ac = 0;
                if (mp->unknown_0x3ac != 1)
                {
                    if (mp->caught.npc != NULL)
                    {
                        mp->unknown_0x3ac = 2;
                        marioChgPose("N_7");
                    }
                    else if (mp->miscFlags & 0x800000)
                        marioChgPose("S_1");
                    else
                        marioChgPose("J_1B");
                }
            }
            break;

        case 4:
            fn_80143A04(&mp->jumpFallPara);
            mp->position.y += mp->jumpFallPara.speedY;
            mp->jumpDistanceXZ = mp->jumpFallPara.jumpFallYDifference;
            fn_801443F0(&mp->jumpFallPara);
            if (mp->jumpFallPara.nextJumpAccel < 0.0f)
                mp->subMotionId = 6;
            break;

        case 6:
        {
            f32 distance = mp->jumpFallPara.nextSpeedY * delta;
            mp->position.y += distance;
            mp->jumpDistanceXZ += distance;
            if (mp->jumpDistanceXZ >= mp->motTempF[6] * springParam(9))
                startSpringDeceleration(mp);
            if (mp->jumpFallPara.nextSpeedY <= 0.0f)
                startSpringDeceleration(mp);
            break;
        }

        case 8:
        {
            MarioJumpFallPara & jump = mp->jumpFallPara;
            s32 previous = (s32) jump.jumpAccel;
            jump.jumpAccel += delta;
            s32 current = (s32) jump.jumpAccel;
            s32 frames = current - previous;
            while (frames != 0)
            {
                jump.initJumpSpeed += (-1.0f - jump.initJumpSpeed) * springParam(8);
                jump.param_3 += jump.initJumpSpeed;
                jump.param_4 += jump.initJumpSpeed;
                frames--;
                if (jump.initJumpSpeed <= 0.0f)
                    frames = 0;
            }
            if (jump.initJumpSpeed > 0.0f)
            {
                speed = jump.initJumpSpeed + (-1.0f - jump.initJumpSpeed) * springParam(8);
                jump.nextSpeedY = speed * (jump.jumpAccel - (s32) jump.jumpAccel);
                mp->position.y = jump.param_3 + jump.nextSpeedY;
                mp->jumpDistanceXZ = jump.param_4 + jump.nextSpeedY;
            }
            else
            {
                mp->position.y = jump.param_3;
                mp->jumpDistanceXZ = jump.param_4;
                jump.nextSpeedY = -1.0f;
            }
            if (jump.nextSpeedY <= 0.0f)
            {
                if (mp->caught.npc != NULL)
                    marioChgPose("N_8");
                else if (mp->unknown_0x3ac != 3)
                {
                    if (mp->miscFlags & 0x800000)
                        marioChgPose("S_1");
                    else
                        marioChgPose("J_1C");
                }
                fn_8014F7C4();
                speed = springParam(4);
                accel = springParam(5);
                param3 = springParam(6);
                param4 = springParam(7);
                marioSetJumpParaDirect(speed, accel, param3, param4);
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                mp->lastFallPeakPos = mp->position;
                mp->subMotionId = 20;
            }
            break;
        }

        case 20:
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
                mp->subMotionId = 30;
            break;
    }
    mp->airTimer += fn_801213F4();
}

void fn_80173BA0(MarioWork * mp)
{
    if (mp->subMotionId == 6 || mp->subMotionId == 8)
    {
        MarioJumpFallPara * jump = &mp->jumpFallPara;
        if (jump->nextSpeedY > 0.0f)
            jump->nextSpeedY *= 0.5f;
        f32 accel = springParam(5);
        f32 param3 = springParam(6);
        f32 param4 = springParam(7);
        marioSetJumpParaDirect(jump->nextSpeedY, accel, param3, param4);
    }
}

bool fn_80173CAC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPRING)
        return true;
    if (mp->subMotionId == 6 || mp->subMotionId == 8)
        return false;
    return true;
}

void fn_80173D00(MarioWork * mp);
f32 fn_8014F884();
f32 fn_801185A4();
f32 fn_80118564();
HitObj * fn_80137C4C(f32 * distance, Vec3 origin, f32 angle, f32 reach);

static inline f32 roundHeading(const f32 * value)
{
    return (s32) (1000.0f * *value + (*value >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
}

static inline f32 switchSpeedFactor(f32 speed)
{
    if (speed < fn_801185A4())
    {
        if (speed > fn_80118564())
        {
            f32 t = (speed - fn_80118564()) / (fn_801185A4() - fn_80118564());
            f32 factor = 480.0f + 1440.0f * t;
            if (factor > 1440.0f)
                factor = 1440.0f;
            return factor;
        }
        else
        {
            f32 factor = 480.0f * (speed / fn_80118564());
            if (factor > 480.0f)
                factor = 480.0f;
            return factor;
        }
    }
    return 1440.0f;
}

static inline f32 switchDirection(MobjEntry * object)
{
    Vec3 player;
    Vec3 center;
    marioGravityDotProduct(&marioGetPtr()->position, &player);
    marioGravityDotProduct(&object->pos, &center);
    if (!marioCheck3d())
    {
        if (player.x == center.x)
            return fn_8014F884();
        return angleABf(center.x, 0.0f, player.x, 0.0f);
    }
    if (player.x == center.x && player.z == center.z)
        return fn_8014F884();
    return angleABf(center.x, center.z, player.x, player.z);
}

static inline void advanceJump(MarioWork * mp, Vec3 * step)
{
    PSVECScale(&mp->gravUnitUp, step, mp->jumpFallPara.speedY);
    PSVECAdd(&mp->position, step, &mp->position);
}

void fn_80173D00(MarioWork * mp)
{
    Vec3 step;
    if (mp->trigFlags & 1)
    {
        f32 distance;
        if (mp->character != PLAYER_BOWSER)
        {
            if (mp->flags & MARIO_FLAG_BG_MODE)
                distance = 14.0f + 0.5f * fn_80130D24();
            else
                distance = 35.0f + 0.5f * fn_80130D24();
        }
        else if (mp->flags & MARIO_FLAG_BG_MODE)
            distance = 10.0f + fn_80130D24();
        else
            distance = 30.0f + fn_80130D24();
        mp->trigFlags &= ~1;
        mp->flags |= 0x80;
        mp->miscFlags |= 0x20000000;
        fn_801730C4();
        if (mp->miscFlags & 0x800000)
            marioChgPose("S_1");
        else
            marioChgPose("J_1B");
        f32 x, z, sine, cosine;
        if (mp->hitObjJumpFrom != NULL)
        {
            if (hitGetAttr(mp->hitObjJumpFrom) & 0x80000000)
            {
                MobjEntry * object = mp->hitObjJumpFrom->owner.mobj;
                mp->directionView = switchDirection(object);
                x = object->pos.x;
                z = object->pos.z;
                f32 wall;
                if (fn_80137C4C(&wall,
                                (Vec3) {x, object->pos.y + 0.5f * mp->hitboxHeight, z},
                                mp->directionView, 5.0f * fn_80130D24()))
                {
                    if (wall >= 0.0f && wall <= distance)
                    {
                        mp->unknown_0x3c8 = mp->unknown_0x3c4 = mp->directionWorld =
                            mp->directionView = fn_8014F9F4(180.0f + mp->directionView);
                    }
                }
                sincosf(mp->directionView, &sine, &cosine);
                sine = roundHeading(&sine);
                cosine = roundHeading(&cosine);
                x = object->pos.x + sine * distance;
                z = marioCheck3d() == 1 ? object->pos.z + cosine * distance : mp->position.z;
                mp->motTime = 20.0f;
                mp->xzSpeed = distABf(mp->position.x, mp->position.z, x, z) / mp->motTime;
                mp->directionWorld = mp->directionView;
                mp->unknown_0x3c4 = mp->directionView;
                mp->unknown_0x3c8 = mp->directionView;
            }
        }
        else
        {
            f32 angle = fn_8014F9F4(180.0f + mp->directionView);
            sincosf(angle, &sine, &cosine);
            x = mp->position.x + sine * distance;
            z = marioCheck3d() == 1 ? mp->position.z + cosine * distance : mp->position.z;
            mp->directionView = angle;
            mp->directionWorld = angle;
            mp->unknown_0x3c4 = angle;
            mp->unknown_0x3c8 = angle;
            mp->motTime = 20.0f;
            mp->xzSpeed = distABf(mp->position.x, mp->position.z, x, z) / mp->motTime;
        }
        mp->motTempF[4] = mp->xzSpeed;
        mp->miscFlags |= 0x10000000;
        mp->subMotionId = 0;
    }

    switch (mp->subMotionId)
    {
        case 0:
            mp->motTime -= fn_801213F4();
            fn_80143A04(&mp->jumpFallPara);
            if (mp->jumpFallPara.jumpFallPhase >= mp->jumpFallPara.maxJumpFallPhase)
            {
                if (mp->miscFlags & 0x800000)
                    marioChgPose("S_1");
                else
                    marioChgPose("J_1C");
                fn_8014F7C4();
                advanceJump(mp, &step);
                marioSetFallPara();
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                mp->lastFallPeakPos = mp->position;
                mp->subMotionId = 10;
            }
            else
                advanceJump(mp, &step);
            mp->xzSpeed = mp->motTempF[4];
            mp->xzSpeedFactor = switchSpeedFactor(mp->xzSpeed);
            break;

        case 10:
            mp->xzSpeed = mp->motTempF[4];
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
            {
                mp->xzSpeed -= 0.1f;
                if (mp->xzSpeed < 0.0f)
                    mp->xzSpeed = 0.0f;
                mp->xzSpeedFactor = switchSpeedFactor(mp->xzSpeed);
                mp->subMotionId = 20;
            }
            break;
    }
    mp->airTimer += fn_801213F4();
}

void fn_80174408(MarioWork * mp)
{
    mp->miscFlags &= ~0x10000000;
}

void motJumpPlaySfx()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x40000000)
        spsndSFXOn_3D("SFX_P_STAR_JUMP1", &mp->position);
    else if (pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        if (mp->motionId != MOT_BOUNCE)
            spsndSFXOn_3D("SFX_P_PIKYO_JUMP1", &mp->position);
    }
    else
    {
        switch (mp->character)
        {
            case PLAYER_MARIO:
                spsndSFXOn_3D("SFX_P_MARIO_JUMP1", &mp->position);
                break;
            case PLAYER_PEACH:
                spsndSFXOn_3D("SFX_P_PEACH_JUMP1", &mp->position);
                break;
            case PLAYER_BOWSER:
                spsndSFXOn_3D("SFX_P_KOOPA_JUMP1", &mp->position);
                break;
            case PLAYER_LUIGI:
                spsndSFXOn_3D("SFX_P_LUIGI_JUMP1", &mp->position);
                break;
        }
    }
}

static inline s32 jumpVoiceIndex(s32 roll)
{
    if (roll < 2500)
        return 0;
    if (roll < 5000)
        return 1;
    if (roll < 7500)
        return 2;
    return 3;
}

void motJumpNpcPlaySfx()
{
    MarioWork * mp = marioGetPtr();
    s32 roll = irand(10000);
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        s32 index = jumpVoiceIndex(roll);
        spsndSFXOn_3D(lbl_803E8AF8[mp->character][index], &mp->position);
    }
}

void fn_801745D8(MarioWork * mp);
void fn_8012E99C();
void fn_8012EA44();
s32 fn_80147D7C();
BOOL fn_80151534();
BOOL fn_801461FC();

// The compiler still inlines motJumpNpcPlaySfx here in this build.
void fn_801745D8(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags |= 0x80000;
        mp->flags &= ~0x80;
        mp->motTime = 2.0f;
        mp->subMotionId = 10;
        fn_801730C4();
        if (mp->motionId == MOT_BOUNCE)
        {
            if (mp->curStylishXp > 0)
            {
                fn_8012E99C();
                mp->dispFlags &= ~0x8000;
            }
            else
                fn_8012EA44();
            if (mp->unknown_0x3ac == 4)
                mp->unknown_0x3ac = 0;
        }
        if (mp->caught.npc != NULL)
        {
            mp->unknown_0x3ac = 2;
            marioChgPose("N_7");
        }
        else if (mp->unknown_0x3ac != 3)
        {
            if (mp->miscFlags & 0x800000)
                marioChgPose("S_1");
            else
                marioChgPose("J_1B");
        }
        if (mp->motionId == MOT_BOUNCE && mp->curStylishXp > 0)
            motJumpNpcPlaySfx();
        if (mp->character != PLAYER_BOWSER || mp->prevMotionId != MOT_THUDLEY_AIR ||
            mp->motionId != MOT_BOUNCE)
            motJumpPlaySfx();
        if (mp->airTimer == 0.0f && mp->prevMotionId != MOT_JABARA)
            mp->airStartPos = mp->position;
        mp->trigFlags &= ~0x10000;
        mp->trigFlags |= 0x80000;
    }
    if (fn_80145DFC())
        return;
    if ((mp->miscFlags & 0x800000) &&
        (mp->character == PLAYER_PEACH || mp->character == PLAYER_BOWSER) && fn_80147D7C())
        return;
    if ((!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & MARIO_FLAG_MOVE_POS))
    {
        s32 mode = fn_801508B0() ? 2 : 1;
        if (mp->motionId != MOT_JUMP_EVT)
            fn_80148134(mp, mode, true);
    }
    mp->airTimer += fn_801213F4();
    mp->miscFlags &= ~0x80;
    if (mp->character == PLAYER_LUIGI && fn_80151534())
        mp->miscFlags |= 0x80;
}

void fn_801748A8(MarioWork * mp);

void fn_801748A8(MarioWork * mp)
{
    if (mp->motionId != MOT_FALL)
    {
        mp->miscFlags &= ~MARIO_MISC_FLAG_WATER_JUMP;
        mp->miscFlags &= ~0x80;
    }
    mp->trigFlags &= ~0x10000;
    mp->miscFlags &= ~0x20000;
    mp->miscFlags &= ~0x2000000;
}

void fn_801748E4(MarioWork * mp)
{
    Vec3 pos;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags |= 0x40000 | 0x80;
        marioClearJumpPara(&mp->jumpFallPara);
        mp->motTime = 3.0f;
        f32 height = PSVECDotProduct(&mp->gravUnitUp, &mp->position);
        mp->jumpFallPara.nextSpeedY = (mp->unknown_0x1ac - height) / mp->motTime;
        mp->subMotionId = 0;
    }
    switch (mp->subMotionId)
    {
        case 0:
            PSVECScale(&mp->gravUnitUp, &pos, mp->jumpFallPara.nextSpeedY * fn_801213F4());
            PSVECAdd(&mp->position, &pos, &mp->position);
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
            {
                pos.x = PSVECDotProduct(&mp->gravUnitRight, &mp->position);
                pos.z = PSVECDotProduct(&mp->gravUnitForward, &mp->position);
                pos.y = mp->unknown_0x1ac;
                marioApplyGravity(&pos, &mp->position);
                mp->flags &= ~(0x40 | 0x80);
                mp->flags &= ~0x40000;
                if (mp->flags & 0x100000)
                    fn_801759D0();
                else if (mp->dispFlags & 0x1000000)
                    marioChgMot2(MOT_SLIT);
                else
                    fn_80111F44();
            }
            break;
    }
}

void fn_80174A30(MarioWork * mp)
{
    mp->flags &= ~(0x40000 | 0x40);
    mp->flags &= ~0x80;
}

void fn_80174A4C(MarioWork * mp);

void fn_80174A4C(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0x10000;
        mp->flags |= 0x20000;
        if ((u32) mp->sfxIds[1] != 0xffffffff)
        {
            spsndSFXOff(mp->sfxIds[1]);
            mp->sfxIds[1] = -1;
        }
        mp->subMotionId = 0;
        if (mp->motionId != MOT_11)
        {
            if (!(mp->dispFlags & 0x8000))
            {
                if (mp->caught.npc != NULL)
                    marioChgPose("N_8");
                else if (mp->unknown_0x3ac != 3)
                {
                    if (mp->miscFlags & 0x800000)
                        marioChgPose("S_1");
                    else
                        marioChgPose("J_1C");
                }
            }
        }
        else
            mp->flags |= 0x80;
        if (mp->airTimer == 0.0f)
        {
            if (mp->prevMotionId != MOT_GLIDE)
                mp->airStartPos = mp->position;
            mp->lastGroundSpeed = mp->xzSpeed;
            mp->flags |= 0x80000;
        }
        mp->lastFallPeakPos = mp->position;
        if ((u32) mp->sfxIds[1] == 0xffffffff && mp->jumpPeakAirTime == 0.0f &&
            mp->position.y - mp->shadowY > 50.0f)
            mp->sfxIds[1] = spsndSFXOn_3D("SFX_P_MARIO_FALL1", &mp->position);
    }
    if (fn_80145DFC())
        return;
    if ((mp->miscFlags & 0x800000) &&
        (mp->character == PLAYER_PEACH || mp->character == PLAYER_BOWSER) && fn_80147D7C())
        return;
    if (fn_801461FC())
        return;
    switch (mp->subMotionId)
    {
        case 0:
            if (mp->position.y <= mp->lastJumpStartEndPos.y)
                mp->subMotionId = 10;
            break;
    }
    mp->airTimer += fn_801213F4();
    mp->miscFlags &= ~0x80;
    if (mp->motionId != MOT_11 && mp->character == PLAYER_LUIGI && fn_80151534())
        mp->miscFlags |= 0x80;
}

void fn_80174CB0(MarioWork * mp)
{
    if ((u32) mp->sfxIds[1] != 0xffffffff)
    {
        spsndSFXOff(mp->sfxIds[1]);
        mp->sfxIds[1] = -1;
    }
    mp->miscFlags &= ~MARIO_MISC_FLAG_WATER_JUMP;
    mp->miscFlags &= ~0x80;
}

void fn_80174D08(MarioWork * mp);
void fn_80174F7C(MarioWork * mp);

static inline void removePreFallBalloon()
{
    EffEntry * effect = effNameToPtr("prefall_bal");
    if (effect != NULL)
        effSoftDelete(effect);
}

static inline void stopPreFallSound(MarioWork * mp)
{
    if (spsndSFX_chk(mp->motTempS[0]))
        spsndSFXOff(mp->motTempS[0]);
    mp->motTempS[0] = -1;
}

void fn_80174D08(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->flags |= 0x100;
        mp->pivotPoint = (Vec3) {0, 0, 0};
        mp->axisRotation = (Vec3) {0, 0, 0};
        marioChgPose("D_5");
        mp->motTime = 0.0f;
        marioDropCatch();
        EffEntry * balloon = fn_800C9AD4(4, NULL);
        effSetName(balloon, "prefall_bal");
        mp->motTempS[0] = -1;
        if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
        {
            // Both character change paths check the player ID before applying it.
            const char * sound;
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    sound = "SFX_P_MARIO_3D2D_BATABATA1";
                    break;
                case PLAYER_PEACH:
                    sound = "SFX_P_PEACH_3D2D_BATABATA1";
                    break;
                case PLAYER_BOWSER:
                    sound = "SFX_P_KOOPA_3D2D_BATABATA1";
                    break;
                case PLAYER_LUIGI:
                    sound = "SFX_P_LUIGI_3D2D_BATABATA1";
                    break;
            }
            mp->motTempS[0] = spsndSFXOn_3D(sound, &mp->position);
        }
    }
    mp->motTime += fn_801213F4();
    if (mp->motTime > 60.0f)
    {
        removePreFallBalloon();
        stopPreFallSound(mp);
        mp->flags &= ~0x100;
        marioChgMot(MOT_FALL);
        marioSetFallPara();
    }
    else if (marioEndMotIfJump())
    {
        removePreFallBalloon();
        stopPreFallSound(mp);
        mp->flags &= ~0x100;
        if (fn_801508B0())
        {
            mp->xzSpeed = marioGetDashSpd();
            mp->directionView = mp->unknown_0x3c4 = mp->unknown_0x3c8 = mp->stickDirection;
            mp->xzSpeedFactor = 1440.0f;
        }
        else if (!mp->stickLateralMagnitude)
        {
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
        }
        else
        {
            mp->xzSpeed = marioGetWalkSpd();
            mp->directionView = mp->unknown_0x3c4 = mp->unknown_0x3c8 = mp->stickDirection;
            mp->xzSpeedFactor = 480.0f;
        }
    }
}

void fn_80174F7C(MarioWork * mp)
{
    removePreFallBalloon();
    if (!(mp->trigFlags & 1))
        stopPreFallSound(mp);
    mp->flags &= ~0x100;
}

void fn_8017532C(MarioWork * mp);

void fn_80175D44();
void fn_80174FF8(MarioWork * mp);

void fn_80174FF8(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags |= 0x80000;
        fn_80175D44();
        mp->motTime = 2.0f;
        mp->subMotionId = 0;
        mp->motTempF[0] = 0.0f;
        fn_801730C4();
        if (mp->dispDirectionCurrent >= 90.0f && mp->dispDirectionCurrent <= 270.0f)
            mp->dispDirectionTarget = mp->dispDirectionCurrent = 180.0f;
        else
            mp->dispDirectionTarget = mp->dispDirectionCurrent = 0.0f;
        if (mp->trigFlags & 0x40000)
            marioChgPose("D_3");
        else
            marioChgPose("D_2");
        mp->trigFlags &= ~0x40000;
        if (mp->airTimer == 0.0f)
            mp->airStartPos = mp->position;
        mp->miscFlags |= 0x10000000;
        mp->trigFlags &= ~0x10000;
        mp->dispFlags |= 0x100;
        mp->flags |= 0x80;
        mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
    }
    if (fn_801508B0() && mp->motTempF[0] < 60.0f)
    {
        mp->motTempF[0] += fn_801213F4();
        if (mp->motTempF[0] >= 60.0f)
            mp->miscFlags &= ~0x10000000;
    }
    switch (mp->subMotionId)
    {
        case 0:
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
                mp->subMotionId = 10;
            break;

        case 10:
            mp->airTimer += fn_801213F4();
            if (mp->hitObjRide != NULL)
            {
                mp->hitObjJumpFrom = mp->hitObjRide;
                mp->airTimer = 0.0f;
                mp->xzSpeed *= 0.5f;
                mp->hitObjRide = NULL;
                marioSetJumpParaDirect(2.0f, -0.21f, 0.0f, 0.0f);
                mp->flags &= ~0x20000;
                mp->flags |= 0x10000 | 0x80;
                mp->subMotionId = 20;
            }
            break;

        case 20:
            mp->airTimer += fn_801213F4();
            if (mp->hitObjRide != NULL)
            {
                mp->xzSpeed = 0.0f;
                mp->xzSpeedFactor = 0.0f;
                mp->airTimer = 0.0f;
                if (!(mp->miscFlags & 0x40000))
                    marioSetInvincibility(75.0f, 2);
                mp->miscFlags &= ~0x40000;
                if (mp->invincibilityTimer > 0.0f)
                    mp->dispFlags |= 0x4000;
                marioChgMot(MOT_STAY);
            }
            break;
    }
}

void fn_8017532C(MarioWork * mp)
{
    mp->miscFlags &= ~(MARIO_MISC_FLAG_SWIM | 0x10000000);
    mp->dispFlags &= ~0x100;
    marioAdjustMoveDir();
    mp->flags &= ~0x80;
    mp->trigFlags &= ~0x10000;
    mp->miscFlags &= ~0x40000;
}

extern const char * lbl_803E8B38[4];
void fn_80175394();

void fn_80175394()
{
    MarioWork * mp = marioGetPtr();
    s32 roll = irand(10000);
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        s32 index = jumpVoiceIndex(roll);
        spsndSFXOn_3D(lbl_803E8B38[index], &mp->position);
    }
}

bool fn_8015150C();
s32 fn_801213BC(HitObj * hit);
void fn_80175434(MarioWork * mp);
void fn_801757FC();

static inline void setGlideVelocity(MarioWork * mp)
{
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    marioSetJumpParaDirect(-0.02f, -0.013f, 0.0f, 0.0f);
    mp->flags |= 0x20000;
}

static inline void setGlidePose(MarioWork * mp)
{
    marioChgPose("J_2B");
    mp->subMotionId = 10;
    mp->motTime = 0.0f;
}

// The compiler still inlines fn_80175394 here in this build.
void fn_80175434(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->axisRotation = (Vec3) {0, 0, 0};
        mp->pivotPoint = (Vec3) {0, 0, 0};
        mp->subMotionId = 0;
        mp->airTimer = 0.0f;
        mp->motTempF[5] = 0.0f;
        mp->motTime = 6.0f;
        if (mp->posLockTimer <= 0.0f)
        {
            marioChgPose("J_2A");
            spsndSFXOn_3D("SFX_P_PEACH_FLOAT1", &mp->position);
        }
        mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
        return;
    }
    if (mp->posLockTimer > 0.0f)
        return;
    if (fn_80145DFC())
        return;
    if (marioChkKey() && marioCtrlOnChk() && !(mp->flags & MARIO_FLAG_MOVE_POS))
        fn_80148134(mp, fn_801508B0() ? 2 : 1, true);
    if (mp->subMotionId < 30 && mp->hitObjRide != NULL)
    {
        if (strcmp(mp->curPoseName, "J_2C") == 0)
            mp->subMotionId = 31;
        else
            mp->subMotionId = 30;
    }
    if (mp->hitObjRide != NULL && fn_801213BC(mp->hitObjRide) == 2)
    {
        marioChgMot(MOT_BOTTOMLESS);
        return;
    }
    switch (mp->subMotionId)
    {
        case 0:
            mp->motTime -= fn_801213F4();
            if (mp->motTime > 0.0f)
                break;
            fn_80175394();
            setGlideVelocity(mp);
            setGlidePose(mp);
            break;

        case 10:
        {
            f32 previous = mp->motTime;
            mp->motTime += fn_801213F4();
            if (mp->motTime >= 80.0f)
                mp->motTime -= 80.0f;
            if ((previous < 1.0f && mp->motTime >= 1.0f) ||
                (previous < 41.0f && mp->motTime >= 41.0f))
                spsndSFXOn_3D("SFX_P_PEACH_FLOAT2", &mp->position);
            if (!fn_8015150C())
            {
                marioChgPose("J_2C");
                mp->subMotionId = 20;
            }
            break;
        }

        case 20:
            if (marioIsAnimFinished())
            {
                marioChgMot(MOT_FALL);
                marioSetFallPara();
            }
            break;

        case 30:
            marioChgPose("J_2D");
            mp->subMotionId++;
            break;

        case 31:
            if (marioIsAnimFinished())
            {
                if (mp->xzSpeedFactor <= 0.0f)
                    marioChgMot(MOT_STAY);
                else
                    marioChgMot(MOT_WALK);
            }
            break;
    }
}

void fn_80151800();
void fn_801757C0(MarioWork * mp);

void fn_801757C0(MarioWork * mp)
{
    if (mp->hitObjRide == NULL)
        mp->unknown_0x148c = 12.0f;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
    mp->modelTranslation.y = 0.0f;
    if (mp->subMotionId < 20)
        fn_80151800();
}

void fn_801757FC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GLIDE)
        return;
    if (mp->trigFlags & 1)
        return;
    if (mp->subMotionId <= 10)
    {
        if (mp->subMotionId == 0)
            setGlideVelocity(mp);
        setGlidePose(mp);
    }
    else if (mp->subMotionId == 20)
    {
        marioChgMot(MOT_FALL);
        marioSetFallPara();
    }
    else
        marioChgMot(MOT_STAY);
}

}
