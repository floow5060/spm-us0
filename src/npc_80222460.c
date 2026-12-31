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


extern NPCTribeAnimDef lbl_80481518[40];
extern u8 lbl_80481738[0x18]; // Part data, record layout unknown

s32 fn_80222460(EvtEntry * script, bool isFirstCall);

s32 fn_80222460(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    npc->unitWorkF[3] = 0.0f;
    npc->unitWorkF[4] = 0.0f;
    npc->unitWork[10] = 0;
    npc->gravity = 1.0f;
    npc->unitWork[5] = 0;
    part->unknown_0x4c = (Unk) lbl_80481738;
    npc->m_Anim.tribeAnims = lbl_80481518;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_802224D0

s32 fn_80222E64(NPCEntry * npc, f32 angle, f32 distance);

s32 fn_80222E64(NPCEntry * npc, f32 angle, f32 distance)
{
    MarioWork * mario = marioGetPtr();
    npc->unitWorkF[7] -= npc->deltaSeconds;
    if (npc->unitWorkF[7] <= 0.0f || npc->unknown_0x408 != NULL)
        return irand(2) + 1;
    npc->unitWorkF[6] -= npc->deltaSeconds;
    if (npc->unitWorkF[6] > 0.0f)
        return 0;
    if (mario->hitObjRide != NULL && mario->position.y <= 100.0f + npc->position.y &&
        (fabsf(compAngle(mario->directionWorld, reviseAngle(180.0f + angle))) < 60.0f ||
         mario->xzSpeed < 10.0f) &&
        fabsf(compAngle(npc->unitWorkF[4], reviseAngle(angle))) < 60.0f)
    {
        if (distance <= 100.0f)
            return irand(1) + 2;
        else if (distance <= 200.0f)
            return 3;
    }
    return 0;
}

s32 fn_80222FDC(EvtEntry * script, bool isFirstCall);

// Moves the NPC with the speed in unitWorkF[3] in the direction of the angle in unitWorkF[4]
static inline void moveHorizontal(NPCEntry * npc)
{
    npc->moveDelta.x += npc->deltaSeconds *
        (npc->unitWorkF[3] * (f32) sin(DEG_TO_RAD(npc->unitWorkF[4])));
    npc->moveDelta.z += npc->deltaSeconds *
        (npc->unitWorkF[3] * -(f32) cos(DEG_TO_RAD(npc->unitWorkF[4])));
}

s32 fn_80222FDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_CONTINUE;
    switch (npc->unitWork[5])
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            moveHorizontal(npc);
            break;
        case 7:
            npc->unitWork[10] = 0;
            // fall through
        case 8:
            moveHorizontal(npc);
            break;
        case 5:
        case 6:
        case 9:
        case 10:
            moveHorizontal(npc);
            break;
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80223180

}
