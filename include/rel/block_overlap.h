#pragma once

#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/mobjdrv.h>

static inline void checkBlockOverlap(MobjEntry * block, const Vec3 & a, const Vec3 & b)
{
    if (camCheck3d(CAM_ID_3D))
    {
        if (fabsf(a.x - b.x) < 25.0f && fabsf(a.y - b.y) < 25.0f && fabsf(a.z - b.z) < 25.0f)
            block->flag0 |= 8;
    }
    else
    {
        if (fabsf(a.x - b.x) < 25.0f && fabsf(a.y - b.y) < 25.0f)
            block->flag0 |= 8;
    }
}
