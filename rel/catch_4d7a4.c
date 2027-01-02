// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling_contact.h>
#include <spm/spmario_snd.h>

extern "C" {

EffEntry * fn_80251F88(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, s32 cameraId);

void fn_1_4D7A4(FallingObject * object);

void fn_1_4D7A4(FallingObject * object)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    addPoints(object);
    player->spinTime = lbl_1_rodata_484C8[63];
    player->unknown_0x2EC = lbl_1_rodata_484C8[ZERO];
    setPlayerAnimation(32);
    spsndSFXOn(lbl_1_rodata_480B4 + 331);
    object->flags |= 0x80000000;

    if ((u32) player->spinSound != 0xffffffff)
        spsndSFXOff(player->spinSound);
    if (player->spinEffect != NULL)
        effSoftDelete(player->spinEffect);
    player->spinEffect = fn_80251F88(0, player->position.x, player->position.y,
        player->position.z, lbl_1_rodata_484C8[2], lbl_1_rodata_484C8[2], CAM_ID_3D);
    player->spinSound = spsndSFXOn(lbl_1_rodata_480B4 + 378);
}

}
