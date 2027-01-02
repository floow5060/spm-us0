// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/hitdrv.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_25E60[];
enum { TRACK_2D = 82, TRACK_3D = 91 };

BOOL fn_1_19038(HitCheckQuery * query, HitObj * hit);

BOOL fn_1_19038(HitCheckQuery * query, HitObj * hit)
{
    const char * name = hitGetName(hit);
    u32 attr = hitGetAttr(hit);
    if (attr & query->user0)
        return false;
    if (attr & 0x40000000)
    {
        if (strncmp(name, lbl_1_rodata_25E60 + TRACK_2D, 8) == 0)
            return false;
    }
    else
    {
        if (strncmp(name, lbl_1_rodata_25E60 + TRACK_3D, 8) == 0)
            return false;
    }
    return true;
}

}
