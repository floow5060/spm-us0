#pragma once

#include <common.h>

CPP_WRAPPER(spm::relocatable_module)

// Limit the declaration to the decompilation build to avoid name collisions
// with other modules that define their own entry points.
#ifdef DECOMP
void _prolog();
// Other entry points are omitted here.
#endif

CPP_WRAPPER_END()
