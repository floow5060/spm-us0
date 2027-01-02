// US0 REL text fragment. The original source file boundary is unknown.
#include <rel/platform.h>

extern "C" {

s32 fn_1_2EFA0(EvtEntry * script, bool isFirstCall);

s32 fn_1_2EFA0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return moveBombWithPlatform(script);
}

}
