// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/camdrv.h>
#include <spm/spmario_snd.h>
#include <spm/animdrv.h>
#include <spm/system.h>
#include <spm/mario.h>
#include <spm/dispdrv.h>
#include <spm/wpadmgr.h>
#include <wii/wpad.h>

extern "C" {

enum { RESULT_START = 0x10000000, RESULT_ENTER, RESULT_WAIT, RESULT_EXIT };

void fn_1_4F9AC(s32 cameraId, void * param);

s32 fn_1_4F754();

s32 fn_1_4F754()
{
    FallingPlayer * player = &lbl_1_bss_E7C->player;
    switch (lbl_1_bss_E7C->state)
    {
        case RESULT_START:
            lbl_1_bss_E7C->state++;
            player->timeScore = (s32) (lbl_1_rodata_484C8[27] * lbl_1_bss_E7C->seconds) / 10 * 10;
            player->lifeScore = fn_1_5DEF8(&player->lives) * 100;
            player->unknown_0x60 = player->score;
            lbl_1_bss_E7C->resultX = lbl_1_rodata_484C8[37];
            lbl_1_bss_E7C->elapsed = lbl_1_rodata_484C8[ZERO];
            // fall through
        case RESULT_ENTER:
            lbl_1_bss_E7C->elapsed += lbl_1_bss_E7C->delta;
            if (lbl_1_bss_E7C->elapsed < lbl_1_rodata_484C8[14])
                lbl_1_bss_E7C->resultX = intplGetValue(INTPL_MODE_CUBIC_OUT, lbl_1_rodata_484C8[37], lbl_1_rodata_484C8[ZERO],
                    (s32) (lbl_1_rodata_484C8[19] * lbl_1_bss_E7C->elapsed), 512);
            else
            {
                lbl_1_bss_E7C->resultX = lbl_1_rodata_484C8[ZERO];
                lbl_1_bss_E7C->state++;
            }
            break;
        case RESULT_WAIT:
            if (wpadGetButtonsPressed(0) & (WPAD_BTN_A | WPAD_BTN_B | WPAD_BTN_2))
            {
                lbl_1_bss_E7C->state++;
                lbl_1_bss_E7C->resultX = lbl_1_rodata_484C8[ZERO];
                lbl_1_bss_E7C->elapsed = lbl_1_rodata_484C8[ZERO];
                spsndBGMOff_f_d_alt(1, 1000);
            }
            break;
        case RESULT_EXIT:
            lbl_1_bss_E7C->elapsed += lbl_1_bss_E7C->delta;
            if (lbl_1_bss_E7C->elapsed < lbl_1_rodata_484C8[14])
                lbl_1_bss_E7C->resultX = intplGetValue(INTPL_MODE_CUBIC_IN, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[39],
                    (s32) (lbl_1_rodata_484C8[19] * lbl_1_bss_E7C->elapsed), 512);
            else
            {
                lbl_1_bss_E7C->resultX = lbl_1_rodata_484C8[39];
                return 0;
            }
            break;
    }
    dispEntry(CAM_ID_2D, 5, lbl_1_rodata_484C8[62], fn_1_4F9AC, NULL);
    return 1;
}

}
