// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <spm/system.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];
enum
{
    ZERO, ONE = 12, END_TIME = 20, REVERSE_ANGLE = 42, DURATION = 59,
    LEAD_TIME, START_ANGLE, SWEEP
};

static inline void updateTurn(BooGameEntry * entry, bool reverse)
{
    switch (entry->turnState)
    {
        case 0:
            if (!reverse)
                entry->unknown_0x44 = lbl_1_rodata_47A38[ONE];
            if (reverse ? lbl_1_rodata_47A38[REVERSE_ANGLE] == entry->turnAngle :
                          lbl_1_rodata_47A38[ZERO] == entry->turnAngle)
            {
                entry->turnState = 0;
                break;
            }
            entry->turnState = 1;
            entry->turnProgress = lbl_1_rodata_47A38[ZERO];
            entry->turnLeadTime = lbl_1_rodata_47A38[ZERO];
            entry->turnElapsed = lbl_1_rodata_47A38[ZERO];
            entry->turnDuration = lbl_1_rodata_47A38[DURATION];
            // fall through
        case 1:
            entry->turnLeadTime += lbl_1_bss_E6C->timeStep;
            if (entry->turnLeadTime < lbl_1_rodata_47A38[LEAD_TIME])
                entry->turnProgress = entry->turnLeadTime / lbl_1_rodata_47A38[LEAD_TIME];
            else
            {
                entry->turnState = 2;
                entry->turnLeadTime = lbl_1_rodata_47A38[ONE];
                entry->turnProgress = lbl_1_rodata_47A38[ONE];
            }
            break;
        case 2:
        {
            entry->turnElapsed += lbl_1_bss_E6C->timeStep;
            if (entry->turnElapsed >= entry->turnDuration)
                entry->turnElapsed = entry->turnDuration;
            f32 angle = lbl_1_rodata_47A38[SWEEP] * entry->turnElapsed / entry->turnDuration;
            entry->turnAngle = reviseAngle(reverse ? -angle : lbl_1_rodata_47A38[START_ANGLE] + angle);
            if (entry->turnElapsed >= entry->turnDuration)
            {
                entry->turnState = 3;
                entry->turnAngle = reverse ? lbl_1_rodata_47A38[REVERSE_ANGLE] : lbl_1_rodata_47A38[ZERO];
            }
            break;
        }
        case 3:
            entry->turnElapsed += lbl_1_bss_E6C->timeStep;
            if (entry->turnElapsed >= lbl_1_rodata_47A38[END_TIME] + entry->turnDuration)
                entry->turnState = 0;
            else
                entry->unknown_0x44 = (entry->turnDuration - entry->turnElapsed) / lbl_1_rodata_47A38[END_TIME];
            break;
    }
}

void fn_1_48D8C(BooGameEntry * entry);

void fn_1_48D8C(BooGameEntry * entry)
{
    switch (entry->state)
    {
        case 1:
        case 3:
            break;
        default:
            entry->turnAngle = lbl_1_rodata_47A38[ZERO];
            return;
    }
    if (entry->state == 1)
        updateTurn(entry, false);
    else
        updateTurn(entry, true);
}

}
