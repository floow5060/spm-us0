// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <msl/string.h>

extern "C" {

void fn_1_5DF7C(ArcadeScore * counter, s32 mode);

void fn_1_5DF7C(ArcadeScore * counter, s32 mode)
{
    memset(counter, 0, sizeof(*counter));
    counter->position = (Vec3){-190.0f, 150.0f, 0.0f};
    counter->score = 0;
    counter->mode = mode;
}

}
