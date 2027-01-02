// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>

extern "C" {

void fn_1_5E144(ArcadeScore * counter, s32 amount)
{
    counter->score += amount;
    if (counter->score < 0)
        counter->score = 0;
    counter->difference = counter->score - counter->displayedScore;
}

void fn_1_5E170(ArcadeScore * counter, s32 score)
{
    counter->score = score;
    if (counter->score < 0)
        counter->score = 0;
    counter->difference = counter->score - counter->displayedScore;
}

}
