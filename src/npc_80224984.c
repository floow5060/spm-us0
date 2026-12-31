/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_npc.h>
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

void fn_80224984(NPCEntry * npc, f32 * radius, f32 * unused1, f32 * unused2, f32 * angleZ,
                 f32 * angleY, f32 * angleX);

// Moves the NPC in an orbit around the NPC whose id is in unitWork[0]
void fn_80224984(NPCEntry * npc, f32 * radius, f32 * unused1, f32 * unused2, f32 * angleZ,
                 f32 * angleY, f32 * angleX)
{
    (void) unused1;
    (void) unused2;
    NPCEntry * parent = npcIdToPtr(npc->unitWork[0]);
    if (parent != NULL)
    {
        *angleZ = reviseAngle(*angleZ + 360.0f * npc->deltaSeconds);
        *angleY = reviseAngle(*angleY + 10.0f * npc->deltaSeconds);
        *angleX = reviseAngle(*angleX + 10.0f * npc->deltaSeconds);
        Mtx34 rotX, rotY, rotZ, trans, result;
        PSMTXRotRad(DEG_TO_RAD(*angleX), rotX, 'x');
        PSMTXRotRad(DEG_TO_RAD(*angleY), rotY, 'y');
        PSMTXRotRad(DEG_TO_RAD(*angleZ), rotZ, 'z');
        PSMTXIdentity(result);
        PSMTXTrans(trans, *radius, 0.0f, 0.0f);
        PSMTXConcat(trans, result, result);
        PSMTXConcat(rotZ, result, result);
        PSMTXConcat(rotY, result, result);
        PSMTXConcat(rotX, result, result);
        Vec3 offset = {result[0][3], result[1][3], result[2][3]};
        npc->position.x = parent->position.x + offset.x;
        npc->position.y = 30.0f + (parent->position.y + offset.y);
        npc->position.z = (parent->position.z + offset.z) - 0.1f;
    }
}

}
