/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <spm/guide.h>
#include <spm/hud.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/npcdrv.h>
#include <spm/seq_load.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <wii/vi.h>
#include <common.h>
#include <evt_cmd.h>

extern "C" {

void fn_8023FA8C();
void fn_8023FAA0();
void fn_8023A920(s32 index, s32 duration);
void loadInit();
s32 loadMain();

void fn_8017C4F4();
void fn_801CA060(u8 * data);
extern s32 lbl_8056D940;
extern s32 lbl_8056D944;

void initNewSaveFile()
{
    pouchReInit();
    marioReset();
    lbl_8056D940 = 0;
    lbl_8056D944 = 0;
    marioGetPtr()->dispFlags &= ~0x400000;
    marioGetPtr()->dispFlags &= ~MARIO_DISP_FLAG_FLORO_SPROUT;
    guideGetWork()->flag0 &= ~GUIDE_FLAG0_DISABLE;
    fn_801CA060(npcGetWorkPtr()->unknown_0x728);
}

void seq_loadInit(SeqWork * work)
{
    (void) work;
    fn_8023FA8C();
    VISetTimeToDimming(VI_DM_DEFAULT);
    loadInit();
}

void seq_loadExit(SeqWork * work)
{
    (void) work;
    fn_8017C4F4();
}

static inline void setLoadDestination()
{
    switch (evtGetValue(NULL, GSW(21)))
    {
        case 2:
            seqSetSeq(SEQ_MAPCHANGE, "aa1_01", "pro_1_1");
            break;
        case 3:
            seqSetSeq(SEQ_MAPCHANGE, "he2_01", NULL);
            break;
        case 4:
            seqSetSeq(SEQ_MAPCHANGE, "he3_01", NULL);
            break;
        case 5:
            seqSetSeq(SEQ_MAPCHANGE, "he4_01", NULL);
            break;
        case 7:
            seqSetSeq(SEQ_MAPCHANGE, "mi2_01", NULL);
            break;
        case 8:
            seqSetSeq(SEQ_MAPCHANGE, "mi3_01", NULL);
            break;
        case 9:
            seqSetSeq(SEQ_MAPCHANGE, "mi4_01", NULL);
            break;
        case 11:
            seqSetSeq(SEQ_MAPCHANGE, "ta2_01", NULL);
            break;
        case 12:
            seqSetSeq(SEQ_MAPCHANGE, "ta3_01", NULL);
            break;
        case 13:
            seqSetSeq(SEQ_MAPCHANGE, "ta4_01", NULL);
            break;
        case 15:
            seqSetSeq(SEQ_MAPCHANGE, "sp2_01", NULL);
            break;
        case 16:
            seqSetSeq(SEQ_MAPCHANGE, "sp3_01", NULL);
            break;
        case 17:
            seqSetSeq(SEQ_MAPCHANGE, "sp4_01", NULL);
            break;
        case 19:
            seqSetSeq(SEQ_MAPCHANGE, "gn2_01", NULL);
            break;
        case 20:
            seqSetSeq(SEQ_MAPCHANGE, "gn3_01", NULL);
            break;
        case 21:
            seqSetSeq(SEQ_MAPCHANGE, "gn4_01", NULL);
            break;
        case 23:
            seqSetSeq(SEQ_MAPCHANGE, "wa2_01", NULL);
            break;
        case 24:
            seqSetSeq(SEQ_MAPCHANGE, "wa3_01", NULL);
            break;
        case 25:
            seqSetSeq(SEQ_MAPCHANGE, "wa4_01", NULL);
            break;
        case 27:
            seqSetSeq(SEQ_MAPCHANGE, "an2_01", NULL);
            break;
        case 28:
            seqSetSeq(SEQ_MAPCHANGE, "an3_01", NULL);
            break;
        case 29:
            seqSetSeq(SEQ_MAPCHANGE, "an4_01", NULL);
            break;
        case 31:
            seqSetSeq(SEQ_MAPCHANGE, "ls2_01", NULL);
            break;
        case 32:
            seqSetSeq(SEQ_MAPCHANGE, "ls3_01", NULL);
            break;
        case 33:
            seqSetSeq(SEQ_MAPCHANGE, "ls4_01", NULL);
            break;
        case 6:
        case 10:
        case 14:
        case 18:
        case 22:
        case 26:
        case 30:
            seqSetSeq(SEQ_MAPCHANGE, "ls4_11", NULL);
            break;
        case 34:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", NULL);
            break;
        case 35:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa6_l");
            break;
        case 36:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa8_l");
            break;
        case 37:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa9_l");
            break;
        case 38:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa10_l");
            break;
        case 39:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa11_l");
            break;
        case 40:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa12_l");
            break;
        case 41:
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "doa13_l");
            break;
        case 42:
            seqSetSeq(SEQ_MAPCHANGE, "mac_12", "doa6_l");
            break;
        default:
            seqSetSeq(SEQ_MAPCHANGE, gp->mapName, "save");
            break;
    }
}

void seq_loadMain(SeqWork * work)
{
    switch (work->stage)
    {
        case 0:
            switch (loadMain())
            {
                case -1:
                    fn_8023FAA0();
                    VISetTimeToDimming(VI_DM_15M);
                    fn_8023A920(0, 500);
                    seqSetSeq(SEQ_TITLE, NULL, NULL);
                    break;
                case 1:
                    spsndBGMOff_f_d_alt(0, 2000);
                    seqSetSeq(SEQ_MAPCHANGE, "aa1_01", "pro_1_1");
                    break;
                case 2:
                    spsndBGMOff_f_d_alt(0, 2000);
                    gp->flags |= 4;
                    hudLoadStats();
                    setLoadDestination();
                    break;
            }
            break;
    }
}

}
