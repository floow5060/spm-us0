#pragma once

#include <common.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

HitObj * fn_801CDA0C(NPCEntry * npc, Vec3 * pos, Vec3 delta, f32 * angle, f32 rotation);

static inline void projectHorizontalDelta(NPCEntry * npc, Vec3 * delta)
{
    if (0.0f != npc->gravRotation)
    {
        Mtx34 rotation, inverse, trans;
        PSMTXRotRad(DEG_TO_RAD(reviseAngle(-npc->gravRotation)), inverse, 'z');
        PSMTXRotRad(DEG_TO_RAD(npc->gravRotation), rotation, 'z');
        PSMTXTrans(trans, delta->x, delta->y, delta->z);
        PSMTXConcat(inverse, trans, trans);
        delta->x = trans[0][3];
        delta->y = 0.0f;
        delta->z = trans[2][3];
        PSMTXTrans(trans, delta->x, delta->y, delta->z);
        PSMTXConcat(rotation, trans, trans);
        delta->x = trans[0][3];
        delta->y = trans[1][3];
        delta->z = trans[2][3];
    }
    else
        delta->y = 0.0f;
}

}
