/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_801D6B74(EvtEntry * script, bool isFirstCall);

s32 fn_801D6B74(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 x1, x2, z1, z2;
    x2 = x1 = npc->position.x;
    z2 = z1 = npc->position.z;
    f32 step = 80.0f;
    if (!npc->flippedTo3d)
    {
        if (angleABf(npc->position.x, npc->position.z, mario->position.x,
                     mario->position.z) >= 180.0f)
            step *= -1.0f;
        x1 += 0.5f * step;
        x2 += step;
    }
    else
    {
        f32 angle = angleABf(npc->position.x, npc->position.z, mario->position.x,
                             mario->position.z);
        x1 += 0.5f * step * (f32) sin(DEG_TO_RAD(angle));
        f32 cosAngle = (f32) cos(DEG_TO_RAD(angle));
        z1 += 0.5f * step * -cosAngle;
        x2 += step * (f32) sin(DEG_TO_RAD(angle));
        z2 += step * -(f32) cos(DEG_TO_RAD(angle));
    }
    x2 += irand(20);
    script->lw[10] = (s32) x1;
    script->lw[11] = (s32) x2;
    script->lw[12] = (s32) z1;
    script->lw[13] = (s32) z2;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801D6D58

}
