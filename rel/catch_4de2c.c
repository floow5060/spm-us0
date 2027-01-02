// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <spm/spmario_snd.h>

extern "C" {

enum
{
    DAMAGE = 441,
    PEACH_1 = 461, PEACH_2 = 483, PEACH_3 = 505,
    BOWSER_1 = 527, BOWSER_2 = 549, BOWSER_3 = 571,
    LUIGI_1 = 593, LUIGI_2 = 615, LUIGI_3 = 637,
    MARIO_1 = 659, MARIO_2 = 681, MARIO_3 = 703
};

static inline void playVoice(s32 voice, s32 first, s32 second, s32 third)
{
    switch (voice)
    {
        case 0:
            spsndSFXOn(lbl_1_rodata_480B4 + first);
            break;
        case 1:
            spsndSFXOn(lbl_1_rodata_480B4 + second);
            break;
        case 2:
            spsndSFXOn(lbl_1_rodata_480B4 + third);
            break;
    }
}

void fn_1_4DE2C(FallingPlayer * player);

void fn_1_4DE2C(FallingPlayer * player)
{
    s32 voice = irand(2);
    spsndSFXOn(lbl_1_rodata_480B4 + DAMAGE);
    switch (player->character)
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
