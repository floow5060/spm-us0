/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

extern const char * lbl_803E8B38[4];
void fn_80175394();

void fn_80175394()
{
    MarioWork * mp = marioGetPtr();
    s32 roll = irand(10000);
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        s32 index;
        if (roll < 2500)
            index = 0;
        else if (roll < 5000)
            index = 1;
        else if (roll < 7500)
            index = 2;
        else
            index = 3;
        spsndSFXOn_3D(lbl_803E8B38[index], &mp->position);
    }
}

// NOT_DECOMPILED fn_80175434

void fn_80151800();
void fn_801757C0(MarioWork * mp);

void fn_801757C0(MarioWork * mp)
{
    if (mp->hitObjRide == NULL)
        mp->unknown_0x148c = 12.0f;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
    mp->modelTranslation.y = 0.0f;
    if (mp->subMotionId < 20)
        fn_80151800();
}

// NOT_DECOMPILED fn_801757FC

}
