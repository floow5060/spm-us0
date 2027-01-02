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
#include <spm/mario_hit.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_80214278(EvtEntry * script, bool isFirstCall);

s32 fn_80214278(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.rotation.y = intplGetValue(INTPL_MODE_CUBIC_OUT, 1080.0f, 0.0f,
                                           evtGetValue(script, args[0]), 1000);
    return EVT_RET_CONTINUE;
}

extern f32 lbl_8046B700[10];
BOOL fn_80213FBC(NPCEntry * npc);

// Test the hammer's swing against each of Mario's hit parts.
BOOL fn_80213FBC(NPCEntry * npc)
{
    // US0 requests the current pose but checks the full arc regardless of its frame.
    animPoseGetAnimPosePtr(npc->m_Anim.m_nPoseId);
    f32 radius = 15.0f;
    s32 count = marioGetNumHitParts();
    for (s32 frame = 1; frame < 10; frame++)
    {
        f32 sine, cosine;
        sincosf(lbl_8046B700[frame], &sine, &cosine);
        Vec3 hammer;
        hammer = npc->position;
        hammer.y += 23.0f;
        hammer.y += -39.0f * cosine;
        if (npc->flippedTo3d == 0)
        {
            hammer.x += 2.0f * npc->axisMovementUnit;
            hammer.x += 39.0f * sine * npc->axisMovementUnit;
        }
        else
        {
            hammer.z += 2.0f * npc->axisMovementUnit;
            hammer.z += 39.0f * sine * npc->axisMovementUnit;
        }

        for (s32 i = 0; i < count; i++)
        {
            Vec3 center;
            fn_80131C4C(i, &center);
            f32 height = fn_801320CC(i);
            f32 halfWidth = 0.5f * fn_80131ED0(i);
            f32 halfDepth = 0.5f * fn_80131ED0(i);
            if (center.x - halfWidth > hammer.x + radius || hammer.x - radius > center.x + halfWidth)
                continue;
            if (center.y + 0.5f * height < hammer.y - radius || center.y - 0.5f * height > hammer.y + radius)
                continue;
            if (npc->flippedTo3d == 1)
            {
                if (center.z - halfDepth > hammer.z + radius || hammer.z - radius > center.z + halfDepth)
                    continue;
            }
            return true;
        }
    }
    return false;
}

}
