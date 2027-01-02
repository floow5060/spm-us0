// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade_score.h>
#include <spm/spmario_snd.h>

extern "C" {

void fn_1_603EC(ArcadeResult * work, s32 score, s32 tokens);

void fn_1_60AF4(ArcadeResult * work);

void fn_1_60AF4(ArcadeResult * work)
{
    if (work->effect != NULL)
    {
        effSoftDelete(work->effect);
        work->effect = NULL;
    }
    if ((u32) work->sound != 0xffffffff)
    {
        spsndSFXOff(work->sound);
        work->sound = -1;
    }
    fn_1_603EC(work, 0, 0);
    work->state = 0;
}

}
