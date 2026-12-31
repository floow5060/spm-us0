#pragma once

#include <common.h>
#include <spm/hitdrv.h>
#include <spm/npcdrv.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mario_hit)

USING(spm::hitdrv::HitObj)
USING(spm::npcdrv::NPCEntry)
USING(wii::mtx::Vec3)

// Shared by the Ghost Shroom status and its collision queries.
typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ s32 level;
/* 0x08 */ s32 animPoseId;
/* 0x0C */ s32 state;
/* 0x10 */ f32 timer;
/* 0x14 */ Vec3 position;
/* 0x20 */ Vec3 target;
/* 0x2C */ Vec3 startPosition;
/* 0x38 */ Vec3 displayPosition;
/* 0x44 */ Vec3 scale;
/* 0x50 */ f32 speed;
/* 0x54 */ f32 direction;
/* 0x58 */ f32 unknown_0x58;
/* 0x5C */ u8 unknown_0x5c[4];
/* 0x60 */ f32 unknown_0x60;
/* 0x64 */ Vec3 velocity;
/* 0x70 */ f32 width;
/* 0x74 */ f32 height;
/* 0x78 */ HitObj * wall;
/* 0x7C */ Vec3 right;
/* 0x88 */ Vec3 up;
/* 0x94 */ Vec3 forward;
/* 0xA0 */ s32 unknown_0xa0;
/* 0xA4 */ f32 startRotation[4];
/* 0xB4 */ f32 displayRotation[4];
/* 0xC4 */ u8 unknown_0xc4[0x10];
/* 0xD4 */ NPCEntry * targetNpc;
/* 0xD8 */ HitObj * hit;
/* 0xDC */ Vec3 delta;
/* 0xE8 */ u8 unknown_0xe8[8];
/* 0xF0 */ f32 unknown_0xf0;
/* 0xF4 */ u8 unknown_0xf4[0x11c - 0xf4];
} GhostShroomWork;
SIZE_ASSERT(GhostShroomWork, 0x11c)
OFFSET_ASSERT(GhostShroomWork, targetNpc, 0xd4)
OFFSET_ASSERT(GhostShroomWork, unknown_0xf0, 0xf0)

HitObj * fn_8013E954(GhostShroomWork * move, Vec3 * pos);
HitObj * fn_8013ED1C(GhostShroomWork * move, Vec3 * pos, Vec3 * normal);
HitObj * fn_8013FE70(GhostShroomWork * move, Vec3 * pos, Vec3 * normal, f32 speed, f32 angle, f32 step);

void clear_hitobj_ride();
void fn_80130AA4();
void fn_80130B98();
void fn_80130C14();
f32 fn_80130D24();
f32 fn_80130D64();
f32 fn_80130E40();
f32 fn_80131090();
f32 fn_801311A8();
f32 fn_801311E0();
s32 fn_801312AC();
void fn_8013130C();
void fn_8013146C();
void fn_80131C4C(s32 index, Vec3 * center);
f32 fn_80131ED0(s32 index);
f32 fn_801320CC(s32 index);
HitObj * fn_80132584(Vec3 * pos, Vec3 * dir, Vec3 * point, Vec3 * normal, f32 * distance);
HitObj * fn_801329FC();
HitObj * fn_8013C93C(Vec3 * pos, f32 * y, f32 * distance, s32 multiRow, s32 mode,
                     f32 height, f32 width);
HitObj * fn_8013D194(Vec3 * pos, f32 * y, f32 * distance, s32 multiRow, s32 mode,
                     f32 height, f32 width);
HitObj * fn_80133224(Vec3 * pos, Vec3 * point, f32 distance);
s32 marioGetNumHitParts();
f32 marioGetWidth();
f32 marioGetHeight();
f32 marioGetHitboxWidth();
void clear_hitobj_hammer_wall();

HitObj * fn_8013435C(Vec3 * pos, f32 * out1, f32 * out2, f32 param1, f32 param2);

void func_80133dbc();
void marioJumpNpc(f32 bounceEjection, f32 jumpEjection, Vec3 * direction, BOOL moving, NPCEntry * npc);
void func_80131ee8();
void fn_801421C4(f32 springParam);
// more

CPP_WRAPPER_END()
