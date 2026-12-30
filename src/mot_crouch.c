/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/spmario_snd.h>

extern "C" {

void fn_80119064(MarioWork * mp);
void fn_80119CB4(MarioWork * mp);
s32 fn_80119D10();

static inline void crouchRayStart(MarioWork * mp, Vec3 * origin, f32 halfWidth, s32 i,
                                  Vec3 * start, Vec3 * offset)
{
    switch (i)
    {
        case 0:
            start->x = origin->x;
            start->y = origin->y;
            start->z = origin->z;
            break;
        case 1:
            PSVECScale(&mp->gravUnitRight, offset, halfWidth);
            PSVECAdd(origin, offset, start);
            break;
        case 2:
            PSVECScale(&mp->gravUnitRight, offset, -halfWidth);
            PSVECAdd(origin, offset, start);
            break;
    }
}

void fn_80119064(MarioWork * mp)
{
    Vec3 start, dir, point, normal, top, offset;
    f32 distance;
    f32 height = fn_80130E40();
    f32 halfWidth = 0.5f * fn_80130D24();
    f32 nearest, projection;

    // Test the centre and both sides along the current gravity axis.
    nearest = projection = 10000.0f;
    for (s32 i = 0; i < 3; i++)
    {
        crouchRayStart(mp, &mp->position, halfWidth, i, &start, &offset);
        dir.x = mp->gravUnitUp.x;
        dir.y = mp->gravUnitUp.y;
        dir.z = mp->gravUnitUp.z;
        distance = 1000.0f;
        if (fn_80132584(&start, &dir, &point, &normal, &distance) != NULL && distance < nearest)
        {
            projection = PSVECDotProduct(&mp->gravUnitUp, &point);
            nearest = distance;
        }
    }
    mp->motTempF[5] = projection;

    PSVECScale(&mp->gravUnitUp, &offset, height);
    PSVECAdd(&mp->position, &offset, &top);
    nearest = 10000.0f;
    projection = -10000.0f;
    for (s32 i = 0; i < 3; i++)
    {
        crouchRayStart(mp, &top, halfWidth, i, &start, &offset);
        PSVECScale(&mp->gravUnitUp, &dir, -1.0f);
        distance = 1000.0f;
        if (fn_80132584(&start, &dir, &point, &normal, &distance) != NULL && distance < nearest)
        {
            projection = PSVECDotProduct(&mp->gravUnitUp, &point);
            nearest = distance;
        }
    }
    mp->motTempF[6] = projection;
}

// NOT_DECOMPILED fn_80119310

// NOT_DECOMPILED fn_801198A0

// NOT_DECOMPILED fn_801199D4

void fn_80119CB4(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
    {
        mp->hitboxHeight = fn_801311A8();
        if (mp->motTempU[0] != 0xffffffff)
        {
            func_8023b38c(mp->motTempU[0], 100);
        }
        mp->motTempU[0] = 0xffffffff;
    }
}

s32 fn_80119D10()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_CROUCH)
        return 0;
    return mp->subMotionId == 20 ? 2 : 1;
}

}
