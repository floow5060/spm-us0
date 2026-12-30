#pragma once

#include <common.h>
#include <spm/hitdrv.h>
#include <spm/npcdrv.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mario_hit)

USING(spm::hitdrv::HitObj)
USING(spm::npcdrv::NPCEntry)
USING(wii::mtx::Vec3)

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
