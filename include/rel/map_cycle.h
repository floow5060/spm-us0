#pragma once

#include <common.h>
#include <spm/mapdrv.h>

// Each stage script cycles the index from zero to count - 1.
static inline void advanceMapObject(const char * const * names, s32 count, s32 index)
{
    mapObjFlagOff(false, names[index], 1);
    if (--index < 0)
        index = count - 1;
    mapObjFlagOn(false, names[index], 1);
}
