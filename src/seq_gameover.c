#include <common.h>
#include <spm/camdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <wii/vi.h>
#include <msl/string.h>
#include <spm/seq_gameover.h>

extern "C" {

void fn_80236130();
void fn_8023FAA0();
extern s32 lbl_8056D0B8;
extern s32 lbl_8056D0BC;

void seq_gameOverInit(SeqWork * work)
{
    (void) work;
    camGetPtr(CAM_ID_3D)->flag &= ~0x20000;

    // Let the game-over jingle finish.
    if (spsndGetBgmName(0) != NULL && strcmp(spsndGetBgmName(0), "BGM_FF_MISS1") != 0)
        spsndBGMOff_f_d_alt(0, 500);
    spsndBGMOff_f_d_alt(1, 500);
    spsndBGMOff_f_d_alt(2, 500);
    func_8023dc90(0, 500);
    func_8023dc90(1, 500);
    func_8023dc90(2, 500);
    for (s32 i = 0; i < 0x20; i++)
        func_8023b38c(i | 0xffff0000, 500);
    spsndSetSFXReverbMode(0);
    spsndClearFlag(0x7f0);

    spmarioSystemLevel(1);
    gp->gameSpeed = 1.0f;
    lbl_8056D0B8 = gp->lastSaveLoaded;
    lbl_8056D0BC = -1;
}

void seq_gameOverExit(SeqWork * work)
{
    (void) work;
    fn_80236130();
    spmarioSystemLevel(0);
    camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
    fn_8023FAA0();
    VISetTimeToDimming(VI_DM_15M);
}

// NOT_DECOMPILED seq_gameOverMain

}
