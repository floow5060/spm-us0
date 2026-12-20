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

CPP_WRAPPER_END()
