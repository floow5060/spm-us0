#pragma once

#include <common.h>
#include <spm/mario.h>
#include <spm/mario_sbr.h>

CPP_WRAPPER(spm::mario_motion)

USING(spm::mario_sbr::MarioExtPose)
USING(spm::mario::MarioMotFuncs)
USING(spm::mario::MarioWork)
USING(spm::mario::MarioJumpFallPara)

USING(spm::hitdrv::HitObj)
USING(wii::mtx::Vec3)

typedef struct _MotionEntry
{
/* 0x00 */ u32 flags;
/* 0x04 */ s32 state;
/* 0x08 */ s32 textureId;
/* 0x0C */ s32 firstFrame;
/* 0x10 */ s32 endFrame;
/* 0x14 */ Vec3 position;
/* 0x20 */ Vec3 offset;
/* 0x2C */ Vec3 alternateOffset;
/* 0x38 */ Vec3 older;
/* 0x44 */ Vec3 previous;
/* 0x50 */ HitObj * floor;
/* 0x54 */ HitObj * hit;
/* 0x58 */ u8 unknown_0x58[4];
/* 0x5C */ f32 speed;
/* 0x60 */ f32 direction;
/* 0x64 */ f32 angle;
/* 0x68 */ f32 targetAngle;
/* 0x6C */ f32 turnTimer;
/* 0x70 */ MarioJumpFallPara jump;
/* 0xA4 */ Vec3 previousPosition;
/* 0xB0 */ struct _MotionEntry * prev;
/* 0xB4 */ struct _MotionEntry * next;
} MotionEntry;
SIZE_ASSERT(MotionEntry, 0xb8)
OFFSET_ASSERT(MotionEntry, jump, 0x70)

typedef struct
{
/* 0x00 */ s32 character;
/* 0x04 */ s32 extId;
/* 0x08 */ s32 animPoseId;
/* 0x0C */ MarioExtPose * poses;
/* 0x10 */ f32 jumpDelay;
/* 0x14 */ s32 count;
/* 0x18 */ MotionEntry entries[1]; // variable count
} MotionGroup;
OFFSET_ASSERT(MotionGroup, entries, 0x18)

enum
{
    JUMP_SPEED, JUMP_ACCEL, JUMP_PARAM3, JUMP_PARAM4,
    FALL_SPEED, FALL_ACCEL, FALL_PARAM3, FALL_PARAM4,
    FAST_JUMP_SPEED, FAST_JUMP_ACCEL, FAST_JUMP_PARAM3, FAST_JUMP_PARAM4,
    JUMP_CURVE_PARAMS,
    JUMP_UNKNOWN_12 = JUMP_CURVE_PARAMS, JUMP_TERMINAL, THUDLEY_TERMINAL,
    JUMPPARA_MAX
};

extern f32 lbl_803E7448[4][JUMPPARA_MAX];

void fn_80144570(MotionEntry * entry);

void marioMotion();

void marioChgMot(s32 nextMotionId);

void marioChgMotSub(s32 motionId, s32 param_2);
void marioChgMot2(s32 motionId);
void marioClearJumpPara(MarioJumpFallPara * jump);
void fn_80142AD4(f32 * speed, f32 * accel, f32 * param3, f32 * param4);
f32 fn_801435D4();
f32 fn_80143628();
f32 fn_8014462C();
s32 fn_8014630C();
s32 fn_80146330();
s32 fn_80146528();
bool fn_801465E4();
bool fn_801466F4();
bool fn_801467C0();
void fn_801437E8(MarioJumpFallPara * jump);
f32 fn_80143A04(MarioJumpFallPara * jump);
void fn_80144228(f32 speed, f32 accel, f32 param3, f32 param4);
void fn_80144318(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4);
void fn_80144378(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4,
                 f32 terminal);
void fn_801443F0(MarioJumpFallPara * jump);
s32 fn_8014597C();
s32 fn_80145A50();
s32 fn_80145BDC();
s32 fn_80145D40();
s32 fn_80145DFC();
s32 fn_80146008();
UNKNOWN_FUNCTION(func_801435a0)
void marioSetJumpPara();
void marioSetFallPara();
UNKNOWN_FUNCTION(func_801440a0)
UNKNOWN_FUNCTION(func_801440f4)
UNKNOWN_FUNCTION(marioGetJumpParaDef)
UNKNOWN_FUNCTION(func_801442b4)
UNKNOWN_FUNCTION(func_801444d0)
f32 marioCalcFramesToPeak(f32 param_1, f32 param_2, f32 param_3, f32 param_4);
f32 marioCalcFramesToTerminalVel(f32 initJumpYSpeed, f32 jumpAccel, f32 param_3, f32 param_4, f32 terminalVelocity);
f32 marioSetJumpParaDirect(f32 param_1, f32 param_2, f32 param_3, f32 param_4);
UNKNOWN_FUNCTION(func_80144cf4)
UNKNOWN_FUNCTION(func_80144de4)
UNKNOWN_FUNCTION(func_80144e44)
UNKNOWN_FUNCTION(func_80144ebc)
UNKNOWN_FUNCTION(func_80144f44)
UNKNOWN_FUNCTION(func_8014503c)
UNKNOWN_FUNCTION(func_801450f8)
UNKNOWN_FUNCTION(func_80145108)
UNKNOWN_FUNCTION(func_80145174)
void marioJump();
void marioFall();
UNKNOWN_FUNCTION(marioLandCamShake)
UNKNOWN_FUNCTION(marioLandon)
UNKNOWN_FUNCTION(func_80146448)
UNKNOWN_FUNCTION(func_8014651c)
s32 marioEndMotIfJump();
UNKNOWN_FUNCTION(func_801466a8)
UNKNOWN_FUNCTION(func_8014680c)
UNKNOWN_FUNCTION(func_801468c8)
UNKNOWN_FUNCTION(func_80146ae8)
UNKNOWN_FUNCTION(func_80146cf0)
UNKNOWN_FUNCTION(func_80146e00)
UNKNOWN_FUNCTION(func_80146e24)
bool func_80146f0c();
UNKNOWN_FUNCTION(func_8014701c)
UNKNOWN_FUNCTION(func_801470d8)
UNKNOWN_FUNCTION(func_801471e8)
UNKNOWN_FUNCTION(func_801472b4)
UNKNOWN_FUNCTION(func_801472ec)
UNKNOWN_FUNCTION(func_8014744c)
void marioChangeCharacter(s32 charMode);
void _marioChangeCharacter(s32 character);
UNKNOWN_FUNCTION(func_80147748)
UNKNOWN_FUNCTION(mot_character_change)

void marioChangePixl(s32 prevPixl, s32 newPixl);

UNKNOWN_FUNCTION(func_80147f14)
UNKNOWN_FUNCTION(mot_pixl_change)

s32 marioCheckCharAbilityCanUse();

UNKNOWN_FUNCTION(func_801487b0)
void marioChgMotCharAbility();
UNKNOWN_FUNCTION(func_80148870)
UNKNOWN_FUNCTION(func_80148928)
UNKNOWN_FUNCTION(mot_dummy)
void mot_22(MarioWork * mp);
void mot_23(MarioWork * mp);
void func_80148c28(MarioWork * mw, s32 param_2, s32 param_3);
UNKNOWN_FUNCTION(func_80149680)
UNKNOWN_FUNCTION(func_801496cc)
void mot_parasol_guard(MarioWork * mp);
void mot_75_post(MarioWork * mp);
UNKNOWN_FUNCTION(func_80149f90)
UNKNOWN_FUNCTION(func_8014a0f0)
UNKNOWN_FUNCTION(func_8014a2bc)
void mot_fire(MarioWork * mp);
void mot_fire_post(MarioWork * mp);
UNKNOWN_FUNCTION(func_8014ab68)
UNKNOWN_FUNCTION(func_8014abf8)
UNKNOWN_FUNCTION(func_8014acbc)
void mot_talk(MarioWork * mp);
void mot_29(MarioWork * mp);
UNKNOWN_FUNCTION(func_8014b518)
void mot_28(MarioWork * mp);
UNKNOWN_FUNCTION(mot_28_post)
void mot_31(MarioWork * mp);
UNKNOWN_FUNCTION(mot_31_post)
void mot_32(MarioWork * mp);
void mot_32_post(MarioWork * mp);
void mot_33(MarioWork * mp);
UNKNOWN_FUNCTION(func_8014be7c)
void mot_34(MarioWork * mp);
void mot_34_post(MarioWork * mp);

int boomerFuseMain(void* boomerWork);

extern MarioMotFuncs marioMotTbl[78]; // index motion id

extern f32 marioJumpFallParaDefs[4][15]; // index character id

CPP_WRAPPER_END()
