// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling_contact.h>
#include <spm/spmario_snd.h>

extern "C" {

void fn_1_4D92C(s32 arg0, s32 arg1, s32 arg2);

void fn_1_4DD28(FallingObject * object);

void fn_1_4DD28(FallingObject * object)
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    addPoints(object);
    spsndSFXOn(lbl_1_rodata_480B4 + 331);
    spsndSFXOn(lbl_1_rodata_480B4 + 426);
    if (player->state == 1)
    {
        fn_1_4D92C(0, 0, 1);
        lbl_1_bss_E7C->unknown_0x713C = lbl_1_rodata_484C8[64];
        object->flags |= 0x80000000;
    }
}

}
