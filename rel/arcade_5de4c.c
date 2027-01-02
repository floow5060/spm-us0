// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>

extern "C" {

void fn_1_5DE4C(ArcadeLives * lives)
{
    if (lives->count <= 0)
        return;

    if (lives->mode == 0)
    {
        lives->count--;
        lives->icons[lives->count].state = 0x300;
    }
    else
    {
        lives->count--;
        lives->icons[lives->count].state = 0x500;
    }
}

void fn_1_5DE9C(ArcadeLives * lives)
{
    if (lives->count >= lives->limit)
        return;

    if (lives->mode == 0)
    {
        lives->icons[lives->count].state = 0x100;
        lives->count++;
    }
    else
    {
        lives->icons[lives->count].state = 0x400;
        lives->count++;
    }
}

s32 fn_1_5DEF8(ArcadeLives * lives)
{
    return lives->count;
}

}
