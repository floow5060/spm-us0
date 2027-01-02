// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling_contact.h>
#include <spm/spmario_snd.h>

extern "C" {

void fn_1_4DE2C(FallingPlayer * player);

void fn_1_4DFDC(FallingObject * object);

void fn_1_4DFDC(FallingObject * object)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    if (player->damageTimer <= lbl_1_rodata_484C8[ZERO])
    {
        fn_1_5DE4C(&player->lives);
        fn_1_4DE2C(player);
        fn_1_612BC(200);
        player->state = 5;
        player->unknown_0x310 = 0;
        player->hitPosition.x = player->position.x;
        player->hitPosition.y = player->position.y;
        player->hitPosition.z = player->position.z;
        setPlayerAnimation(33);
        player->unknown_0x44 = lbl_1_rodata_484C8[ZERO];
        player->spinTime = lbl_1_rodata_484C8[ZERO];
        player->unknown_0x2F4 = lbl_1_rodata_484C8[ZERO];
        player->unknown_0x2EC = lbl_1_rodata_484C8[ZERO];
        if ((u32) player->spinSound != 0xffffffff)
        {
            spsndSFXOff(player->spinSound);
            player->spinSound = -1;
        }
        if (player->spinEffect != NULL)
        {
            effSoftDelete(player->spinEffect);
            player->spinEffect = NULL;
        }

        if (lbl_1_bss_E7C->player.unknown_0x2C > lbl_1_rodata_484C8[ZERO])
            lbl_1_bss_E7C->player.angle = lbl_1_rodata_484C8[16];
        else
            lbl_1_bss_E7C->player.angle = lbl_1_rodata_484C8[ZERO];
        if (fn_1_5DEF8(&player->lives) <= 0)
        {
            lbl_1_bss_E7C->seconds = lbl_1_bss_E7C->unknown_0xC;
            player->unknown_0x4C = lbl_1_rodata_484C8[ZERO];
            spsndSFXOn(lbl_1_rodata_480B4 + 725);
        }

        if (player->position.x < object->position.x)
            player->knockback = lbl_1_rodata_484C8[65];
        else
            player->knockback = lbl_1_rodata_484C8[29];
    }
}

}
