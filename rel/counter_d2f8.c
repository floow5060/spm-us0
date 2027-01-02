// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_D2F8();

s32 fn_1_D2F8()
{
    u32 value = 0;
    value |= (u32) evtGetValue(NULL, GSW(201)) << 24;
    value |= (u32) evtGetValue(NULL, GSW(202)) << 16;
    value |= (u32) evtGetValue(NULL, GSW(203)) << 8;
    value |= evtGetValue(NULL, GSW(204));
    return (s32) value;
}

}
