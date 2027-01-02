// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>

extern "C" {

bool fn_1_622CC(ArcadeMenu * menu);

void fn_1_622B4(ArcadeMenu * menu)
{
    menu->enabled = 1;
}

void fn_1_622C0(ArcadeMenu * menu)
{
    menu->enabled = 0;
}

bool fn_1_622CC(ArcadeMenu * menu)
{
    if (!menu->enabled)
        return false;
    if (!menu->unknown_0x04)
        return false;
    return true;
}

}
