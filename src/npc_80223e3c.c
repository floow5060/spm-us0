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


s32 fn_801E2D1C(Vec3 * a, Vec3 * b, f32 * out1, f32 * out2);
s32 fn_80223E3C(EvtEntry * script, bool isFirstCall);

// Move, pause and choose a new heading. Beyond 50 units, turn toward the origin.
s32 fn_80223E3C(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork2235E4 * work = (NpcWork2235E4 *) npc->unitWork[1];
    f32 * angleA = &work->angleA;
    f32 * angleB = &work->angleB;
    if (isFirstCall)
    {
        npc->moveSpeed = npc->unitWorkF[6];
        work->origin.x = npc->position.x;
        work->origin.y = npc->position.y;
        work->origin.z = npc->position.z;
        npc->duration45c = 0.0f;
        npc->elapsed44c = 0.0f;
        script->tempS[0] = 0;
    }
    switch (script->tempS[0])
    {
        case 0:
            if (npc->elapsed44c >= npc->duration45c)
                script->tempS[0] = 10;
            if (!npc->flippedTo3d)
            {
                npc->moveDelta.x = npc->deltaSeconds *
                    (npc->moveSpeed * (f32) sin(DEG_TO_RAD(*angleA)));
                npc->moveDelta.y = npc->deltaSeconds *
                    (npc->moveSpeed * -(f32) cos(DEG_TO_RAD(*angleA)));
                npc->moveDelta.z = 0.0f;
            }
            else
            {
                npc->moveDelta.x = npc->deltaSeconds *
                    (npc->moveSpeed * ((f32) sin(DEG_TO_RAD(*angleA)) *
                                       (f32) sin(DEG_TO_RAD(*angleB))));
                f32 cosB = (f32) cos(DEG_TO_RAD(*angleB));
                f32 sinA = (f32) sin(DEG_TO_RAD(*angleA));
                npc->moveDelta.y = npc->deltaSeconds * (npc->moveSpeed * (sinA * -cosB));
                npc->moveDelta.z = npc->deltaSeconds *
                    (npc->moveSpeed * (f32) cos(DEG_TO_RAD(*angleA)));
            }
            break;
        case 10:
            npc->duration45c = 1.0f + frand(0.5f);
            npc->elapsed44c = 0.0f;
            script->tempS[0] = 11;
            // fall through
        case 11:
            if (npc->elapsed44c >= npc->duration45c)
                script->tempS[0] = 20;
            break;
        case 20:
            if (50.0f < PSVECDistance(&npc->position, &work->origin))
            {
                if (!npc->flippedTo3d)
                    *angleA = angleABf(npc->position.x, npc->position.y, work->origin.x,
                                       work->origin.y);
                else
                    fn_801E2D1C(&npc->position, &work->origin, angleA, angleB);
            }
            else
            {
                *angleA = irand(359);
                *angleB = irand(359);
            }
            npc->duration45c = 1.5f + frand(2.0f);
            npc->elapsed44c = 0.0f;
            script->tempS[0] = 0;
            break;
    }
    npc->unitWorkF[6] = npc->moveSpeed;
    return EVT_RET_BLOCK_WEAK;
}


// NOT_DECOMPILED fn_80224150

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
s32 fn_8022487C(EvtEntry * script, bool isFirstCall);
void fn_80224894(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_802248DC(NPCEntry * npc);
void fn_80224924(NPCEntry * npc);

s32 fn_8022487C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

static inline BOOL isChildState1To99(NPCEntry * child)
{
    s32 state = child->unitWork[1];
    if (state >= 1 && state < 10)
        return true;
    if (state >= 10 && state < 100)
        return true;
    return false;
}

void fn_80224894(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    if (!isChildState1To99(npc))
        fn_801CAEE0(npc, part, pos);
}

void fn_802248DC(NPCEntry * npc)
{
    if (!isChildState1To99(npc))
        fn_801CB16C(npc);
}

void fn_80224924(NPCEntry * npc)
{
    if (!isChildState1To99(npc))
    {
        npc->moveMode = (NPCMoveMode) 12;
        npc->moveSpeed *= -1.0f;
    }
}

// NOT_DECOMPILED fn_80224980

}
