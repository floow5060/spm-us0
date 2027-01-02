// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <wii/gx.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];
EffEntry * fn_8024B9F0(s32 type, f32 x, f32 y, f32 z, f32 scale, GXColor color);

void fn_1_60C58(ArcadeEffects * work, f32 delta);

void fn_1_60C58(ArcadeEffects * work, f32 delta)
{
    for (s32 i = 0; i < 20; i++)
    {
        ArcadeEffectEntry * entry = &work->entries[i];
        if (entry->state <= 0)
            continue;

        switch (entry->state)
        {
            case 1:
                entry->elapsed += delta;
                for (s32 j = 5; j >= 0; j--)
                {
                    if (entry->effects[j] == NULL && entry->digits[j] >= 0 &&
                        entry->elapsed >= entry->delay[j])
                    {
                        GXColor color = entry->amount >= 0
                            ? (GXColor){255, 255, 255, 255} : (GXColor){255, 0, 0, 255};
                        entry->effects[j] = fn_8024B9F0(entry->digits[j],
                            entry->position.x - lbl_1_rodata_4AD24[47] * j, entry->position.y,
                            entry->position.z, lbl_1_rodata_4AD24[9], color);
                    }
                }
                if (entry->effects[0] != NULL)
                {
                    entry->elapsed = lbl_1_rodata_4AD24[1];
                    entry->state++;
                }
                break;
            case 2:
                entry->elapsed += delta;
                if (entry->elapsed >= lbl_1_rodata_4AD24[11])
                {
                    for (s32 j = 5; j >= 0; j--)
                    {
                        if (entry->effects[j] != NULL)
                        {
                            effSoftDelete(entry->effects[j]);
                            entry->effects[j] = NULL;
                        }
                    }
                    entry->state = 0;
                }
                break;
        }
    }
}

}
