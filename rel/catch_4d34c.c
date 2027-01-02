// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling_contact.h>
#include <spm/spmario_snd.h>

extern "C" {

void fn_1_4D200(FallingObject * object);
void fn_1_4DFDC(FallingObject * object);
EffEntry * fn_8024D860(s32 type, f32 x, f32 y, f32 z);

void fn_1_4D34C(FallingObject * object);

void fn_1_4D34C(FallingObject * object)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    FallingDef * def = &lbl_1_data_161A28[object->type];
    if (player->spinTime > lbl_1_rodata_484C8[ZERO])
    {
        object->onContact = NULL;
        object->update = fn_1_4D200;
        object->velocityX = lbl_1_rodata_484C8[TOP];
        if (object->position.x < player->position.x)
            object->velocityX *= lbl_1_rodata_484C8[4];
        object->elapsed = lbl_1_rodata_484C8[ZERO];
        player->unknown_0x2F4 = lbl_1_rodata_484C8[2];
        setPlayerAnimation(32);

        player->score += def->points;
        fn_1_5E170(&lbl_1_bss_E7C->counter, player->score);
        Vec3 point = object->position;
        getScreenPoint(&point, &point);
        point.y += lbl_1_rodata_484C8[61];
        fn_1_60F14(&lbl_1_bss_E7C->effects, point, def->points);
        spsndSFXOn_3D(lbl_1_rodata_480B4 + 318, &object->position);

        Vec3 hit;
        hit.x = lbl_1_rodata_484C8[14] * (player->position.x + object->position.x);
        hit.y = lbl_1_rodata_484C8[14] * (def->offsetY + (object->position.y +
            (player->position.y + lbl_1_rodata_484C8[14] * player->height) + lbl_1_rodata_484C8[14] * def->height));
        hit.z = lbl_1_rodata_484C8[62] + player->position.z;
        fn_8024D860(0, hit.x, hit.y, hit.z);
    }
    else
    {
        fn_1_4DFDC(object);
    }
}

}
