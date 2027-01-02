// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/system.h>

typedef struct
{
    s32 weight;
    s32 value;
} ArcadeChoice;
SIZE_ASSERT(ArcadeChoice, 8)

extern "C" {

s32 fn_1_62A8C(const ArcadeChoice * choices);

s32 fn_1_62A8C(const ArcadeChoice * choices)
{
    if (!choices)
        return 0;

    s32 total = 0;
    for (const ArcadeChoice * entry = choices; entry->weight > 0; entry++)
        total += entry->weight;
    s32 roll = irand(total - 1);
    for (; choices->weight > 0; choices++)
    {
        roll -= choices->weight;
        if (roll < 0)
            break;
    }
    return choices->value;
}

}
