#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <spm/npcdrv.h>
#include <rel/arcade.h>
#include <wii/mtx.h>

typedef struct FallingObject FallingObject;
typedef void (FallingCallback)(FallingObject * object);

struct FallingObject
{
/* 0x00 */ u8 unknown_0x0[4];
/* 0x04 */ u32 flags;
/* 0x08 */ s32 poseId;
/* 0x0C */ Vec3 position;
/* 0x18 */ s32 type;
/* 0x1C */ f32 fallSpeed;
/* 0x20 */ u8 unknown_0x20[8];
/* 0x28 */ f32 angle;
/* 0x2C */ Vec3 pivot;
/* 0x38 */ FallingCallback * update;
/* 0x3C */ FallingCallback * onContact;
/* 0x40 */ f32 velocityX;
/* 0x44 */ f32 elapsed;
/* 0x48 */ EffEntry * effect;
};
SIZE_ASSERT(FallingObject, 0x4C)
OFFSET_ASSERT(FallingObject, update, 0x38)
OFFSET_ASSERT(FallingObject, effect, 0x48)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ const char * model;
/* 0x08 */ u8 unknown_0x8[4];
/* 0x0C */ s32 points;
/* 0x10 */ u8 unknown_0x10[4];
/* 0x14 */ f32 height;
/* 0x18 */ u8 unknown_0x18[0x2C - 0x18];
/* 0x2C */ f32 offsetY;
/* 0x30 */ u8 unknown_0x30[4];
/* 0x34 */ f32 scale;
/* 0x38 */ FallingCallback * update;
/* 0x3C */ FallingCallback * onContact;
} FallingDef;
SIZE_ASSERT(FallingDef, 0x40)

typedef struct
{
/* 0x000 */ s32 character;
/* 0x004 */ s32 poseId;
/* 0x008 */ u8 unknown_0x8[8];
/* 0x010 */ Vec3 position;
/* 0x01C */ u8 unknown_0x1C[0x28 - 0x1C];
/* 0x028 */ f32 angle;
/* 0x02C */ f32 unknown_0x2C;
/* 0x030 */ u8 unknown_0x30[4];
/* 0x034 */ Vec3 hitPosition;
/* 0x040 */ u8 unknown_0x40[4];
/* 0x044 */ f32 unknown_0x44;
/* 0x048 */ u8 unknown_0x48[4];
/* 0x04C */ f32 unknown_0x4C;
/* 0x050 */ s32 state;
/* 0x054 */ s32 score;
/* 0x058 */ s32 timeScore;
/* 0x05C */ s32 lifeScore;
/* 0x060 */ s32 unknown_0x60;
/* 0x064 */ f32 damageTimer;
/* 0x068 */ u8 unknown_0x68[0x74 - 0x68];
/* 0x074 */ NPCTribeAnimDef * animations;
/* 0x078 */ u8 unknown_0x78[8];
/* 0x080 */ f32 height;
/* 0x084 */ u8 unknown_0x84[4];
/* 0x088 */ ArcadeLives lives;
/* 0x2AC */ u8 unknown_0x2AC[0x2D8 - 0x2AC];
/* 0x2D8 */ f32 unknown_0x2D8;
/* 0x2DC */ u8 unknown_0x2DC[0x2EC - 0x2DC];
/* 0x2EC */ f32 unknown_0x2EC;
/* 0x2F0 */ f32 spinTime;
/* 0x2F4 */ f32 unknown_0x2F4;
/* 0x2F8 */ s32 spinSound;
/* 0x2FC */ EffEntry * spinEffect;
/* 0x300 */ s32 animation;
/* 0x304 */ f32 unknown_0x304;
/* 0x308 */ f32 unknown_0x308;
/* 0x30C */ f32 knockback;
/* 0x310 */ s32 unknown_0x310;
} FallingPlayer;
SIZE_ASSERT(FallingPlayer, 0x314)
OFFSET_ASSERT(FallingPlayer, lives, 0x88)

typedef struct
{
/* 0x0000 */ u32 state;
/* 0x0004 */ u8 unknown_0x4[4];
/* 0x0008 */ f32 elapsed;
/* 0x000C */ f32 unknown_0xC;
/* 0x0010 */ u8 unknown_0x10[4];
/* 0x0014 */ f32 seconds;
/* 0x0018 */ u8 unknown_0x18[0x30 - 0x18];
/* 0x0030 */ f32 delta;
/* 0x0034 */ f32 platformAngle;
/* 0x0038 */ f32 targetAngle;
/* 0x003C */ FallingPlayer player;
/* 0x0350 */ FallingObject objects[300];
/* 0x5C60 */ u8 unknown_0x5C60[0x6864 - 0x5C60];
/* 0x6864 */ ArcadeScore counter;
/* 0x6880 */ u8 unknown_0x6880[0x6958 - 0x6880];
/* 0x6958 */ ArcadeEffects effects;
/* 0x7128 */ u8 unknown_0x7128[0x7138 - 0x7128];
/* 0x7138 */ f32 resultX;
/* 0x713C */ f32 unknown_0x713C;
/* 0x7140 */ u8 unknown_0x7140[0x7184 - 0x7140];
/* 0x7184 */ s32 itemCount;
/* 0x7188 */ s32 itemLimit;
/* 0x718C */ s32 itemTypes[20];
/* 0x71DC */ f32 itemTimers[20];
/* 0x722C */ u8 unknown_0x722C[0xC];
} FallingWork;
SIZE_ASSERT(FallingWork, 0x7238)
OFFSET_ASSERT(FallingWork, objects, 0x350)

extern "C" const char lbl_1_rodata_480B4[];
extern "C" void fn_1_60F14(ArcadeEffects * work, Vec3 position, s32 value);
extern "C" void fn_1_612BC(s32 value);
extern "C" FallingWork * lbl_1_bss_E7C;
extern "C" const f32 lbl_1_rodata_484C8[];
extern "C" FallingDef lbl_1_data_161A28[10];

enum
{
    ZERO = 3, INITIAL_SPEED = 15, SPIN_FACTOR = 22, ROTATION_SPEED = 24,
    MODEL_SCALE = 41, RADIANS = 46, HALF_GRAVITY = 51, BOTTOM = 57,
    EFFECT_SIZE, X_LIMIT, TOP
};
