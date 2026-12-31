#pragma once

#include <common.h>
#include <spm/effdrv.h>

CPP_WRAPPER(spm::eff_nice)

USING(spm::effdrv::EffEntry)

EffEntry * effNiceEntry(f32 x, f32 y, f32 z, f32 scale, int type);
// more

CPP_WRAPPER_END()
