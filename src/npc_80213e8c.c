/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

f32 fn_80213E8C(NPCEntry * npc);

// Returns the rotation of the NPC relative to the 3D camera
f32 fn_80213E8C(NPCEntry * npc)
{
    s32 unit = npc->axisMovementUnit;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 baseAngle;
    if (!(npc->m_Anim.flags & 0x1000000))
    {
        if (npc->m_Anim.flags & 0x20)
            baseAngle = npc->m_Anim.unknown_0xc0;
        else
            baseAngle = unit > 0 ? 180.0f : 0.0f;
    }
    else
    {
        baseAngle = 0.0f;
    }
    baseAngle += npc->fleep.angle;
    baseAngle += npc->flipAngle;
    baseAngle -= npc->unknown_0x3c8;
    baseAngle += npc->spinMoveAngle;
    f32 angle = baseAngle + npc->m_Anim.rotation.y;
    if (npc->m_Anim.flags & 0x100)
    {
        if (camCheck3d(CAM_ID_3D))
            angle += -angleABf(cam->pos.x, cam->pos.z, npc->position.x, npc->position.z);
        else
            angle += -camGetPtr(CAM_ID_3D)->targetAngle;
    }
    angle += angleABf(cam->pos.x, cam->pos.z, npc->position.x, npc->position.z);
    return compAngle(0.0f, reviseAngle(angle));
}

}
