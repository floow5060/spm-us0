#pragma once

#include <rel/falling.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>

extern "C" {

const char * fn_801BEB94(NPCTribeAnimDef * defs, s32 id);

static inline void setPlayerAnimation(s32 id)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    if (player->poseId >= 0)
    {
        animPoseSetAnim(player->poseId, fn_801BEB94(player->animations, id), true);
        player->animation = id;
        player->unknown_0x304 = lbl_1_rodata_484C8[ZERO];
        player->unknown_0x308 = lbl_1_rodata_484C8[ZERO];
    }
}

static inline void addPoints(FallingObject * object)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    FallingDef * def = &lbl_1_data_161A28[object->type];
    player->score += def->points;
    fn_1_5E170(&lbl_1_bss_E7C->counter, player->score);
    Vec3 point;
    getScreenPoint(&object->position, &point);
    point.y += lbl_1_rodata_484C8[38];
    fn_1_60F14(&lbl_1_bss_E7C->effects, point, def->points);
}

}
