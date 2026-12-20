#pragma once

#include <common.h>

CPP_WRAPPER(wii::os)

#define OSClockSpeed ((*(u32 *) 0x800000F8) / 4)
// Microsecond conversions also used in the CC0 Petari RVL SDK os.h.
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OSClockSpeed / 125000))
#define OSMicrosecondsToTicks(us) (((us) * (OSClockSpeed / 125000)) / 8)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OSClockSpeed / 1000))
#define OSMillisecondsToTicks(ms) ((ms) * (OSClockSpeed / 1000))
#define OSSecondsToTicks(s) ((s) * (OSClockSpeed))

typedef s64 OSTime;
typedef u32 OSTick;

OSTime OSGetTime();
OSTick OSGetTick();

UNKNOWN_FUNCTION(__OSGetSystemTime)
UNKNOWN_FUNCTION(__OSTimeToSystemTime)
UNKNOWN_FUNCTION(GetDates)
UNKNOWN_FUNCTION(OSTicksToCalendarTime)

CPP_WRAPPER_END()
