// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/mario_pouch.h>

extern "C" {

void fn_1_60C18(s32 tokens)
{
    s32 total = pouchGetArcadeTokens();
    total += tokens;
    pouchSetArcadeTokens(total);
}

}
