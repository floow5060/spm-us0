/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/bgdrv.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/dispdrv.h>
#include <spm/fairy.h>
#include <spm/hitdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/string.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os/OSCache.h>
#include <wii/wpad.h>

extern "C" {

void fn_8006325C(const char * name);
void fn_80063284(const char * name);
void fn_80074E68(const char * name);
void fn_80074ED0(const char * name);
void fn_80151DE0();
void fn_80154100(const char * name, BOOL enable);

bool fn_8005873C();
f32 fn_8016BA74();

void fn_8014F6D0();
void fn_8014F75C();
void fn_8014F794(f32 value);
f32 fn_8014F85C();
f32 fn_8014F884();
f32 fn_8014FC70(f32 angle, f32 offset);
f32 fn_8014FE70(f32 angle, f32 offset);
void fn_80151800();
void fn_80151840();
s32 fn_8015189C();
s32 fn_80151CEC(HitObj * hit);
void fn_8014FFE0();
void fn_80150128();
void fn_801505B0(f32 * direction, f32 * magnitude);
f32 fn_80150738();
s32 fn_80150860();
bool fn_801508B0();
bool fn_801508E4();
bool fn_80150A30();
bool fn_80150A88();
bool fn_80150AB0();
bool fn_80150B00();
bool fn_80150B28();
bool fn_80150B78();
bool fn_80150BA0();
bool fn_80150D0C();
bool fn_8015110C();
bool fn_8015150C();
bool fn_8015153C();
bool fn_801516A0();
void fn_801516F8();
void fn_80151724();

void fn_8014F6D0()
{
    MarioWork * mp = marioGetPtr();
    if (strncmp(gp->mapName, "sp4", 3) == 0)
    {
        if (PSVECDotProduct(&mp->position, &mp->gravUnitUp) > -2000.0f)
            return;
    }
    else if (mp->position.y > -2000.0f)
    {
        return;
    }
    if (mp->motionId != MOT_BOTTOMLESS)
        marioChgMot(MOT_BOTTOMLESS);
}

void fn_8014F75C()
{
    fn_8014F794(1.0f);
}

void fn_8014F794(f32 value)
{
    marioGetPtr()->unknown_0x248 = value;
}

// NOT_DECOMPILED fn_8014F7C4
void marioAdjustMoveDir()
{
    MarioWork * mp = marioGetPtr();
    if (mp->dispDirectionCurrent >= 90.0f && mp->dispDirectionCurrent <= 270.0f)
    {
        mp->directionWorld = fn_8014FA28(180.0f);
        mp->directionView = mp->directionWorld;
        mp->dispDirectionCurrent = 180.0f;
        mp->dispDirectionTarget = 180.0f;
    }
    else
    {
        mp->directionWorld = fn_8014FA28(0.0f);
        mp->directionView = mp->directionWorld;
        mp->dispDirectionCurrent = 0.0f;
        mp->dispDirectionTarget = 0.0f;
    }
}

f32 fn_8014F85C()
{
    return fn_8014FA28(marioGetPtr()->dispDirectionCurrent);
}

f32 fn_8014F884()
{
    MarioWork * mp = marioGetPtr();
    if (!marioCheck3d())
    {
        if (mp->flags & 0x100000)
            return reviseAngle(180.0f + mp->directionView);
        if (mp->motionId == MOT_SPINDASH)
            return fn_8014FA28(180.0f + fn_8016BA74());
        return fn_8014FA28(180.0f + mp->dispDirectionTarget);
    }

    bool moving = true;
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        if (0.0f == mp->unknown_0x1354 && 0.0f == mp->unknown_0x135c)
            moving = false;
    }
    else if (0.0f == mp->xzSpeed)
    {
        moving = false;
    }
    if (moving)
        return reviseAngle(180.0f + mp->directionView);
    return reviseAngle(180.0f + mp->directionWorld);
}

void marioFaceLeft()
{
    MarioWork * mp = marioGetPtr();
    mp->directionWorld = 270.0f;
    mp->directionView = 270.0f;
    mp->dispDirectionCurrent = 0.0f;
    mp->dispDirectionTarget = 0.0f;
}

void marioFaceRight()
{
    MarioWork * mp = marioGetPtr();
    mp->directionWorld = 90.0f;
    mp->directionView = 90.0f;
    mp->dispDirectionCurrent = 180.0f;
    mp->dispDirectionTarget = 180.0f;
}

f32 fn_8014F9F4(f32 angle)
{
    while (angle < 0.0f)
        angle += 360.0f;
    while (angle >= 360.0f)
        angle -= 360.0f;
    return angle;
}

// US0 rounds the converted direction to the nearest thousandth before wrapping.
#define ROUND_DIRECTION(x) ((s32) (1000.0f * (x) + ((x) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f)

f32 fn_8014FA28(f32 angle)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x100000)
    {
        if (280.0f == mp->dispDirectionCurrent || 460.0f == mp->dispDirectionCurrent)
            angle = 0.0f;
        else if (260.0f == mp->dispDirectionCurrent || 440.0f == mp->dispDirectionCurrent)
            angle = 180.0f;
        else if (fn_8014F9F4(mp->dispDirectionCurrent) >= 180.0f)
            angle = 0.0f;
        else
            angle = 180.0f;
    }
    f32 direction = ROUND_DIRECTION(270.0f - angle + mp->unknown_0x170);
    direction = fn_8014F9F4(direction);
    return direction;
}

f32 fn_8014FB94(f32 angle)
{
    MarioWork * mp = marioGetPtr();
    angle = ROUND_DIRECTION(270.0f - angle + mp->unknown_0x170);
    angle = fn_8014F9F4(angle);
    return angle;
}

f32 fn_8014FC70(f32 angle, f32 offset)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x100000)
    {
        if (280.0f == mp->dispDirectionCurrent || 460.0f == mp->dispDirectionCurrent)
            angle = 0.0f;
        else if (260.0f == mp->dispDirectionCurrent || 440.0f == mp->dispDirectionCurrent)
            angle = 180.0f;
        else if (fn_8014F9F4(mp->dispDirectionCurrent) >= 180.0f)
            angle = 0.0f;
        else
            angle = 180.0f;
    }
    f32 direction = ROUND_DIRECTION(270.0f - angle + mp->unknown_0x170);
    direction = fn_8014F9F4(direction);
    if (fn_8014F9F4(direction - mp->unknown_0x170) >= 180.0f)
        offset = -offset;
    direction += offset;
    direction = fn_8014F9F4(direction);
    return direction;
}

f32 fn_8014FE70(f32 angle, f32 offset)
{
    MarioWork * mp = marioGetPtr();
    angle = ROUND_DIRECTION(270.0f - angle + mp->unknown_0x170);
    angle = fn_8014F9F4(angle);
    if (fn_8014F9F4(angle - mp->unknown_0x170) >= 180.0f)
        offset = -offset;
    angle += offset;
    angle = fn_8014F9F4(angle);
    return angle;
}

#undef ROUND_DIRECTION

void fn_8014FFE0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_MOVE_POS)
    {
        mp->moveFramesRemaining -= fn_801213F4();
        if (mp->moveFramesRemaining <= 0.0f)
        {
            mp->moveFramesRemaining = 0.0f;
            mp->flags &= ~(MARIO_FLAG_MOVE_POS | MARIO_FLAG_MOVE_LOOK);
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
        }
    }
}

void fn_80150050(f32 frames, f32 direction, f32 speed)
{
    MarioWork * mp = marioGetPtr();
    mp->flags |= MARIO_FLAG_MOVE_POS;
    mp->directionWorld = direction;
    mp->directionView = direction;
    mp->moveFramesRemaining = frames;
    mp->xzSpeed = speed;
    if (mp->motionId != MOT_SLIT)
    {
        s32 motion;
        if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            motion = MOT_SPACE_SWIM;
        else if (speed > mp->walkSpeed)
            motion = MOT_DASH;
        else
            motion = MOT_WALK;
        if (mp->motionId != motion)
            marioChgMot(motion);
        mp->directionWorld = direction;
        mp->directionView = direction;
        mp->moveFramesRemaining = frames;
        mp->xzSpeed = speed;
    }
}

static inline void reverseDpad(u16 * buttons, u32 input)
{
    *buttons = 0;
    if (input & WPAD_BTN_UP)
        *buttons |= WPAD_BTN_DOWN;
    if (input & WPAD_BTN_DOWN)
        *buttons |= WPAD_BTN_UP;
    if (input & WPAD_BTN_LEFT)
        *buttons |= WPAD_BTN_RIGHT;
    if (input & WPAD_BTN_RIGHT)
        *buttons |= WPAD_BTN_LEFT;
}

void fn_80150128()
{
    MarioWork * mp = marioGetPtr();
    u32 held = wpadGetButtonsHeld(0);
    u32 pressed = wpadGetButtonsPressed(0);
    u32 released = wpadGetButtonsReleased(0);
    u32 repeat = wpadGetButtonsHeldRepeat(0);
    u32 delayed = func_802376e4(0);

    // The Wii Remote is held sideways. Opposing directions cancel.
    if (!fn_8012AA7C() && !(mp->statusFlags & 0x10))
    {
        if ((held & (WPAD_BTN_UP | WPAD_BTN_DOWN)) == WPAD_BTN_UP)
            mp->pseudoJoystickX = -127;
        else if ((held & (WPAD_BTN_UP | WPAD_BTN_DOWN)) == WPAD_BTN_DOWN)
            mp->pseudoJoystickX = 127;
        else
            mp->pseudoJoystickX = 0;
        if ((held & (WPAD_BTN_LEFT | WPAD_BTN_RIGHT)) == WPAD_BTN_RIGHT)
            mp->pseudoJoystickY = -127;
        else if ((held & (WPAD_BTN_LEFT | WPAD_BTN_RIGHT)) == WPAD_BTN_LEFT)
            mp->pseudoJoystickY = 127;
        else
            mp->pseudoJoystickY = 0;
        mp->dpadPressed = (u16) (pressed & 0xf);
        mp->dpadHeld = (u16) (held & 0xf);
    }
    else
    {
        if ((held & (WPAD_BTN_UP | WPAD_BTN_DOWN)) == WPAD_BTN_UP)
            mp->pseudoJoystickX = 127;
        else if ((held & (WPAD_BTN_UP | WPAD_BTN_DOWN)) == WPAD_BTN_DOWN)
            mp->pseudoJoystickX = -127;
        else
            mp->pseudoJoystickX = 0;
        if ((held & (WPAD_BTN_LEFT | WPAD_BTN_RIGHT)) == WPAD_BTN_RIGHT)
            mp->pseudoJoystickY = 127;
        else if ((held & (WPAD_BTN_LEFT | WPAD_BTN_RIGHT)) == WPAD_BTN_LEFT)
            mp->pseudoJoystickY = -127;
        else
            mp->pseudoJoystickY = 0;
        reverseDpad(&mp->dpadPressed, pressed);
        reverseDpad(&mp->dpadHeld, held);
    }

    for (s32 i = 0; i < 6; i++)
        mp->unknown_0x318[i] = 0;
    u32 mask = ~0u;
    if (mp->buttonMask)
        mask = mp->buttonMask;
    mp->buttonsHeld = (u16) (held & mask);
    mp->buttonsPressed = (u16) (pressed & mask);
    mp->buttonsHeldRepeat = (u16) (repeat & mask);
    mp->buttonsReleased = (u16) (released & mask);
    mp->buttonsDelayed = (u16) (delayed & mask);

    // The low control-off and key-off bits override the per-input restrictions.
    if (!(mp->flags & 0xa))
    {
        if (mp->trigFlags & 0x08000000)
        {
            mp->pseudoJoystickX = 0;
            mp->pseudoJoystickY = 0;
            mp->dpadPressed &= ~0xf;
            mp->dpadHeld &= ~0xf;
        }
        if (mp->trigFlags & 0x04000000)
        {
            mp->unknown_0x318[0] = 0;
            mp->unknown_0x318[1] = 0;
            mp->dpadPressed &= ~0xf00;
            mp->dpadHeld &= ~0xf00;
        }
        if (mp->trigFlags & 0x02000000)
        {
            mp->unknown_0x318[2] = 0;
            mp->unknown_0x318[3] = 0;
        }
        if (mp->trigFlags & 0x01000000)
        {
            mp->unknown_0x318[4] = 0;
            mp->unknown_0x318[5] = 0;
        }
    }
    if ((mp->flags & 0xa) || !marioChkKey())
    {
        mp->pseudoJoystickX = 0;
        mp->pseudoJoystickY = 0;
        for (s32 i = 0; i < 6; i++)
            mp->unknown_0x318[i] = 0;
        mp->dpadPressed = 0;
        mp->dpadHeld = 0;
        if (!mp->buttonMask)
        {
            mp->buttonsHeld = 0;
            mp->buttonsPressed = 0;
            mp->buttonsHeldRepeat = 0;
            mp->buttonsReleased = 0;
            mp->buttonsDelayed = 0;
            func_80237710(0);
        }
    }

    // Keep both lengths. US0 rounds the integer and floating-point paths separately.
    if (mp->pseudoJoystickX == 0 && mp->pseudoJoystickY == 0)
    {
        mp->unknown_0x328 = 0.0f;
    }
    else
    {
        f32 length;
        f32 ax = abs(mp->pseudoJoystickX);
        f32 ay = abs(mp->pseudoJoystickY);
        length = sqrtf((f32) (mp->pseudoJoystickX * mp->pseudoJoystickX +
                              mp->pseudoJoystickY * mp->pseudoJoystickY));
        mp->unknown_0x328 = length / sqrtf(ax * ax + ay * ay);
        mp->unknown_0x328 = (s32) (100.0f * mp->unknown_0x328 + 0.5f) / 100.0f;
    }
}

void fn_801505B0(f32 * direction, f32 * magnitude)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_MOVE_POS)
    {
        *direction = mp->directionView;
        *magnitude = mp->xzSpeed;
    }
    else if (fn_8005873C())
    {
        *magnitude = 0.0f;
    }
    else
    {
        f32 length = distABf(0.0f, 0.0f, mp->pseudoJoystickX, mp->pseudoJoystickY);
        if (length >= 70.0f)
            length = 70.0f;
        f32 angle = angleABf(0.0f, 0.0f, mp->pseudoJoystickX, mp->pseudoJoystickY);
        if (length)
            angle = fn_8014F9F4(angle + mp->unknown_0x170);
        else
            angle = mp->directionWorld;
        *direction = angle;
        *magnitude = length;
    }
}

f32 fn_80150738()
{
    MarioWork * mp = marioGetPtr();
    // marioSetGravity asserts 0 <= type < MARIO_GRAVITY_MAX. US0 has no fallback.
    f32 axis;
    if (!marioCheck3d())
    {
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_DOWN:
                axis = mp->pseudoJoystickY;
                break;
            case MARIO_GRAVITY_UP:
                axis = -mp->pseudoJoystickY;
                break;
            case MARIO_GRAVITY_LEFT:
                axis = -mp->pseudoJoystickX;
                break;
            case MARIO_GRAVITY_RIGHT:
                axis = mp->pseudoJoystickX;
                break;
        }
    }
    else
    {
        axis = mp->pseudoJoystickY;
    }
    return axis;
}

s32 fn_80150860()
{
    f32 value = marioGetPtr()->unknown_0x328;
    if (!value)
        return 0;
    if (value > 0.95f)
        return 2;
    return 1;
}

bool fn_801508B0()
{
    return marioGetPtr()->unknown_0x328 > 0.95f;
}

bool fn_801508E4()
{
    if (!marioCheck3d())
        return fn_80150738() > 30.0f;
    return false;
}

bool fn_80150A30()
{
    bool active = false;
    if (!marioCheck3d())
    {
        if (marioGetPtr()->pseudoJoystickY < -30)
            active = true;
    }
    else
    {
        active = true;
    }
    return active;
}

bool fn_80150A88()
{
    return (marioGetPtr()->buttonsHeld & WPAD_BTN_2) != 0;
}

bool fn_80150AB0()
{
    MarioWork * mp = marioGetPtr();
    s32 other = mp->held1Time;
    bool active = false;
    if (mp->held2Time == 2)
    {
        if (other < 0)
            active = true;
        if (other >= 3)
            active = true;
    }
    return active;
}

bool fn_80150B00()
{
    return (marioGetPtr()->buttonsHeld & WPAD_BTN_1) != 0;
}

bool fn_80150B28()
{
    MarioWork * mp = marioGetPtr();
    s32 other = mp->held2Time;
    bool active = false;
    if (mp->held1Time == 3)
    {
        if (other < 0)
            active = true;
        if (other >= 2)
            active = true;
    }
    return active;
}

bool fn_80150B78()
{
    return (marioGetPtr()->buttonsPressed & WPAD_BTN_2) != 0;
}

bool fn_80150BA0()
{
    if ((u8) (marioGetPtr()->character - PLAYER_PEACH) <= PLAYER_LUIGI - PLAYER_PEACH)
        return false;
    return fn_801508E4();
}

bool fn_80150D0C()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->character)
    {
        case PLAYER_MARIO:
            if (mp->buttonsHeld & WPAD_BTN_A)
                return true;
            break;
        case PLAYER_PEACH:
            if (fn_801508E4())
                return true;
            break;
        case PLAYER_BOWSER:
            if (fn_801508E4())
                return true;
            break;
        case PLAYER_LUIGI:
            if (fn_801508E4())
                return true;
            break;
    }
    return false;
}

bool fn_8015110C()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->character)
    {
        case PLAYER_MARIO:
            if (mp->buttonsPressed & WPAD_BTN_A)
                return true;
            break;
        case PLAYER_PEACH:
            if (fn_801508E4())
                return true;
            break;
        case PLAYER_BOWSER:
            if (fn_801508E4())
                return true;
            break;
        case PLAYER_LUIGI:
            if (fn_801508E4())
                return true;
            break;
    }
    return false;
}

bool fn_8015150C()
{
    return fn_80150A88();
}

// NOT_DECOMPILED fn_80151534
bool fn_8015153C()
{
    marioGetPtr();
    if (fn_801508E4())
        return true;
    return false;
}

bool fn_801516A0()
{
    return fn_80150AB0();
}

// NOT_DECOMPILED fn_801516F0
void fn_801516F8()
{
    MarioWork * mp = marioGetPtr();
    mp->held1Time = -1;
    mp->held2Time = -1;
}

void fn_80151724()
{
    MarioWork * mp = marioGetPtr();
    if (mp->held1Time < 0)
    {
        if (mp->buttonsPressed & WPAD_BTN_1)
            mp->held1Time = 0;
    }
    else
    {
        if (mp->held1Time < 100)
            mp->held1Time++;
        if (!(mp->buttonsHeld & WPAD_BTN_1))
            mp->held1Time = -1;
    }
    if (mp->held2Time < 0)
    {
        if (mp->buttonsPressed & WPAD_BTN_2)
            mp->held2Time = 0;
    }
    else
    {
        if (mp->held2Time < 100)
            mp->held2Time++;
        if (!(mp->buttonsHeld & WPAD_BTN_2))
            mp->held2Time = -1;
    }
}

// NOT_DECOMPILED fn_801517D4
// NOT_DECOMPILED fn_801517F8

void fn_80151800()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & 0x3000) && mp->unknown_0x318[3] >= 140)
        mp->miscFlags |= 0x1000;
}

void fn_80151840()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & 0x1000)
    {
        if (mp->unknown_0x318[3] < 140)
            mp->miscFlags |= 0x2000;
        if (!(mp->buttonsHeld & 0x20))
            marioGetPtr()->miscFlags &= ~0x3000;
    }
}

s32 fn_8015189C()
{
    if (!marioCheck3d())
        return 0;
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(mp->camId);
    f32 cameraAngle = cam->targetAngle;
    f32 angle = reviseAngle(mp->unknown_0x218 - cameraAngle);
    if (angle < 45.0f || angle > 315.0f)
    {
        if (marioGetGravity() == MARIO_GRAVITY_UP)
            return 0;
        return 1;
    }
    if (angle < 135.0f)
        return 2;
    if (angle < 225.0f)
        return marioGetGravity() == MARIO_GRAVITY_UP;
    return 3;
}

typedef struct
{
/* 0x00 */ s32 direction;
/* 0x04 */ u8 unknown_0x04[0x1c - 0x04];
/* 0x1C */ NPCEntry * npc;
/* 0x20 */ s32 unknown_0x20;
/* 0x24 */ u8 unknown_0x24[8];
} MarioBalloonWork;
SIZE_ASSERT(MarioBalloonWork, 0x2c)

NPCEntry * fn_801C2B38(Unk arg);
EffEntry * fn_800C9AD4(s32 direction, NPCEntry * npc);
void fn_80151960();

static inline void clearBalloon()
{
    MarioWork * mp = marioGetPtr();
    if (mp->dispFlags & MARIO_DISP_FLAG_BALLOON)
    {
        mp->dispFlags &= ~MARIO_DISP_FLAG_BALLOON;
        effSoftDelete(mp->balloon);
        mp->balloon = NULL;
        mp->balloonNpc = NULL;
        mp->balloonDirection = -1;
    }
}

static inline s32 checkRideBalloon(HitObj * hit)
{
    MarioWork * mp = marioGetPtr();
    if (hit == NULL)
        return 0;
    if (hitGetAttr(hit) & 0x8000000)
    {
        CaseEntry * entry = caseCheckHitObj2(hit);
        if (entry != NULL)
        {
            if (!(mp->miscFlags & 0x4000) && (entry->flags & 0x40))
                return 0;
            return 1;
        }
    }
    return 0;
}

static inline s32 checkBalloonContacts()
{
    MarioWork * mp = marioGetPtr();
    s32 type = fn_80151CEC(mp->hitObjBalloon);
    if (type != 0)
        return type;
    type = checkRideBalloon(mp->hitObjRide);
    if (type != 0)
        return type;
    type = fn_80151CEC(mp->hitObjWallBack2D);
    if (type != 0)
        return type;
    return fn_80151CEC(mp->hitObjWallFront2D);
}

static inline s32 npcBalloonDirection(NPCEntry * npc)
{
    if (!marioCheck3d())
        return 0;
    MarioWork * mp = marioGetPtr();
    f32 cameraAngle = camGetPtr(mp->camId)->targetAngle;
    f32 angle = angleABf(mp->position.x, mp->position.z, npc->position.x, npc->position.z);
    angle = reviseAngle(angle - cameraAngle);
    if (angle < 45.0f || angle > 315.0f)
        return 0;
    if (angle < 135.0f)
        return 3;
    if (angle < 225.0f)
        return 1;
    return 2;
}

static inline void showBalloon(s32 direction, NPCEntry * npc)
{
    MarioWork * mp = marioGetPtr();
    if (mp->dispFlags & MARIO_DISP_FLAG_BALLOON)
        return;
    mp->dispFlags |= MARIO_DISP_FLAG_BALLOON;
    mp->balloon = fn_800C9AD4(direction, npc);
    mp->balloonNpc = npc;
    mp->balloonDirection = direction;
    if (!marioCheck3d())
    {
        MarioBalloonWork * balloon = (MarioBalloonWork *) mp->balloon->userWork;
        balloon->unknown_0x20 = 7;
    }
}

void fn_80151960()
{
    MarioWork * mp = marioGetPtr();
    NPCEntry * npc;
    s32 direction;
    s32 show = 0;
    if (!marioChkKey())
    {
        clearBalloon();
        return;
    }
    s32 type = checkBalloonContacts();
    if (type != 0 && (type == 1 || type == 2))
    {
        direction = fn_8015189C();
        show = 1;
    }

    npc = fn_801C2B38(mp->unknown_0x18);
    if (npc != NULL && fn_80145D40())
    {
        direction = npcBalloonDirection(npc);
        show = 1;
        if (mp->balloonNpc != npc || mp->balloonDirection != direction)
            clearBalloon();
    }
    else
    {
        npc = NULL;
        if (mp->balloonNpc != NULL)
            clearBalloon();
    }
    if (mp->airTimer || mp->ridePart != NULL ||
        (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
         mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_SLIT))
        show = 0;
    if (show)
        showBalloon(direction, npc);
    else
        clearBalloon();
}

static inline bool checkMobjFlags(MobjEntry * entry)
{
    if (entry == NULL)
        return false;
    return !(entry->flag4 & 1);
}

s32 fn_80151CEC(HitObj * hit)
{
    MarioWork * mp = marioGetPtr();
    if (hit == NULL)
        return 0;
    u32 attr = hitGetAttr(hit);
    if (attr & 0x80000000)
    {
        MobjEntry * entry = hit->owner.mobj;
        if (entry->flag0 & 0x80)
            return 0;
        if (entry->flag0 & 0x400000)
            return 2;
        if (checkMobjFlags(entry))
            return 3;
    }
    else if (attr & 0x8000000)
    {
        CaseEntry * caseEntry = caseCheckHitObj(hit);
        if (caseEntry != NULL)
        {
            if (!(mp->miscFlags & 0x4000) && (caseEntry->flags & 0x40))
                return 0;
            return 1;
        }
    }
    return 0;
}

void fn_80151DE0()
{
    marioGetPtr()->dispFlags &= ~MARIO_DISP_FLAG_CAM_ID;
}

// NOT_DECOMPILED fn_80151E0C
#define EXT_MAX 4
#define EXT_DL_SIZE 128


typedef struct
{
/* 0x00 */ SmartAllocation * image;
/* 0x04 */ GXTexObj obj;
/* 0x24 */ GXTexRegion region;
} MarioExtTexture;
SIZE_ASSERT(MarioExtTexture, 0x34)

typedef struct
{
    const char * group;
    const char * anim;
    f32 unknown_0x8;
} MarioExtPose;
SIZE_ASSERT(MarioExtPose, 0xc)

typedef struct
{
    s32 index;
    f32 key;
} MarioExtOrder;
SIZE_ASSERT(MarioExtOrder, 8)

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 unknown_0x1[3];
/* 0x04 */ u32 systemLevel;
/* 0x08 */ s32 partCount;
/* 0x0C */ MarioExtPart * parts;
/* 0x10 */ s32 textureCount;
/* 0x14 */ MarioExtTexture * textures;
/* 0x18 */ Mtx34 * matrices;
/* 0x1C */ f32 * positions;
/* 0x20 */ f32 * texCoords;
/* 0x24 */ u8 * displayLists;
/* 0x28 */ u32 * dl_size;
/* 0x2C */ MarioExtOrder * order;
/* 0x30 */ void (*update)();
/* 0x34 */ void (*display)();
/* 0x38 */ s32 currentTexture;
/* 0x3C */ u32 bankEnd;
/* 0x40 */ MarioExtPose * poses;
} MarioExtWork;
SIZE_ASSERT(MarioExtWork, 0x44)

extern MarioExtWork lbl_804CF0E8[EXT_MAX];
extern f32 lbl_803E7C80[8];
extern s32 anim_ext_tex_size;

void fn_80151E48();
void fn_80151E4C();
s32 fn_80151F50(s32 count, MarioExtPose * poses, void (*init)(s32), void (*update)(),
                void (*display)());
void fn_801521B8(s32 cameraId, void * param);
void fn_801524F8(s32 id);
void fn_80152658();
s32 fn_80152870(void * lhs, void * rhs);

static inline MarioExtWork * getExtWork(s32 id)
{
    SPM_ASSERT_(2348, 0 <= id && id < EXT_MAX, "id:%d", id)
    return &lbl_804CF0E8[id];
}

void fn_80151E48()
{
}

void fn_80151E4C()
{
}

MarioExtPart * fn_80151E50(s32 id)
{
    return getExtWork(id)->parts;
}

s32 fn_80151ED0(s32 id)
{
    return getExtWork(id)->partCount;
}

s32 fn_80151F50(s32 count, MarioExtPose * poses, void (*init)(s32), void (*update)(),
                void (*display)())
{
    MarioExtWork * wp;
    s32 i;
    for (i = 0; i < EXT_MAX; i++)
    {
        wp = getExtWork(i);
        if (!wp->active)
            break;
    }
    SPM_ASSERT_(2412, i < EXT_MAX, "MARIO_EXT:ワークが足りない")

    s32 textureCount = 0;
    MarioExtPose * pose = poses;
    while (pose->group)
    {
        pose++;
        textureCount++;
    }

    wp->systemLevel = 0;
    wp->parts = (MarioExtPart *) __memAlloc(HEAP_EXT, count * sizeof(MarioExtPart));
    wp->partCount = count;
    wp->textures = (MarioExtTexture *) __memAlloc(HEAP_EXT, textureCount * sizeof(MarioExtTexture));
    wp->textureCount = textureCount;
    wp->update = update ? update : fn_80151E48;
    wp->display = display ? display : fn_80151E4C;
    wp->matrices = (Mtx34 *) __memAlloc(HEAP_EXT, count * sizeof(Mtx34));
    wp->positions = (f32 *) __memAlloc(HEAP_EXT, textureCount * 12 * sizeof(f32));
    wp->texCoords = lbl_803E7C80;
    wp->displayLists = (u8 *) __memAlloc(HEAP_EXT, (u32) textureCount * EXT_DL_SIZE);
    DCInvalidateRange(wp->displayLists, (u32) textureCount * EXT_DL_SIZE);
    wp->dl_size = (u32 *) __memAlloc(HEAP_EXT, textureCount * sizeof(u32));
    wp->order = (MarioExtOrder *) __memAlloc(HEAP_EXT, count * sizeof(MarioExtOrder));
    memset(wp->parts, 0, wp->partCount * sizeof(MarioExtPart));
    for (s32 j = 0; j < wp->partCount; j++)
    {
        wp->order[j].index = j;
        wp->parts[j].matrix = &wp->matrices[j];
    }
    wp->poses = poses;
    dispEntry(CAM_ID_0, 7, 0.0f, fn_801521B8, wp);
    if (init)
        init(i);
    wp->active = true;
    return i;
}

void fn_8004B220(const char * group, const char * anim, f32 value, f32 scale,
                 GXTexObj * obj, SmartAllocation ** image, s32 * left, s32 * top,
                 s32 * right, s32 * bottom);

void fn_801521B8(s32 cameraId, void * param)
{
    (void) cameraId;
    MarioExtWork * wp = (MarioExtWork *) param;
    MarioExtPose * pose = wp->poses;
    MarioExtTexture * texture = wp->textures;
    anim_ext_tex_size = 0;
    for (s32 i = 0; i < wp->textureCount; i++, pose++, texture++)
    {
        s32 left, top, right, bottom;
        fn_8004B220(pose->group, pose->anim, pose->unknown_0x8, 4.0f, &texture->obj,
                    &texture->image, &left, &top, &right, &bottom);

        s32 index = 12 * i;
        wp->positions[index++] = 0.5f * left;
        wp->positions[index++] = 0.5f * -top;
        wp->positions[index++] = 0.0f;
        wp->positions[index++] = 0.5f * right;
        wp->positions[index++] = 0.5f * -top;
        wp->positions[index++] = 0.0f;
        wp->positions[index++] = 0.5f * right;
        wp->positions[index++] = 0.5f * -bottom;
        wp->positions[index++] = 0.0f;
        wp->positions[index++] = 0.5f * left;
        wp->positions[index++] = 0.5f * -bottom;
        wp->positions[index] = 0.0f;

        GXBeginDisplayList(&wp->displayLists[i * EXT_DL_SIZE], EXT_DL_SIZE);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        index = 4 * i;
        GXPosition1x16((u16) index++);
        GXTexCoord1x16(0);
        GXPosition1x16((u16) index++);
        GXTexCoord1x16(1);
        GXPosition1x16((u16) index++);
        GXTexCoord1x16(2);
        GXPosition1x16((u16) index);
        GXTexCoord1x16(3);
        GXEnd();
        wp->dl_size[i] = GXEndDisplayList();
        SPM_ASSERT_NM_(2542, wp->dl_size[i] < EXT_DL_SIZE)
    }
    SPM_ASSERT_(2545, anim_ext_tex_size < 512*1024,
                "EXT Texture を imgAlloc() で取り過ぎ [ %d ]", anim_ext_tex_size)
}

void fn_801524F8(s32 id)
{
    MarioExtWork * wp = getExtWork(id);
    if (wp->parts)
        __memFree(HEAP_EXT, wp->parts);
    if (wp->textures)
    {
        for (s32 i = 0; i < wp->textureCount; i++)
        {
            if (wp->textures[i].image)
                smartFree(wp->textures[i].image);
        }
        __memFree(HEAP_EXT, wp->textures);
    }
    if (wp->matrices)
        __memFree(HEAP_EXT, wp->matrices);
    if (wp->positions)
        __memFree(HEAP_EXT, wp->positions);
    if (wp->order)
        __memFree(HEAP_EXT, wp->order);
    if (wp->displayLists)
        __memFree(HEAP_EXT, wp->displayLists);
    if (wp->dl_size)
        __memFree(HEAP_EXT, wp->dl_size);
    memset(wp, 0, sizeof(MarioExtWork));
}

void fn_80152658()
{
    for (s32 i = 0; i < EXT_MAX; i++)
        fn_801524F8(i);
}

// NOT_DECOMPILED fn_80152694

s32 fn_80152870(void * lhs, void * rhs)
{
    MarioExtOrder * a = (MarioExtOrder *) lhs;
    MarioExtOrder * b = (MarioExtOrder *) rhs;
    if (a->key > b->key)
        return 1;
    if (a->key < b->key)
        return -1;
    return 0;
}

void fn_80152898(s32 id, s32 index)
{
    MarioExtWork * wp = getExtWork(id);
    MarioExtPart * part = &wp->parts[index];
    s32 textureId = part->textureId;
    if (wp->currentTexture != textureId)
    {
        MarioExtTexture * texture = &wp->textures[textureId];
        GXLoadTexObjPreLoaded(smartTexObj(&texture->obj, texture->image),
                              &texture->region, GX_TEXMAP0);
        wp->currentTexture = textureId;
    }
    Mtx34 mtx;
    PSMTXConcat(camGetCurPtr()->viewMtx, *part->matrix, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    if (part->flags & 1)
        GXSetZScaleOffset(0.1f, 0.0f);
    GXCallDisplayList(&wp->displayLists[part->textureId * EXT_DL_SIZE],
                      wp->dl_size[part->textureId]);
    if (part->flags & 1)
        GXSetZScaleOffset(1.0f, 0.0f);
}

void fn_801529EC(s32 id)
{
    (void) id;
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(true, GX_LEQUAL, true);
}

void fn_80152A44(s32 id)
{
    MarioExtWork * wp = getExtWork(id);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetArray(GX_VA_POS, wp->positions, sizeof(Vec3));
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetArray(GX_VA_TEX0, wp->texCoords, 2 * sizeof(f32));
    GXSetCullMode(GX_CULL_NONE);
}

void fn_80152B34(s32 id)
{
    MarioExtWork * wp = getExtWork(id);
    MarioExtTexture * texture = wp->textures;
    s32 i;
    u32 bank_addr = 0;
    GXInvalidateTexAll();
    for (i = 0; i < wp->textureCount; i++, texture++)
    {
        u32 size = GXGetTexBufferSize(GXGetTexObjWidth(&texture->obj),
                                      GXGetTexObjHeight(&texture->obj),
                                      GXGetTexObjFmt(&texture->obj), false, 0);
        SPM_ASSERT_(2778, bank_addr+size < 2*512*1024, "プレロードテクスチャ領域がいっぱい")
        if (bank_addr < 0x80000 && bank_addr + size >= 0x80000)
            bank_addr = 0x80000;
        GXInitTexPreLoadRegion(&texture->region, bank_addr, size, 0, 0);
        GXPreLoadEntireTexture(smartTexObj(&texture->obj, texture->image), &texture->region);
        bank_addr += size;
    }
    wp->bankEnd = bank_addr;
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
}

// NOT_DECOMPILED fn_80152CAC

void fn_80152CB0(s32 id)
{
    (void) id;
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
}

extern f32 lbl_803E7CC0[4];
f32 fn_80152D60();

f32 fn_80152D60()
{
    MarioWork * mp = marioGetPtr();
    const char * pose = mp->curPoseName;
    f32 offset = 0.0f;
    if (pose)
    {
        s8 character = mp->character;
        s32 type = -1;
        if (character == PLAYER_BOWSER)
        {
            if (strcmp(pose, "M_2a") == 0)
                type = 0;
        }
        else if (strcmp(pose, "M_2A") == 0)
            type = 0;
        else if (strcmp(pose, "I_2") == 0)
            type = 1;

        if (type >= 0)
        {
            offset = mp->scale.x * lbl_803E7CC0[character];
            if (type == 1 && character == PLAYER_MARIO)
                offset += 2.0f * mp->scale.x;
            if (mp->dispDirectionTarget > 90.0f && mp->dispDirectionTarget < 270.0f)
                offset = -offset;
        }
    }
    return offset;
}

typedef struct
{
    f32 width;
    f32 height;
} MarioScreenSize;

extern MarioScreenSize lbl_803E7CA0[4];
void fn_80152E84(s32 character, s32 zoom, s32 * left, s32 * top, s32 * widthOut,
                 s32 * heightOut, s32 align);
void fn_80153884(s32 x, s32 y, s32 width, s32 height, s32 * left, s32 * top);
void fn_80153458(s32 * left, s32 * top, s32 * widthOut, s32 * heightOut);

static inline void projectScreenOrigin(Vec3 origin, f32 * x, f32 * y, f32 * z)
{
    marioGetScreenPos(&origin, x, y, z);
}

static inline void adjustScreenSize(MarioWork * mp, f32 * width, f32 * height)
{
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
    {
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_DOWN:
            case MARIO_GRAVITY_UP:
                *width *= 0.75f;
                *width = (2.0f + *width) - fmodf(2.0f + *width, 4.0);
                break;
            default:
                if (!marioCheck3d())
                {
                    *height *= 0.75f;
                    *height = (2.0f + *height) - fmodf(2.0f + *height, 4.0);
                }
                else
                {
                    *width *= 0.75f;
                    *width = (2.0f + *width) - fmodf(2.0f + *width, 4.0);
                }
                break;
        }
    }
    if (*width < 8.0f)
        *width = 8.0f;
    if (*height < 8.0f)
        *height = 8.0f;
}

static inline f32 screenPadding()
{
    MarioWork * mp = marioGetPtr();
    f32 padding = 8.0f * mp->scale.y;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        padding = 0.4f * padding;
    return padding;
}

void fn_80152E84(s32 character, s32 zoom, s32 * left, s32 * top, s32 * widthOut,
                 s32 * heightOut, s32 align)
{
    MarioWork * mp = marioGetPtr();
    f32 width, height;
    if (mp->flags & 0x40000000)
    {
        width = 360.0f;
        height = 440.0f;
    }
    else if (mp->miscFlags & 0x800000)
    {
        width = mp->scale.x * lbl_803E7CA0[character].width;
        if (width < 110.0f)
            width = 110.0f;
        f32 shift = PSVECDotProduct(&mp->gravUnitUp, &mp->modelTranslation);
        height = mp->scale.y * (1.5f * shift + lbl_803E7CA0[character].height);
    }
    else
    {
        width = mp->scale.x * lbl_803E7CA0[character].width;
        height = mp->scale.y * lbl_803E7CA0[character].height;
    }

    f32 offset = fn_80152D60();
    if (zoom > 0)
    {
        CamEntry * cam = camGetPtr(CAM_ID_3D);
        f32 distance = camCheck3d(CAM_ID_3D) ? 315.8f : 660.0f;
        if (zoom != 2 || !(distance < cam->targetDistance))
        {
            f32 factor = distance / cam->targetDistance;
            width *= factor;
            height *= factor;
        }
    }
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        width = 0.4f * width;
        height = 0.4f * height;
        offset = 0.4f * offset + 2.0f * mp->scale.x;
    }
    adjustScreenSize(mp, &width, &height);

    f32 padding = screenPadding();
    // marioSetGravity asserts 0 <= type < MARIO_GRAVITY_MAX.
    f32 x, y, w, h;
    switch (mp->gravityType)
    {
        case MARIO_GRAVITY_DOWN:
            x = mp->framebufferPos.x - 0.5f * width;
            y = mp->framebufferPos.y - height;
            w = width;
            h = height + padding;
            break;
        case MARIO_GRAVITY_UP:
            x = mp->framebufferPos.x - 0.5f * width;
            y = mp->framebufferPos.y - padding;
            w = width;
            h = height + padding;
            break;
        case MARIO_GRAVITY_LEFT:
            if (!marioCheck3d())
            {
                x = mp->framebufferPos.x - padding;
                y = mp->framebufferPos.y - 0.5f * width;
                w = height + padding;
                h = width;
            }
            else
            {
                height *= 0.5f;
                x = mp->framebufferPos.x - 0.5f * width;
                y = mp->framebufferPos.y - 0.5f * height;
                w = width;
                h = height + padding;
            }
            break;
        case MARIO_GRAVITY_RIGHT:
            if (!marioCheck3d())
            {
                x = mp->framebufferPos.x - height;
                y = mp->framebufferPos.y - 0.5f * width;
                w = height + padding;
                h = width;
            }
            else
            {
                height *= 0.5f;
                x = mp->framebufferPos.x - 0.5f * width;
                y = mp->framebufferPos.y - 0.5f * height;
                w = width;
                h = height + screenPadding();
            }
            break;
    }
    x += offset;
    if (align)
    {
        w += 2.0f;
        h += 2.0f;
        x -= fmodf(x, 4.0);
        y -= fmodf(y, 4.0);
        w -= fmodf(w, 4.0);
        h -= fmodf(h, 4.0);
    }
    *left = (s32) x;
    *top = (s32) y;
    *widthOut = (s32) w;
    *heightOut = (s32) h;
}

void fn_80153458(s32 * left, s32 * top, s32 * widthOut, s32 * heightOut)
{
    MarioWork * mp = marioGetPtr();
    Mtx34 basis, scale, translation;
    Vec3 corners[4];
    f32 x, y, z;
    f32 width = mp->scale.x * lbl_803E7CA0[mp->character].width;
    f32 height = mp->scale.y * lbl_803E7CA0[mp->character].height;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 factor = (camCheck3d(CAM_ID_3D) ? 315.8f : 660.0f) / cam->targetDistance;
    width *= factor;
    height *= factor;
    f32 padding = screenPadding();

    Vec3 origin = {mp->unknown_0x130c[0][3], mp->unknown_0x130c[1][3], mp->unknown_0x130c[2][3]};
    projectScreenOrigin(origin, &x, &y, &z);
    corners[0].x = 0.5f * -width;
    corners[0].y = -height;
    corners[0].z = 0.0f;
    corners[1].x = 0.5f * width;
    corners[1].y = -height;
    corners[1].z = 0.0f;
    corners[2].x = 0.5f * width;
    corners[2].y = 0.0f;
    corners[2].z = 0.0f;
    corners[3].x = 0.5f * -width;
    corners[3].y = 0.0f;
    corners[3].z = 0.0f;

    basis[0][0] = mp->gravUnitRight.x;
    basis[1][0] = mp->gravUnitRight.y;
    basis[2][0] = mp->gravUnitRight.z;
    basis[0][1] = mp->gravUnitUp.x;
    basis[1][1] = mp->gravUnitUp.y;
    basis[2][1] = mp->gravUnitUp.z;
    basis[0][2] = mp->gravUnitForward.x;
    basis[1][2] = mp->gravUnitForward.y;
    basis[2][2] = mp->gravUnitForward.z;
    basis[0][3] = 0.0f;
    basis[1][3] = 0.0f;
    basis[2][3] = 0.0f;
    PSMTXScale(scale, -1.0f, 1.0f, 1.0f);
    PSMTXConcat(scale, basis, basis);
    PSMTXTrans(translation, x, y, 0.0f);
    PSMTXConcat(translation, basis, basis);
    PSMTXMultVec(basis, &corners[0], &corners[0]);
    PSMTXMultVec(basis, &corners[1], &corners[1]);
    PSMTXMultVec(basis, &corners[2], &corners[2]);
    PSMTXMultVec(basis, &corners[3], &corners[3]);

    f32 screenWidth, screenHeight;
    f32 maxX, minX, maxY, minY;
    maxX = minX = corners[0].x;
    maxY = minY = corners[0].y;
    for (s32 i = 1; i < 4; i++)
    {
        if (corners[i].x < minX)
            minX = corners[i].x;
        if (corners[i].x > maxX)
            maxX = corners[i].x;
        if (corners[i].y < minY)
            minY = corners[i].y;
        if (corners[i].y > maxY)
            maxY = corners[i].y;
    }

    if (!marioCheck3d())
    {
        screenWidth = maxX - minX;
        screenHeight = padding + (maxY - minY);
    }
    else
    {
        screenWidth = maxX - minX;
        screenHeight = padding + (maxY - minY);
        minX = x - 0.5f * screenWidth;
    }
    screenWidth += 2.0f;
    screenHeight += 2.0f;
    minX -= fmodf(minX, 4.0);
    minY -= fmodf(minY, 4.0);
    screenWidth -= fmodf(screenWidth, 4.0);
    screenHeight -= fmodf(screenHeight, 4.0);
    *left = (s32) minX;
    *top = (s32) minY;
    *widthOut = (s32) screenWidth;
    *heightOut = (s32) screenHeight;
}

void fn_80153884(s32 x, s32 y, s32 width, s32 height, s32 * left, s32 * top)
{
    MarioWork * mp = marioGetPtr();
    f32 padding = screenPadding();
    // Same four gravity modes as fn_80152E84.
    f32 minX, minY;
    switch (mp->gravityType)
    {
        case MARIO_GRAVITY_DOWN:
            minX = x - 0.5f * width;
            minY = y - (height - padding);
            break;
        case MARIO_GRAVITY_UP:
            minX = x - 0.5f * width;
            minY = y - padding;
            break;
        case MARIO_GRAVITY_LEFT:
            if (!marioCheck3d())
            {
                minX = x - padding;
                minY = y - 0.5f * height;
            }
            else
            {
                minX = x - 0.5f * width;
                minY = y - 0.5f * height;
            }
            break;
        case MARIO_GRAVITY_RIGHT:
            if (!marioCheck3d())
            {
                minX = x - (width - padding);
                minY = y - 0.5f * height;
            }
            else
            {
                minX = x - 0.5f * width;
                minY = y - 0.5f * height;
            }
            break;
    }
    f32 offset = fn_80152D60();
    if (mp->flags & MARIO_FLAG_BG_MODE)
        offset = 0.4f * offset + 2.0f * mp->scale.x;
    minX += offset;
    *left = (s32) minX;
    *top = (s32) minY;
}

extern MarioScreenSize lbl_803E7CD0[12];
extern f32 lbl_803E7D30[12];

void fn_80153BA0(s32 fairyId, s32 screenX, s32 screenY, s32 * left, s32 * top,
                 s32 * widthOut, s32 * heightOut);

void fn_80153BA0(s32 fairyId, s32 screenX, s32 screenY, s32 * left, s32 * top,
                 s32 * widthOut, s32 * heightOut)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_NM_(3313, fairyId >= ITEM_ID_FAIRY_START && fairyId < ITEM_ID_FAIRY_MAX)
    s32 index = fairyId - ITEM_ID_FAIRY_START;
    f32 width = lbl_803E7CD0[index].width;
    f32 height = lbl_803E7CD0[index].height;
    f32 offset = lbl_803E7D30[index];
    FairyEntry * fairy = fairyItemIdToPtr(fairyId);
    if (fairy && fairy->targetAngle > 90.0f && fairy->targetAngle < 270.0f)
        offset = -offset;

    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 factor = (camCheck3d(CAM_ID_3D) ? 315.8f : 660.0f) / cam->targetDistance;
    width *= factor;
    height *= factor;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        width = 0.4f * width;
        height = 0.4f * height;
        offset = 0.4f * offset + 2.0f;
    }
    adjustScreenSize(mp, &width, &height);

    f32 padding = screenPadding();
    f32 x, y, w, h;
    switch (mp->gravityType)
    {
        case MARIO_GRAVITY_DOWN:
            x = screenX - 0.5f * width;
            y = screenY - height;
            w = width;
            h = height + padding;
            break;
        case MARIO_GRAVITY_UP:
            x = screenX - 0.5f * width;
            y = screenY - padding;
            w = width;
            h = height + padding;
            break;
        case MARIO_GRAVITY_LEFT:
            if (!marioCheck3d())
            {
                x = screenX - padding;
                y = screenY - 0.5f * width;
                w = height + padding;
                h = width;
            }
            else
            {
                height *= 0.5f;
                x = screenX - 0.5f * width;
                y = screenY - 0.5f * height;
                w = width;
                h = height + screenPadding();
            }
            break;
        case MARIO_GRAVITY_RIGHT:
            if (!marioCheck3d())
            {
                x = screenX - height;
                y = screenY - 0.5f * width;
                w = height + padding;
                h = width;
            }
            else
            {
                height *= 0.5f;
                x = screenX - 0.5f * width;
                y = screenY - 0.5f * height;
                w = width;
                h = height + padding;
            }
            break;
    }
    x += offset;
    w += 2.0f;
    h += 2.0f;
    x -= fmodf(x, 4.0);
    y -= fmodf(y, 4.0);
    w -= fmodf(w, 4.0);
    h -= fmodf(h, 4.0);
    *left = (s32) x;
    *top = (s32) y;
    *widthOut = (s32) w;
    *heightOut = (s32) h;
}

void fn_80154100(const char * name, BOOL enable)
{
    if (enable)
    {
        func_8004f5c8(name);
        func_8008f2a4(name);
        fn_8002D78C(name);
        func_801c37e4(name);
        fn_80074E68(name);
        fn_8006325C(name);
    }
    else
    {
        func_8004f5f0(name);
        func_8008f324(name);
        fn_8002D7F8(name);
        func_801c3848(name);
        fn_80074ED0(name);
        fn_80063284(name);
    }
}

}
