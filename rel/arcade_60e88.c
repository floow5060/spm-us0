// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <msl/string.h>

extern "C" {

void fn_1_60E88(ArcadeEffects * work)
{
    for (s32 i = 0; i < 20; i++)
    {
        ArcadeEffectEntry * entry = &work->entries[i];
        if (entry->state > 0)
        {
            for (s32 j = 0; j < 6; j++)
            {
                if (entry->effects[j])
                {
                    effSoftDelete(entry->effects[j]);
                    entry->effects[j] = NULL;
                }
            }
        }
    }
    memset(work, 0, sizeof(*work));
}

}
