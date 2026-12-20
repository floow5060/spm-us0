#pragma once

#include <common.h>
#include <spm/effdrv.h>

CPP_WRAPPER(spm::eff_spm_hit)

USING(spm::effdrv::EffEntry)

// ...

#ifdef SPM_US0
// US0 callers pass a second integer argument. Its role remains unknown.
EffEntry * effSpmHitEntry(f32 x, f32 y, f32 z, s16 param_4, u32 param_5);
void fn_80094438(EffEntry * entry, s32 cameraId);
#else
EffEntry * effSpmHitEntry(f32 x, f32 y, f32 z, s16 param_4);
#endif

// ...

CPP_WRAPPER_END()
