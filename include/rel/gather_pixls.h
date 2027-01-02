#pragma once

#include <common.h>
#include <wii/mtx.h>

// The horizontal and vertical parts of the motion start at different times.
static inline void moveToGatherPoint(Vec3 & pos, const Vec3 & start, f32 x, f32 y, f32 z,
                                     f32 horizontal, f32 vertical)
{
    pos.x = horizontal * (x - start.x) + start.x;
    pos.z = horizontal * (z - start.z) + start.z;
    pos.y = vertical * (y - start.y) + start.y;
}
