// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling_contact.h>
#include <spm/spmario_snd.h>

extern "C" {

EffEntry * fn_8024BFA4(s32 type, f32 x, f32 y, f32 z, s32 cameraId);

void fn_1_4D680(FallingObject * object);

void fn_1_4D680(FallingObject * object)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    addPoints(object);
    fn_1_5DE9C(&player->lives);
    spsndSFXOn(lbl_1_rodata_480B4 + 355);
    Vec3 position = player->position;
    fn_8024BFA4(0, position.x, position.y, position.z, CAM_ID_2D);
    spsndSFXOn(lbl_1_rodata_480B4 + 331);
    object->flags |= 0x80000000;
}

}
