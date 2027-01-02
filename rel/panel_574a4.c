// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_574A4(s32 count);

s32 fn_1_574A4(s32 count)
{
    if (count <= 6)
        return 0;
    if (count <= 8)
        return 1;
    if (count <= 10)
        return 2;
    if (count <= 12)
        return 3;
    if (count <= 14)
        return 4;
    return 5;
}

}
