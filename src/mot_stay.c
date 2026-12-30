#include <common.h>
#include <spm/mario_status.h>
#include <spm/spmario_snd.h>
#include <spm/mario_motion.h>
#include <spm/mario.h>

extern "C" {

s32 fn_80150860();
void fn_80111F44();
void fn_80111FD0(MarioWork * mp);
void fn_8011203C();

// NOT_DECOMPILED fn_801115A4

void fn_80111F44()
{
    MarioWork * mp = marioGetPtr();
    switch (fn_80150860())
    {
        case 0:
            marioChgMot(MOT_STAY);
            break;
        case 2:
            if (mp->statusFlags & STATUS_SLOW)
                marioChgMot(MOT_DASH);
            else
                marioChgMot(MOT_WALK);
            break;
        case 1:
            marioChgMot(MOT_WALK);
            break;
    }
}

void fn_80111FD0(MarioWork * mp)
{
    mp->dispFlags &= ~0x4000;
    if (mp->unknown_0x3ac == 4)
        mp->unknown_0x3ac = 0;
    MarioWork * player = marioGetPtr();
    if (player->sfxIds[0] != 0xffffffff)
    {
        spsndSFXOff(player->sfxIds[0]);
        player->sfxIds[0] = -1;
    }
}

void fn_8011203C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_STAY && ((mp->trigFlags & 1) || mp->subMotionId != 0))
    {
        mp->subMotionId = 0;
        mp->motTime = 0.0f;
        marioChgPose("S_1");
    }
}

}
