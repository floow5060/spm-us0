// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <msl/math.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
void fn_1_5E198(s32 cameraId, void * param);

void fn_1_5DFFC(ArcadeScore * counter, f32 delta);

void fn_1_5DFFC(ArcadeScore * counter, f32 delta)
{
    if (counter->mode & 1)
    {
        if (counter->displayedScore < counter->score)
        {
            s32 amount = (s32) (counter->difference * delta);
            s32 step = (amount + 9) / 10;
            counter->displayedScore += step * 10;
            if (counter->displayedScore > counter->score)
                counter->displayedScore = counter->score;
        }
        else if (counter->displayedScore > counter->score)
        {
            s32 amount = (s32) fabsf(counter->difference * delta);
            s32 step = -((amount + 9) / 10);
            counter->displayedScore += step * 10;
            if (counter->displayedScore < counter->score)
                counter->displayedScore = counter->score;
        }
    }
    else
    {
        counter->displayedScore = counter->score;
    }
    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_4AD24[1], fn_1_5E198, counter);
}

}
