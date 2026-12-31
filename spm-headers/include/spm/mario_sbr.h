#pragma once

#include <common.h>
#include <spm/mario.h>

CPP_WRAPPER(spm::mario_sbr)

void marioAdjustMoveDir();
void marioFaceLeft();
void marioFaceRight();
bool marioCheck1HeldFor3();
f32 revise360(f32);
void toMovedir2(f32, f32);
bool marioCheck2HeldFor2();
void marioSetDispCamId(s32 camId);

f32 fn_8014F9F4(f32 angle);
f32 fn_8014FA28(f32 angle);
f32 fn_8014FB94(f32 angle);
void fn_80150050(f32 frames, f32 direction, f32 speed);

USING(wii::mtx::Mtx34)

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ Mtx34 * matrix;
/* 0x08 */ s32 textureId;
/* 0x0C */ f32 angle;
} MarioExtPart;
SIZE_ASSERT(MarioExtPart, 0x10)

typedef struct
{
    const char * group;
    const char * anim;
    f32 unknown_0x8;
} MarioExtPose;
SIZE_ASSERT(MarioExtPose, 0xc)

s32 fn_80151F50(s32 count, MarioExtPose * poses, void (*init)(s32), void (*update)(),
                void (*display)());
void fn_80152898(s32 id, s32 index);
void fn_801529EC(s32 id);
void fn_80152A44(s32 id);
void fn_80152B34(s32 id);
void fn_80152CB0(s32 id);
void fn_80152CAC(s32 id);
MarioExtPart * fn_80151E50(s32 id);
s32 fn_80151ED0(s32 id);

CPP_WRAPPER_END()
