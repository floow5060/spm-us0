/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <evt_cmd.h>
#include <spm/acdrv.h>
#include <spm/casedrv.h>
#include <spm/effdrv.h>
#include <spm/fairy.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/mobjdrv.h>
#include <spm/mot_walk.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

f32 fn_8011209C();
f32 fn_801120AC();

typedef struct
{
    f32 speed;
    f32 accel;
    f32 param3;
    f32 param4;
} JumpParams;

// The alternate table has four sets of three curves without the terminal fields.
typedef struct
{
    JumpParams jump;
    JumpParams fall;
    JumpParams fastJump;
} JumpCurves;
SIZE_ASSERT(JumpCurves, 0x30)

typedef struct
{
    JumpCurves curves;
    f32 unknown_0x30;
    f32 terminal;
    f32 thudleyTerminal;
} JumpDefaults;
SIZE_ASSERT(JumpDefaults, 0x3c)

extern JumpDefaults lbl_803E7448[4];
extern JumpDefaults lbl_803E75F8[];

extern JumpCurves lbl_803E7538[4];

void fn_80144478(MotionEntry * entry);
void fn_8014463C(MotionEntry * entry);
void fn_801446A8(MotionGroup * group);

static inline void initJump(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4)
{
    jump->initJumpSpeed = jump->nextSpeedY = speed;
    jump->jumpAccel = jump->nextJumpAccel = accel;
    jump->param_3 = jump->nextParam_3 = param3;
    jump->param_4 = jump->nextParam_4 = param4;
    jump->jumpFallPhase = 0.0f;
    jump->speedY = 0.0f;
    jump->jumpFallYDifference = 0.0f;
}

// The original single-precision coefficients are rounded decimal approximations.
static inline f32 jumpSpeed(f32 t, f32 speed, f32 accel, f32 p3, f32 p4)
{
    return speed + 0.1666667f * (t * (6.0f * accel + 3.0f * p3 + 2.0f * p4)) +
           0.5f * (t * (t * (p3 + p4))) + 0.1666667f * (t * (t * (p4 * t)));
}

static inline f32 jumpDistance(MarioJumpFallPara * jump, f32 t)
{
    return 0.0416667f * (t * (t * (t * (jump->param_4 * t))) +
                         t * (t * (t * (4.0f * jump->param_3 + 6.0f * jump->param_4))) +
                         t * (t * (12.0f * jump->jumpAccel + 12.0f * jump->param_3 +
                                   11.0f * jump->param_4)) +
                         t * (24.0f * jump->initJumpSpeed + 12.0f * jump->jumpAccel +
                              8.0f * jump->param_3 + 6.0f * jump->param_4));
}

void marioMotion()
{
    MarioWork * mp = marioGetPtr();
    fn_80130C14();
    mp->hitObjs2[0] = NULL;
    do
    {
        marioMotTbl[mp->motionId].mainFunc(mp);
    } while (mp->trigFlags & 1);
}

void marioChgMot(s32 nextMotionId)
{
    marioChgMotSub(nextMotionId, 1);
}

void marioChgMotSub(s32 motionId, s32 runDelete)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x10000000)
        return;

    if ((mp->prevMotionId == MOT_THUDLEY_AIR || mp->prevMotionId == MOT_THUDLEY_LAND) &&
        (mp->dispFlags & 4))
        mp->dispFlags &= ~4;

    if ((mp->miscFlags & 0x100) && (u32) motionId <= 2)
    {
        Vec3 offset;
        f32 distance = PSVECDotProduct(&mp->gravUnitUp, &mp->hitPartOffsets[0]);
        PSVECScale(&mp->gravUnitUp, &offset, distance);
        PSVECAdd(&mp->position, &offset, &mp->position);
    }

    mp->prevMotionId = mp->motionId;
    mp->motionId = (u16) motionId;
    if (runDelete)
    {
        if (marioMotTbl[mp->prevMotionId].deleteFunc != NULL)
            marioMotTbl[mp->prevMotionId].deleteFunc(mp);
    }
    else if (mp->prevMotionId == MOT_JABARA)
    {
        if (marioMotTbl[mp->prevMotionId].deleteFunc != NULL)
            marioMotTbl[mp->prevMotionId].deleteFunc(mp);
    }
    mp->trigFlags |= 1;
}

void marioChgMot2(s32 motionId)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x10000000)
        return;
    mp->prevMotionId = mp->motionId;
    mp->motionId = (u16) motionId;
    mp->trigFlags &= ~1;
    if (marioMotTbl[mp->prevMotionId].deleteFunc != NULL)
        marioMotTbl[mp->prevMotionId].deleteFunc(mp);
}

void marioClearJumpPara(MarioJumpFallPara * jump)
{
    memset(jump, 0, sizeof(*jump));
}

void fn_80142AD4(f32 * speed, f32 * accel, f32 * param3, f32 * param4)
{
    f32 scale = 0.48f;
    *speed = *speed * scale;
    *accel *= 0.75f;
    *param3 *= 0.75f;
    *param4 *= 0.75f;
}

// NOT_DECOMPILED marioSetJumpPara
// NOT_DECOMPILED marioSetFallPara

f32 fn_801435D4()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->motionId)
    {
        case MOT_SWIM:
            return fn_8011209C();
        default:
            return lbl_803E7448[mp->character].unknown_0x30;
    }
}

// US0 keeps the shared terminal-velocity lookup out of line in both jump setters.
#pragma dont_inline on
f32 fn_80143628()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->motionId)
    {
        case MOT_SWIM:
            return fn_801120AC();
        case MOT_FIRE:
            if (mp->miscFlags & 0x100)
                return fn_801120AC();
            return lbl_803E7448[mp->character].terminal;
        case MOT_BOTTOMLESS:
        case MOT_HAZARD_RESPAWN_UNUSED:
        case MOT_HAZARD_RESPAWN:
            return -10.0f;
        case MOT_JABARA:
            return -6.0f;
        case MOT_THUDLEY_AIR:
            if (mp->miscFlags & 0x100)
                return lbl_803E75F8[mp->character].thudleyTerminal;
            return lbl_803E7448[mp->character].thudleyTerminal;
        default:
            if (mp->miscFlags & 0x100)
                return fn_801120AC();
            return lbl_803E7448[mp->character].terminal;
    }
}

// NOT_DECOMPILED fn_80143764

#pragma dont_inline reset

void fn_801437E8(MarioJumpFallPara * jump)
{
    f32 previous = jump->jumpFallYDifference;
    f32 phase = jump->jumpFallPhase;
    f32 next = jump->jumpFallPhase + fn_801213F4();
    jump->jumpFallPhase = next;
    if (phase > jump->maxJumpFallPhase)
    {
        f32 elapsed = fn_801213F4();
        jump->nextSpeedY = jump->terminalVelocity;
        jump->jumpFallYDifference += jump->terminalVelocity * elapsed;
    }
    else if (next > jump->maxJumpFallPhase)
    {
        f32 distance = jumpDistance(jump, jump->maxJumpFallPhase);
        f32 speed = jump->terminalVelocity;
        f32 remaining = next - jump->maxJumpFallPhase;
        jump->nextSpeedY = speed;
        jump->jumpFallYDifference = distance + speed * remaining;
    }
    else
    {
        jump->jumpFallYDifference = jumpDistance(jump, jump->jumpFallPhase);
        jump->nextSpeedY = jumpSpeed(jump->jumpFallPhase, jump->initJumpSpeed, jump->jumpAccel,
                                     jump->param_3, jump->param_4);
    }
    jump->speedY = jump->jumpFallYDifference - previous;
}

f32 fn_80143A04(MarioJumpFallPara * jump)
{
    f32 previous = jump->jumpFallYDifference;
    jump->jumpFallPhase += fn_801213F4();
    if (jump->jumpFallPhase >= jump->maxJumpFallPhase)
        jump->jumpFallYDifference = jumpDistance(jump, jump->maxJumpFallPhase);
    else
        jump->jumpFallYDifference = jumpDistance(jump, jump->jumpFallPhase);
    jump->speedY = jump->jumpFallYDifference - previous;
    return jump->speedY;
}

// NOT_DECOMPILED marioCalcFramesToPeak
// NOT_DECOMPILED marioCalcFramesToTerminalVel

f32 marioSetJumpParaDirect(f32 speed, f32 accel, f32 param3, f32 param4)
{
    MarioWork * mp = marioGetPtr();
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    f32 frames;
    if (speed > 0.0f)
    {
        initJump(jump, speed, accel, param3, param4);
        jump->maxJumpFallPhase = frames = marioCalcFramesToPeak(speed, accel, param3, param4);
    }
    else
    {
        f32 terminal = fn_80143628();
        initJump(jump, speed, accel, param3, param4);
        frames = marioCalcFramesToTerminalVel(speed, accel, param3, param4, terminal);
        jump->maxJumpFallPhase = frames;
        jump->terminalVelocity = terminal;
    }
    return frames;
}

void fn_80144228(f32 speed, f32 accel, f32 param3, f32 param4)
{
    MarioWork * mp = marioGetPtr();
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    if (speed > 0.0f)
        initJump(jump, speed, accel, param3, param4);
    else
    {
        f32 terminal = fn_80143628();
        initJump(jump, speed, accel, param3, param4);
        jump->terminalVelocity = terminal;
    }
}

void fn_80144318(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4)
{
    initJump(jump, speed, accel, param3, param4);
    jump->maxJumpFallPhase = marioCalcFramesToPeak(speed, accel, param3, param4);
}

void fn_80144378(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4,
                 f32 terminal)
{
    initJump(jump, speed, accel, param3, param4);
    jump->maxJumpFallPhase = marioCalcFramesToTerminalVel(speed, accel, param3, param4, terminal);
    jump->terminalVelocity = terminal;
}

void fn_801443F0(MarioJumpFallPara * jump)
{
    f32 t = jump->jumpFallPhase;
    jump->nextParam_3 = jump->param_4 * t + jump->param_3;
    jump->nextParam_4 = jump->param_4;
    jump->nextJumpAccel = jump->param_3 * t + jump->jumpAccel +
                          0.5f * ((1.0f + t) * (jump->param_4 * t));
    jump->nextSpeedY = jumpSpeed(t, jump->initJumpSpeed, jump->jumpAccel,
                                  jump->param_3, jump->param_4);
}

void fn_80144478(MotionEntry * entry)
{
    MarioWork * mp = marioGetPtr();
    JumpCurves * curves = mp->unknown_0x248 == 1.0f ? &lbl_803E7448[0].curves : &lbl_803E7538[0];
    f32 speed, accel, param3, param4;
    if (mp->xzSpeedFactor > 480.0f)
    {
        f32 t = (mp->xzSpeedFactor - 480.0f) / 960.0f;
        speed = curves->jump.speed + t * (curves->fastJump.speed - curves->jump.speed);
        accel = curves->jump.accel + t * (curves->fastJump.accel - curves->jump.accel);
        param3 = curves->jump.param3 + t * (curves->fastJump.param3 - curves->jump.param3);
        param4 = curves->jump.param4 + t * (curves->fastJump.param4 - curves->jump.param4);
    }
    else
    {
        speed = curves->jump.speed;
        accel = curves->jump.accel;
        param3 = curves->jump.param3;
        param4 = curves->jump.param4;
    }
    fn_80144318(&entry->jump, speed, accel, param3, param4);
}

void fn_80144570(MotionEntry * entry)
{
    MarioWork * mp = marioGetPtr();
    JumpCurves * curves = mp->unknown_0x248 == 1.0f ? &lbl_803E7448[0].curves : &lbl_803E7538[0];
    f32 speed = curves->fall.speed;
    f32 accel = curves->fall.accel;
    f32 param3 = curves->fall.param3;
    f32 param4 = curves->fall.param4;
    fn_80144378(&entry->jump, speed, accel, param3, param4, lbl_803E7448[0].terminal);
}

f32 fn_8014462C()
{
    return lbl_803E7448[0].terminal;
}

void fn_8014463C(MotionEntry * entry)
{
    fn_80144318(&entry->jump, 7.5f, -0.2f, -0.003f, 0.0f);
}

void fn_801446A8(MotionGroup * group)
{
    MotionEntry * entry = group->entries;
    for (s32 i = 0; i < group->count; i++, entry++)
    {
        if ((entry->flags & 1) && !(entry->flags & 0x40))
        {
            if (entry->flags & 0x10)
                fn_80143A04(&entry->jump);
            else if (entry->flags & 0x20)
                fn_801437E8(&entry->jump);
        }
    }
}

// NOT_DECOMPILED marioJump
BOOL fn_801508B0();
void fn_80148134(MarioWork * mp, s32 mode, BOOL arg);
BOOL fn_80150A88();
HitObj * fn_80135730(Vec3 * pos, f32 speed);
void fn_8014549C();

void marioFall()
{
    MarioWork * mp = marioGetPtr();
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    if (!(mp->flags & 0x10) && !marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y))
    {
        mp->flags |= 0x80;
        mp->xzSpeed += 0.1f * -mp->xzSpeed;
    }
    if (mp->motionId == MOT_THUDLEY_AIR || mp->motionId == MOT_THUDLEY_LAND)
        return;

    if (!(mp->miscFlags & 0x100000) && (!marioKeyOffChk() || !marioCtrlOffChk()) &&
        !(mp->flags & 0x10))
        fn_80148134(mp, fn_801508B0() ? 2 : 1, true);
    clear_hitobj_ride();
    if (!fn_80150A88() && !(mp->miscFlags & 0x20000000) && mp->prevMotionId != MOT_BOUNCE)
    {
        f32 speed = (mp->miscFlags & 0x100) ? -0.75f : -1.5f;
        if (mp->flags & MARIO_FLAG_BG_MODE)
            speed *= 0.47f;
        f32 t = jump->jumpFallPhase;
        // US0 evaluates the velocity before updating the three acceleration terms.
        jump->nextSpeedY = jump->initJumpSpeed +
                           0.1666667f * (t * (6.0f * jump->jumpAccel + 3.0f * jump->param_3 +
                                              2.0f * jump->param_4)) +
                           0.5f * (t * (t * (jump->param_3 + jump->param_4))) +
                           0.1666667f * (t * (t * (jump->param_4 * t)));
        jump->nextJumpAccel = jump->param_3 * t + jump->jumpAccel +
                              0.5f * ((1.0f + t) * (jump->param_4 * t));
        jump->nextParam_3 = jump->param_4 * t + jump->param_3;
        jump->nextParam_4 = jump->param_4;
        if (jump->nextSpeedY > speed)
            marioSetJumpParaDirect(speed, jump->nextJumpAccel, jump->nextParam_3,
                                   jump->nextParam_4);
    }

    if (!(mp->miscFlags & 0x4000000))
    {
        fn_801437E8(jump);
        Vec3 pos;
        HitObj * hit = fn_80135730(&pos, jump->speedY);
        if (hit != NULL)
        {
            mp->hitObjRide = hit;
            mp->hitObjJumpFrom = NULL;
            mp->position = pos;
        }
        else
        {
            Vec3 delta;
            PSVECScale(&mp->gravUnitUp, &delta, mp->jumpFallPara.speedY);
            PSVECAdd(&mp->position, &delta, &mp->position);
        }
        if (mp->hitObjRide != NULL)
            fn_8014549C();
    }
}

extern const char * lbl_803E7A28[18];
extern EvtScriptCode lbl_803E7A70[];
void fn_801452E8(HitObj * hit);

static inline bool allowLandingEvent(HitObj * hit)
{
    const char * model = mobjGetModelName(hit->owner.mobj);
    for (u32 i = 0; i < 18; i++)
    {
        if (strcmp(model, lbl_803E7A28[i]) == 0)
            return false;
    }
    return true;
}

void fn_801452E8(HitObj * hit)
{
    MarioWork * mp = marioGetPtr();
    u32 attr = hitGetAttr(hit);
    s32 amount;
    s32 duration;
    if ((attr & 0x80000000) && !allowLandingEvent(hit))
        return;
    if (attr & 0x100000)
        return;
    if (attr & 0x2000)
        return;

    if (mp->flags & 0x40000000)
    {
        amount = FLOAT(1.2f);
        duration = 100;
    }
    else if (mp->character == PLAYER_BOWSER)
    {
        if (mp->dispFlags & 0x1000000)
            return;
        if (mp->miscFlags & 0x4000)
            return;
        if (mp->miscFlags & 0x800000)
            return;
        f32 peak = PSVECDotProduct(&mp->gravUnitUp, &mp->lastFallPeakPos);
        f32 current = PSVECDotProduct(&mp->gravUnitUp, &mp->position);
        f32 distance = fabsf(peak - current);
        if (distance <= 25.0f)
            return;
        if (distance <= 50.0f)
        {
            amount = (mp->flags & 0x2000000) ? FLOAT(0.1f) : FLOAT(0.15f);
            duration = 200;
        }
        else
        {
            amount = (mp->flags & 0x2000000) ? FLOAT(0.2f) : FLOAT(0.3f);
            duration = 200;
        }
    }
    else
        return;

    EvtEntry * evt = evtEntryType(lbl_803E7A70, 0, 0, 0);
    evt->lw[0] = 5;
    evt->lw[1] = amount;
    evt->lw[2] = duration;
}

// NOT_DECOMPILED fn_8014549C

s32 fn_8014597C()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->motionId)
    {
        case MOT_CROUCH:
        case MOT_HIT:
        case MOT_DAMAGE:
        case MOT_31:
        case MOT_32:
        case MOT_33:
        case MOT_34:
        case MOT_GRAB:
        case MOT_BARRY:
        case MOT_SPINDASH:
        case MOT_48:
        case MOT_64:
        case MOT_65:
        case MOT_GLIDE:
        case MOT_GUARD:
        case MOT_FIRE:
            return 1;
        case MOT_SLIDE:
            if (mp->flags & 0x1000000)
                return 1;
            break;
    }
    return 0;
}

s32 fn_80145A50()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_SWIM)
        return 1;
    if ((mp->miscFlags & 0x100) && (mp->miscFlags & 0x20))
        return 1;
    return 0;
}

// NOT_DECOMPILED marioEndMotIfJump

bool fn_80150BA0();
bool fn_801508E4();
s32 fn_80176090();
s32 fn_8011A3C8(f32 y);

s32 fn_80145BDC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x40000000)
        return 0;
    if (mp->caught.npc != NULL)
        return 0;
    if (mp->miscFlags & 0x800000)
        return 0;
    if (mp->miscFlags & 0x4000)
        return 0;
    if (mp->hitObjRide != NULL)
    {
        CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
        if (entry != NULL && entry->type == 3)
        {
            if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                return 0;
        }
    }

    if ((mp->flags & 0x1000000) && mp->motionId == MOT_STAY)
    {
        marioChgMotSub(MOT_SLIDE, 1);
        return 1;
    }
    if (!fn_80150BA0())
        return 0;
    if (mp->flags & 0x1000000)
    {
        if (mp->hitObjRide != NULL)
            marioChgMotSub(MOT_SLIDE, 1);
    }
    else if (mp->unknown_0x238 >= 10.0f && !(mp->miscFlags & MARIO_MISC_FLAG_WATER))
    {
        marioChgMotSub(MOT_SLIDE, 1);
    }
    else
    {
        marioChgMotSub(MOT_CROUCH, 1);
    }
    return 1;
}

s32 fn_80145D40()
{
    MarioWork * mp = marioGetPtr();
    s32 allowed = 0;
    switch (mp->motionId)
    {
        case MOT_STAY:
        case MOT_WALK:
        case MOT_DASH:
        case MOT_SLIT:
        case MOT_SPACE_SWIM:
            if (mp->trigFlags & 1)
                break;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                break;
            if (mp->caught.npc != NULL)
                break;
            if (mp->motionId == MOT_SLIT && !fn_80176090())
                return 0;
            if (!(mp->miscFlags & 0x4000))
                allowed = 1;
            break;
    }
    return allowed;
}

static inline s32 canCheckWallMotion()
{
    MarioWork * mp = marioGetPtr();
    if (mp->caught.npc != NULL)
        return 0;
    if (mp->miscFlags & 0x800000)
        return 0;
    if (mp->miscFlags & 0x4000)
        return 0;
    return !(mp->miscFlags & 0x40000000);
}

s32 fn_80145DFC()
{
    MarioWork * mp = marioGetPtr();
    if (!canCheckWallMotion())
        return 0;

    HitObj * hit = NULL;
    f32 direction;
    if (!marioCheck3d())
    {
        if (fabsf(mp->pseudoJoystickY) > 60.0f)
        {
            if (mp->hitObjWallBack2D != NULL && (hitGetAttr(mp->hitObjWallBack2D) & 0x400))
            {
                hit = mp->hitObjWallBack2D;
                direction = 180.0f;
            }
            else if (mp->hitObjWallFront2D != NULL && (hitGetAttr(mp->hitObjWallFront2D) & 0x400))
            {
                hit = mp->hitObjWallFront2D;
                direction = 0.0f;
            }
        }
    }
    else if (mp->hitObjInteract != NULL && mp->stickLateralMagnitude)
    {
        f32 angle = fn_8014F9F4(180.0f + mp->stickDirection);
        if (fabsf(compAngle(angle, mp->unknown_0x218)) < 160.0f)
        {
            f32 delta = fabsf(compAngle(mp->unknown_0x218, 0.0f));
            if (delta < 10.0f || delta > 170.0f)
                return 0;
            if (hitGetAttr(mp->hitObjInteract) & 0x400)
            {
                hit = mp->hitObjInteract;
                direction = mp->unknown_0x218;
            }
        }
    }

    if (hit != NULL)
    {
        if (mp->character == PLAYER_BOWSER && mp->hitObjRide == NULL)
            return 0;
        if (fn_8011A3C8(mp->wallHitY))
        {
            mp->wallMotionAngle = direction;
            marioChgMotSub(MOT_13, 1);
            return 1;
        }
    }
    return 0;
}

s32 fn_80146008()
{
    MarioWork * mp = marioGetPtr();
    if (!fn_801508E4())
        return 0;
    if (!canCheckWallMotion())
        return 0;
    if (mp->character == PLAYER_BOWSER)
        return 0;
    if (marioCheck3d() == 1)
        return 0;
    if (mp->hitObjRide == NULL)
        return 0;
    if (!(hitGetAttr(mp->hitObjRide) & 0x400))
        return 0;

    Vec3 pos;
    f32 y, distance;
    f32 drop = 5.0f;
    f32 direction;
    pos.x = mp->position.x;
    pos.y = mp->position.y - drop;
    pos.z = mp->position.z;
    HitObj * hit = fn_8013C93C(&pos, &y, &distance, 1, 1, fn_801311A8(), marioGetHitboxWidth());
    if (hit != NULL)
    {
        mp->hitObjWallBack2D = hit;
        direction = 180.0f;
        mp->wallHitY = y;
    }
    else
    {
        pos.x = mp->position.x;
        pos.y = mp->position.y - drop;
        pos.z = mp->position.z;
        hit = fn_8013D194(&pos, &y, &distance, 1, 1, fn_801311A8(), marioGetHitboxWidth());
        if (hit != NULL)
        {
            mp->hitObjWallFront2D = hit;
            direction = 0.0f;
            mp->wallHitY = y;
        }
        else
            return 0;
    }
    mp->position.y -= drop;
    mp->wallMotionAngle = direction;
    marioChgMotSub(MOT_13, 1);
    return 1;
}

// NOT_DECOMPILED fn_801461FC

s32 fn_801517D4();
NPCPart * fn_801C2B44(MarioWork * mp, s32 param2, s32 param3);

s32 fn_8014630C()
{
    marioGetPtr();
    return 0;
}

s32 fn_80146330()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->flags & 0x20000))
        return 0;

    s32 mode = fn_8014630C();
    NPCPart * part = fn_801C2B44(mp, mode, fn_801517D4());
    if (part != NULL)
    {
        mp->ridePartPosition = part->position;
        mp->ridePart = part;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        if (mp->motionId != MOT_CROUCH)
        {
            if (!mp->stickLateralMagnitude && !mp->xzSpeed)
                marioChgMotSub(MOT_STAY, 1);
            else
                marioChgMotSub(MOT_WALK, 1);
        }
        return 1;
    }
    fn_8012A8F4();
    return 0;
}

s32 fn_80157E64();
s32 fn_80175C24();
s32 fn_8016D860();
s32 fn_80146418();

s32 fn_80146418()
{
    MarioWork * mp = marioGetPtr();
    if (func_8012dab0())
        return 0;
    if (fn_80157E64())
        return 0;
    if (mp->flags & 0x40000000)
        return 0;
    switch (mp->motionId)
    {
        case MOT_STAY:
        case MOT_WALK:
        case MOT_DASH:
        case MOT_31:
        case MOT_32:
        case MOT_33:
        case MOT_SWIM:
        case MOT_SPACE_SWIM:
            break;
        case MOT_SLIT:
            if ((mp->dispFlags & 0x1000000) && !(mp->flags & 0x100000))
                return 0;
            if (fn_80175C24())
                return 0;
            break;
        case MOT_PICCOLO:
            return fn_8016D860() != 0;
        default:
            return 0;
    }
    return 1;
}

s32 fn_80146528()
{
    MarioWork * mp = marioGetPtr();
    if (marioKeyOffChk() || marioCtrlOffChk())
        return 0;
    if (mp->motionId == MOT_35)
        return 0;
    if (mp->motionId == MOT_FLEEP)
        return 0;
    if (mp->motionId == MOT_CHAR_CHANGE || mp->motionId == MOT_FAIRY_CHANGE ||
        mp->motionId == MOT_FLIP)
        return 0;
    if (mp->motionId == MOT_BOTTOMLESS || mp->motionId == MOT_DEATH ||
        mp->motionId == MOT_LIFE_SHROOM)
        return 0;
    if (mp->motionId == MOT_31 || mp->motionId == MOT_32 ||
        mp->motionId == MOT_33 || mp->motionId == MOT_34)
        return 0;
    return 1;
}

s32 fn_80175B38();
s32 fn_80169B98();

bool fn_801465E4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_SLIT &&
        mp->motionId != MOT_PICCOLO)
        return false;
    if (mp->dispFlags & 0x1000000)
    {
        if (!(mp->flags & 0x100000))
            return false;
        if (!fn_80175B38())
            return false;
    }
    if ((mp->miscFlags & 0x4000) && !fn_80169B98())
        return false;
    if (mp->motionId == MOT_PICCOLO && !fn_8016D860())
        return false;
    if (mp->flags & 0x40000000)
        return false;
    return marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y) != 0;
}

bool fn_801466F4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & 0x10002)
        return false;
    if (!fn_801465E4())
        return false;
    if (fairyGetNum() > 0)
    {
        FairyEntry * fairy = fairyIdToPtr(0);
        if (fairy != NULL)
        {
            Vec3 pos = fairy->position;
            f32 x, y, z;
            marioGetScreenPos(&pos, &x, &y, &z);
            if (!marioChkInScreen((s32) x, (s32) y))
                return false;
        }
    }
    return true;
}

bool fn_801467C0()
{
    if (marioGetPtr()->miscFlags & 4)
        return false;
    return fn_801465E4();
}

void fn_801467F8(s32 mode);

void fn_801467F8(s32 mode)
{
    MarioWork * mp = marioGetPtr();
    if (marioCheck3d() == 1)
        return;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        return;
    if (mode != 0)
        return;

    Vec3 pos;
    Vec3 dir;
    Vec3 point;
    f32 distance;
    f32 sine, cosine;
    pos.x = mp->position.x;
    pos.y = mp->position.y + 11.0f;
    pos.z = mp->position.z;
    sincosf(mp->unknown_0x170, &sine, &cosine);
    dir.x = sine;
    dir.y = 0.0f;
    dir.z = cosine;
    f32 radius = 0.5f * fn_80130D24();
    distance = radius;
    if (fn_80132584(&pos, &dir, &point, NULL, &distance))
    {
        f32 backSine, backCosine;
        sincosf(reviseAngle(mp->unknown_0x170 + 180.0f), &backSine, &backCosine);
        dir.x = backSine;
        dir.y = 0.0f;
        dir.z = backCosine;
        distance = radius;
        if (!fn_80132584(&pos, &dir, NULL, NULL, &distance))
        {
            mp->position.x = point.x + -sine * radius;
            mp->position.z = point.z + -cosine * radius;
        }
    }
}

// NOT_DECOMPILED fn_80146958
// NOT_DECOMPILED marioChangeCharacter
// NOT_DECOMPILED _marioChangeCharacter

void fn_80152E84(s32 character, s32 mode, s32 * x, s32 * y, s32 * w, s32 * h, s32 arg);
void fn_80146C54(s32 * left, s32 * top, s32 * width, s32 * height);

void fn_80146C54(s32 * left, s32 * top, s32 * width, s32 * height)
{
    MarioWork * mp = marioGetPtr();
    s32 x0, x1, y0, y1, w0, w1, h0, h1;
    fn_80152E84(mp->character, 1, &x0, &y0, &w0, &h0, 1);
    fn_80152E84(mp->nextCharacter, 1, &x1, &y1, &w1, &h1, 1);
    s32 xMin = x0;
    s32 xMax = x0 + w0;
    s32 yMin = y0;
    s32 yMax = y0 + h0;
    s32 right = x1 + w1;
    s32 bottom = y1 + h1;
    if (x1 < xMin)
        xMin = x1;
    if (right > xMax)
        xMax = right;
    if (y1 < yMin)
        yMin = y1;
    if (bottom > yMax)
        yMax = bottom;
    *left = xMin;
    *top = yMin;
    *width = xMax - xMin;
    *height = yMax - yMin;
}

// NOT_DECOMPILED fn_80146D4C

void fn_80175C78();
void fn_8016C0EC();
void fn_80165DD8();
void fn_8016D8A4();

void marioChangePixl(s32 prevPixl, s32 newPixl)
{
    MarioWork * mp = marioGetPtr();
    mp->prevPixl = prevPixl;
    mp->curPixl = newPixl;
    if (mp->flags & 0x100000)
    {
        fn_80175C78();
        mp->trigFlags |= 0x200000;
    }
    else if (mp->miscFlags & 0x800000)
    {
        mp->trigFlags |= 0x200000;
        fn_8016C0EC();
    }
    else if (mp->miscFlags & 0x4000)
    {
        marioChgMotSub(MOT_GROW, 1);
        mp->trigFlags |= 0x200000;
    }
    else if (mp->motionId == MOT_FLEEP)
    {
        fn_80165DD8();
        mp->trigFlags |= 0x200000;
    }
    else if (mp->motionId == MOT_PICCOLO)
    {
        fn_8016D8A4();
        mp->trigFlags |= 0x200000;
    }
    else
    {
        marioChgMotSub(MOT_FAIRY_CHANGE, 1);
        mp->flags |= 0x10000000;
    }
}

void fn_80153BA0(s32 pixl, s32 x, s32 y, s32 * left, s32 * top, s32 * width, s32 * height);
void fn_80147420(s32 prevPixl, s32 newPixl, s32 * left, s32 * top, s32 * width, s32 * height);

static inline void clampBounds(s32 * x, s32 * y, s32 * w, s32 * h)
{
    if (*x < 0)
        *x = 0;
    if (*y < 0)
        *y = 0;
    if (*x + *w > 608)
        *x = 608 - *w;
    if (*y + *h > 480)
        *y = 480 - *h;
}

void fn_80147420(s32 prevPixl, s32 newPixl, s32 * left, s32 * top, s32 * width, s32 * height)
{
    // US0 calls the getter again on the fallback path.
    marioGetPtr();
    FairyEntry * fairy = fairyItemIdToPtr(prevPixl);
    if (fairy == NULL)
    {
        s32 character = marioGetPtr()->character;
        fn_80152E84(character, 1, left, top, width, height, 1);
        return;
    }
    Vec3 pos = fairy->position;
    f32 screenX, screenY, screenZ;
    marioGetScreenPos(&pos, &screenX, &screenY, &screenZ);
    s32 x0, x1, y0, y1, w0, w1, h0, h1;
    s32 sx = (s32) screenX;
    s32 sy = (s32) screenY;
    fn_80153BA0(prevPixl, sx, sy, &x0, &y0, &w0, &h0);
    fn_80153BA0(newPixl, sx, sy, &x1, &y1, &w1, &h1);
    clampBounds(&x0, &y0, &w0, &h0);
    clampBounds(&x1, &y1, &w1, &h1);
    s32 xMin = x0;
    s32 xMax = x0 + w0;
    s32 yMin = y0;
    s32 yMax = y0 + h0;
    s32 right = x1 + w1;
    s32 bottom = y1 + h1;
    if (x1 < xMin)
        xMin = x1;
    if (right > xMax)
        xMax = right;
    if (y1 < yMin)
        yMin = y1;
    if (bottom > yMax)
        yMax = bottom;
    *left = xMin;
    *top = yMin;
    *width = xMax - xMin;
    *height = yMax - yMin;
}

// NOT_DECOMPILED fn_80147650

bool fn_8005873C();
s32 fn_8005829C();
bool fn_8015110C();
void fn_80151800();
s32 fn_80147A08();
s32 fn_80147CBC();
s32 fn_80147D7C();
s32 fn_80147E34();

s32 fn_80147A08()
{
    MarioWork * mp = marioGetPtr();
    if (fn_8005873C())
        return 0;
    if (mp->flags & 0x40000000)
        return 0;
    if (!marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y))
        return 0;
    if (mp->statusFlags & 4)
        return 0;

    switch (mp->character)
    {
        case PLAYER_MARIO:
        {
            s32 story = evtGetValue(NULL, GSW(0));
            if (story > 0 && story < 16)
                return 0;
            if (fn_8005829C())
                return 0;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                return 0;
            break;
        }
        case PLAYER_LUIGI:
            if (mp->caught.npc != NULL)
                return 0;
            if (mp->miscFlags & 0x40)
                return 0;
            if (func_8012dab0())
                return 0;
            if (mp->hitObjRide != NULL)
            {
                CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
                if (entry != NULL && entry->type == CASE_DOWN)
                {
                    if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                        return 0;
                }
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                return 0;
            break;
        case PLAYER_PEACH:
            if (mp->caught.npc != NULL)
                return 0;
            if (mp->miscFlags & 0x40)
                return 0;
            if (mp->unknown_0x1490 > 0.0f)
                return 0;
            if (mp->hitObjRide != NULL)
            {
                CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
                if (entry != NULL && entry->type == CASE_DOWN)
                {
                    if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                        return 0;
                }
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                return 0;
            break;
        case PLAYER_BOWSER:
            if (mp->caught.npc != NULL)
                return 0;
            if (mp->miscFlags & 0x40)
                return 0;
            if (mp->hitObjRide != NULL)
            {
                CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
                if (entry != NULL && entry->type == CASE_DOWN)
                {
                    if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                        return 0;
                }
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                return 0;
            break;
    }
    return 1;
}

s32 fn_80147CBC()
{
    if (fn_8015110C())
        return fn_80147A08();
    return 0;
}

void marioChgMotCharAbility()
{
    switch (marioGetPtr()->character)
    {
        case PLAYER_MARIO:
            marioChgMotSub(MOT_FLIP, 1);
            break;
        case PLAYER_LUIGI:
            marioChgMotSub(MOT_JABARA, 1);
            break;
        case PLAYER_PEACH:
            marioChgMotSub(MOT_GUARD, 1);
            break;
        case PLAYER_BOWSER:
            marioChgMotSub(MOT_FIRE, 1);
            break;
    }
}

s32 fn_80147D7C()
{
    if (!fn_80147CBC())
        return 0;
    marioChgMotCharAbility();
    return 1;
}

s32 fn_80147E34()
{
    if (!fn_80147A08())
        return 0;
    marioChgMotCharAbility();
    return 1;
}

// NOT_DECOMPILED fn_80147ED8
// NOT_DECOMPILED mot_22
// NOT_DECOMPILED mot_23

typedef struct
{
    f32 acceleration;
    f32 deceleration;
} MovementRates;

extern MovementRates lbl_803E7C08[4];
f32 fn_801132A0();
f32 fn_80118564();
f32 fn_801185A4();

void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir)
{
    s32 step = 32;
    s32 limit = 480;
    f32 tolerance = 50.0f;
    BOOL accelerate = false;
    BOOL crouch = false;
    MovementRates * rates = &lbl_803E7C08[mp->character];
    BOOL steer = false;

    if ((mp->miscFlags & 0x10000000) || (inAir && !mp->stickLateralMagnitude))
    {
        if (mp->hitObjInteract && mp->airTimer)
        {
            mp->xzSpeedFactor = 0.0f;
            mp->xzSpeed = 0.0f;
        }
        return;
    }

    if (mp->statusFlags & 2)
        mode = 1;
    if (mode == 2)
    {
        limit = 1440;
        step = 64;
    }
    else if (!mp->stickLateralMagnitude && mode > 0 && mp->xzSpeedFactor > 480.0f)
        step = 64;
    if (mode == 1 && mp->xzSpeedFactor > limit)
    {
        limit = 1440;
        step *= 2;
    }
    if (inAir)
    {
        if (mp->motionId == MOT_BOUNCE ||
            (mp->prevMotionId == MOT_BOUNCE && mp->motionId == MOT_FALL))
            step /= 2;
        else
            step -= step / 4;
        tolerance = 1.0f;
    }
    else if (mp->motionId == MOT_CROUCH)
        crouch = true;

    mp->unknown_0x3c8 = mp->unknown_0x3c4;
    mp->unknown_0x3c4 = mp->stickDirection;
    if (mp->miscFlags & 0x20)
        step *= rates->deceleration;
    else if (!crouch)
    {
        if (mode == 1 && mp->xzSpeedFactor > 480.0f)
        {
            if (mp->stickLateralMagnitude &&
                fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) >= tolerance)
                step *= 2.0f * rates->deceleration;
            else
                step *= rates->deceleration;
        }
        else if (mp->stickLateralMagnitude &&
                 fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < tolerance)
        {
            step *= rates->acceleration;
            accelerate = true;
        }
        else if (inAir && mp->stickLateralMagnitude &&
                 fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 95.0f)
        {
            if (mp->xzSpeed)
            {
                if (mp->xzSpeedFactor < 480.0f &&
                    fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 30.0f)
                    step *= 0.5f * rates->acceleration;
                else
                {
                    step *= 0.5f * rates->acceleration;
                    steer = true;
                }
            }
            accelerate = true;
        }
        else if (mp->stickLateralMagnitude)
        {
            step *= 2.0f * rates->deceleration;
            if (inAir)
                step *= 0.75f;
        }
        else
        {
            step *= rates->deceleration;
            if (inAir)
                step *= 0.75f;
        }
    }
    else if (mp->stickLateralMagnitude &&
             fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 50.0f)
        step *= 0.5f * rates->deceleration;
    else
        step *= rates->deceleration;

    step *= fn_801213F4();
    if (accelerate)
    {
        mp->xzSpeedFactor += step;
        if (mp->xzSpeedFactor > limit)
            mp->xzSpeedFactor = limit;
        if (steer)
            mp->unknown_0x3c4 = mp->unknown_0x3c8;
    }
    else
    {
        if (!mp->stickLateralMagnitude &&
            (mp->motionId == MOT_BOUNCE || mp->prevMotionId == MOT_BOUNCE))
            step *= 0.45f;
        if (mp->motionId == MOT_SWIM)
        {
            // US0 tests the swim condition again after checking the stick.
            if (!mp->stickLateralMagnitude && mp->motionId == MOT_SWIM)
                step *= 0.45f;
        }
        else if (fn_80145A50())
            step *= 0.45f;
        if (inAir && mp->character == PLAYER_BOWSER)
            step *= 0.4f;

        mp->xzSpeedFactor -= step;
        if (mp->xzSpeedFactor < 0.0f)
            mp->xzSpeedFactor = 0.0f;
        else
            mp->unknown_0x3c4 = mp->unknown_0x3c8;
    }
    if (mp->hitObjInteract && mp->airTimer && accelerate &&
        fabsf(compAngle(mp->unknown_0x218, mp->directionView)) >= 170.0f)
        mp->xzSpeedFactor = 0.0f;

    if (steer)
    {
        // Unwrap the pair before interpolating across zero degrees.
        f32 previous, direction;
        if (mp->unknown_0x3c8 < 90.0f && mp->stickDirection > 270.0f)
        {
            previous = mp->unknown_0x3c8;
            direction = mp->stickDirection - 360.0f;
        }
        else if (mp->unknown_0x3c8 > 270.0f && mp->stickDirection < 90.0f)
        {
            previous = mp->unknown_0x3c8;
            direction = 360.0f + mp->stickDirection;
        }
        else
        {
            previous = mp->unknown_0x3c8;
            direction = mp->stickDirection;
        }
        mp->unknown_0x3c4 += 0.05f * (direction - previous);
        if (mp->unknown_0x3c4 < 0.0f)
            mp->unknown_0x3c4 += 360.0f;
        if (mp->unknown_0x3c4 >= 360.0f)
            mp->unknown_0x3c4 -= 360.0f;
    }
    if (mp->xzSpeedFactor > 0.0f)
        mp->directionView = mp->unknown_0x3c4;

    if (fn_80145A50())
        mp->xzSpeed = mp->xzSpeedFactor * fn_801132A0() / 1440.0f;
    else if ((mp->motionId == MOT_BOUNCE ||
              (mp->prevMotionId == MOT_BOUNCE && mp->motionId == MOT_FALL)) &&
             mp->unknown_0x15C > fn_801185A4())
    {
        mp->xzSpeed = mp->unknown_0x15C * mp->xzSpeedFactor / 1440.0f;
        if (mp->xzSpeed < fn_801185A4())
        {
            mp->unknown_0x15C = fn_801185A4();
            if (mp->xzSpeed > fn_80118564())
            {
                mp->xzSpeedFactor = 480.0f + 1440.0f * ((mp->xzSpeed - fn_80118564()) /
                                                         (fn_801185A4() - fn_80118564()));
                if (mp->xzSpeedFactor > 1440.0f)
                    mp->xzSpeedFactor = 1440.0f;
            }
            else
            {
                mp->xzSpeedFactor = 480.0f * (mp->xzSpeed / fn_80118564());
                if (mp->xzSpeedFactor > 480.0f)
                    mp->xzSpeedFactor = 480.0f;
            }
        }
    }
    else if ((mp->flags & 0x30000) && mp->lastGroundSpeed > fn_801185A4())
    {
        mp->xzSpeed = mp->lastGroundSpeed * mp->xzSpeedFactor / 1440.0f;
        if (mp->xzSpeed < fn_801185A4())
        {
            mp->lastGroundSpeed = fn_801185A4();
            mp->xzSpeedFactor = 1440.0f;
        }
    }
    else if (mp->xzSpeedFactor <= 480.0f)
        mp->xzSpeed = mp->xzSpeedFactor * marioGetWalkSpd() / 480.0f;
    else
        mp->xzSpeed = marioGetWalkSpd() + (mp->xzSpeedFactor - 480.0f) *
                                           (marioGetDashSpd() - marioGetWalkSpd()) / 960.0f;
}

f32 fn_8014F884();
void fn_801730C4();
void fn_80148BD8(Vec3 * pos);

BOOL fn_80148B8C();

BOOL fn_80148B8C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GUARD)
        return false;
    return mp->subMotionId < 30;
}

static inline f32 roundRecoilComponent(const f32 * value)
{
    return (s32) (1000.0f * *value + (*value >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
}

void fn_80148BD8(Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    if (!fn_80148B8C())
        return;

    Vec3 player, source;
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        Vec3 dir;
        PSVECSubtract(&mp->position, pos, &dir);
        if (0.0f != PSVecMag(&dir))
            PSVECNormalize(&dir, &dir);
        else
        {
            dir.x = -mp->unknown_0x1354;
            dir.y = -mp->unknown_0x1358;
            dir.z = -mp->unknown_0x135c;
            if (0.0f != PSVecMag(&dir))
                PSVECNormalize(&dir, &dir);
            else
            {
                sincosf(fn_8014F884(), &dir.x, &dir.z);
                dir.y = 0.0f;
            }
        }
        mp->unknown_0x1354 = roundRecoilComponent(&dir.x);
        mp->unknown_0x1358 = roundRecoilComponent(&dir.y);
        mp->unknown_0x135c = roundRecoilComponent(&dir.z);
        mp->xzSpeed = 1.6f;
        mp->motTempF[1] = 60.0f;
        mp->subMotionId = 25;
    }
    else
    {
        mp->trigFlags |= 0x10000;
        mp->flags |= 0x80;
        fn_801730C4();
        MarioJumpFallPara * jump = &marioGetPtr()->jumpFallPara;
        initJump(jump, 6.51f, -0.638f, 0.0f, 0.0f);
        jump->maxJumpFallPhase = marioCalcFramesToPeak(6.51f, -0.638f, 0.0f, 0.0f);
        mp->trigFlags &= ~0x10000;

        marioGravityDotProduct(&mp->position, &player);
        marioGravityDotProduct(pos, &source);
        if (!marioCheck3d())
            mp->directionView = angleABf(source.x, 0.0f, player.x, 0.0f);
        else
            mp->directionView = angleABf(source.x, source.z, player.x, player.z);
        mp->unknown_0x3cc = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        mp->miscFlags |= 0x10000000;
        mp->xzSpeed = 1.6f;
        mp->subMotionId = 20;
    }
}

// NOT_DECOMPILED mot_parasol_guard

void mot_75_post(MarioWork * mp)
{
    mp->flags &= ~0x80;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
    mp->miscFlags &= ~0x20;
    mp->miscFlags &= ~0x100000;
    mp->miscFlags &= ~0x10000000;
    mp->unknown_0x1490 = 0.0f;
    if (mp->motionId != MOT_SWIM && mp->motionId != MOT_JUMP && mp->motionId != MOT_FALL)
        mp->flags &= ~0x30000;
    if (mp->subMotionId < 30)
        fn_80151800();
}

// NOT_DECOMPILED fn_8014949C
// NOT_DECOMPILED fn_801495FC
// NOT_DECOMPILED fn_801497C8
// NOT_DECOMPILED mot_fire
// NOT_DECOMPILED mot_fire_post
// NOT_DECOMPILED fn_8014A074
// NOT_DECOMPILED fn_8014A104
// NOT_DECOMPILED fn_8014A1C8
// NOT_DECOMPILED mot_talk
// NOT_DECOMPILED mot_29

void fn_8014AA24(Vec3 * direction, f32 speed);

void fn_8014AA24(Vec3 * direction, f32 speed)
{
    MarioWork * mp = marioGetPtr();
    if (!mp->suctionSpeed && !speed)
        return;

    if (mp->miscFlags & 0x400000)
    {
        if (mp->flags & 0x10000000)
            speed = 0.0f;
        else if (speed && mp->motionId != MOT_SPACE_SWIM)
            marioChgMotSub(MOT_SPACE_SWIM, 1);
    }
    if (speed)
    {
        if (!mp->suctionSpeed)
        {
            if (!(mp->miscFlags & 0x400000))
            {
                marioChgMotSub(MOT_SUCK_IN, 1);
                mp->flags |= 0x10000000;
            }
            else
                marioDropCatch();
        }
        if (PSVecMag(direction))
            PSVECNormalize(direction, &mp->suctionDir);
        else
            mp->suctionDir = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->suctionSpeed = speed / 60.0f;
    }
    else
    {
        mp->suctionSpeed = 0.0f;
        if (!(mp->miscFlags & 0x400000) && mp->motionId == MOT_SUCK_IN)
        {
            mp->flags &= ~0x10000000;
            if (mp->hitObjRide)
                marioChgMotSub(MOT_STAY, 1);
            else
            {
                marioSetFallPara();
                marioChgMotSub(MOT_FALL, 1);
            }
        }
    }
}

// NOT_DECOMPILED mot_28

void fn_8014AE84(MarioWork * mp);

void fn_8014AE84(MarioWork * mp)
{
    mp->dispFlags &= ~2;
    mp->miscFlags &= ~0x30000000;
    mp->miscFlags &= ~0x40000;
}

// NOT_DECOMPILED mot_31

void fn_8014AF7C(MarioWork * mp);

void fn_8014AF7C(MarioWork * mp)
{
    mp->flags &= ~0x100;
    mp->miscFlags &= ~0x30000000;
    mp->flags &= ~0x80;
    fn_80125C2C();
}

// NOT_DECOMPILED mot_32

void mot_32_post(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
    {
        mp->flags &= ~0x80;
        mp->miscFlags &= ~0x30000000;
        AcEntry * entry = mp->actionCommand.entry;
        if (entry && (entry->flags & AC_FLAG_IN_USE))
            acDelete(entry);
    }
}

// NOT_DECOMPILED mot_33

void fn_8014B388(MarioWork * mp);

void fn_8014B388(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
    {
        fn_80125C2C();
        mp->flags &= ~0x80;
        mp->miscFlags &= ~0x30000000;
        AcEntry * entry = mp->actionCommand.entry;
        if (entry && (entry->flags & AC_FLAG_IN_USE))
            acDelete(entry);
        if (mp->actionCommand.effect)
        {
            effSoftDelete(mp->actionCommand.effect);
            mp->actionCommand.effect = NULL;
        }
    }
}

// NOT_DECOMPILED mot_34
// NOT_DECOMPILED mot_34_post
}
