// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <spm/spmario_snd.h>

extern "C" {

extern const char lbl_1_rodata_476C8[];
enum
{
    DAMAGE = 590,
    PEACH_1 = 610, PEACH_2 = 632, PEACH_3 = 654,
    BOWSER_1 = 676, BOWSER_2 = 698, BOWSER_3 = 720,
    LUIGI_1 = 742, LUIGI_2 = 764, LUIGI_3 = 786,
    MARIO_1 = 808, MARIO_2 = 830, MARIO_3 = 852
};

static inline void playVoice(s32 voice, s32 first, s32 second, s32 third)
{
    switch (voice)
    {
        case 0:
            spsndSFXOn(lbl_1_rodata_476C8 + first);
            break;
        case 1:
            spsndSFXOn(lbl_1_rodata_476C8 + second);
            break;
        case 2:
            spsndSFXOn(lbl_1_rodata_476C8 + third);
            break;
    }
}

void fn_1_49398();

void fn_1_49398()
{
    s32 voice = irand(2);
    spsndSFXOn(lbl_1_rodata_476C8 + DAMAGE);
    switch (marioGetPtr()->character)
    {
        case PLAYER_PEACH:
            playVoice(voice, PEACH_1, PEACH_2, PEACH_3);
            break;
        case PLAYER_BOWSER:
            playVoice(voice, BOWSER_1, BOWSER_2, BOWSER_3);
            break;
        case PLAYER_LUIGI:
            playVoice(voice, LUIGI_1, LUIGI_2, LUIGI_3);
            break;
        default:
            playVoice(voice, MARIO_1, MARIO_2, MARIO_3);
            break;
    }
}

}
