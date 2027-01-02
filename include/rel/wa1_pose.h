#pragma once

#include <common.h>
#include <wii/os/OSTime.h>

typedef struct
{
    const char * model;
    const char * animation;
    f32 frame;
} StagePose;
SIZE_ASSERT(StagePose, 0xC)

enum { MODEL_COUNT = 12, R_FRAME_STEP = 1, S_FRAME_STEP = 2 };

typedef struct
{
/* 0x00 */ char model[16];
/* 0x10 */ char animation[16];
/* 0x20 */ f32 lastFrame;
/* 0x24 */ s32 first;
/* 0x28 */ s32 count;
} PoseGroup;
SIZE_ASSERT(PoseGroup, 0x2C)

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 target;
/* 0x18 */ f32 speed;
/* 0x1C */ f32 angle;
/* 0x20 */ s32 delay;
/* 0x24 */ s32 groupIndex;
/* 0x28 */ OSTime start;
/* 0x30 */ s32 variant;
/* 0x34 */ u8 jumping;
/* 0x35 */ u8 unknown_0x35[0x38 - 0x35];
/* 0x38 */ f32 gravity;
/* 0x3C */ s16 jumpFrames;
/* 0x3E */ u8 unknown_0x3E[2];
/* 0x40 */ f32 velocityY;
/* 0x44 */ u8 unknown_0x44[4];
} Wa1Actor;
SIZE_ASSERT(Wa1Actor, 0x48)
OFFSET_ASSERT(Wa1Actor, groupIndex, 0x24)
OFFSET_ASSERT(Wa1Actor, start, 0x28)
OFFSET_ASSERT(Wa1Actor, velocityY, 0x40)

typedef struct
{
/* 0x000 */ s32 count;
/* 0x004 */ Wa1Actor * entries;
/* 0x008 */ PoseGroup groups[32];
/* 0x588 */ s32 groupCount;
/* 0x58C */ StagePose * poses;
/* 0x590 */ s32 poseIds[MODEL_COUNT];
/* 0x5C0 */ u8 unknown_0x5C0[0x610 - 0x5C0];
} Wa1PoseWork;
SIZE_ASSERT(Wa1PoseWork, 0x610)
OFFSET_ASSERT(Wa1PoseWork, poses, 0x58C)
OFFSET_ASSERT(Wa1PoseWork, poseIds, 0x590)

extern "C" Wa1PoseWork * lbl_1_data_D00E8;
extern "C" const char * lbl_1_data_D00F0[MODEL_COUNT];
extern "C" const char lbl_1_rodata_2B34C[];
extern "C" const f32 lbl_1_rodata_2B428[];

// Offsets into the wa1_02.c string pool.
enum
{
    EMPTY_NAME = 0, FILE_NAME = 1, MISSING_CHECK = 10, MISSING_MESSAGE = 12,
    SMRA1 = 40, R_1 = 48, SMRA2 = 52, SMRA3 = 60, S_1 = 68,
    SMRC1 = 72, SMRC2 = 80, SMRC3 = 88,
    COUNT_CHECK = 96, COUNT_MESSAGE = 106
};
