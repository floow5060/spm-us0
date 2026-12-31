/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/fadedrv.h>
#include <spm/mario_hit.h>
#include <spm/msgdrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario_snd.h>
#include <spm/windowdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

void fn_80066440(f32 x, f32 y, f32 z);
s32 backCursyaHit(EvtEntry * script, bool isFirstCall);
s32 fn_8021F300(EvtEntry * script, bool isFirstCall);

// Shows a message after the curse hit Mario, then sends him back to Flipside
s32 backCursyaHit(EvtEntry * script, bool isFirstCall)
{
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
        script->tempS[0] = 0;
    switch (script->tempS[0])
    {
        case 0:
            if (mario->motionId == MOT_DEATH || mario->motionId == MOT_LIFE_SHROOM)
                break;
            npcFreezeAll();
            script->tempS[0]++;
            script->tempS[1] = msgWindow_Entry(msgSearch("m_noroi"), NULL, 0);
            break;
        case 1:
            if (windowCheckID(script->tempS[1]))
                break;
            spsndBGMOff_f_d_alt(0, 2000);
            fadeSetMapChangeTransition(8, 1);
            fn_80066440(marioGetPtr()->position.x,
                        marioGetPtr()->position.y + marioGetHeight() / 2.0f,
                        marioGetPtr()->position.z);
            seqSetSeq(SEQ_MAPCHANGE, "mac_02", "dokan_3");
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Returns whether Mario is in 3D
s32 fn_8021F300(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar out = script->pCurData[0];
    marioGetPtr(); // the original doesn't use the result
    if (!marioCheck3d())
        evtSetValue(script, out, 0);
    else
        evtSetValue(script, out, 1);
    return EVT_RET_CONTINUE;
}

BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_8021F370(NPCEntry * npc, NPCPart * part, u32 status, s32 damage);
void fn_8021F4B0(NPCEntry * npc, NPCPart * part);
s32 fn_8021F550(NPCEntry * npc, s32 type);

// Attacks Mario with the status effect chosen by unitWork[2]. Returns whether it hit him.
s32 fn_8021F370(NPCEntry * npc, NPCPart * part, u32 status, s32 damage)
{
    NPCPart * part2 = npcGetPartById(npc, 2);
    u32 flags = 0;
    if (npc->moveMode == NPC_MOVE_GRABBED)
        flags = 7;
    switch (npc->unitWork[2])
    {
        case 0:
            status |= 0x200;
            break;
        case 1:
            if (npcDamageMario(npc, part, &part->position, status, damage, flags))
            {
                npc->unitWork[4] = 1;
                npc->unitWork[5] = 0;
                if (!marioCheck3d())
                    part2->m_Anim.unknown_0x4c.z = npc->m_Anim.unknown_0x4c.z = 100.0f;
                MarioWork * mario = marioGetPtr();
                marioKeyOff();
                marioChgPose("D_5");
                mario->dispFlags |= MARIO_DISP_FLAG_LOCK_POSE;
                return 1;
            }
            return 0;
        case 2:
            status |= 0x400;
            break;
        case 3:
            status |= 0x100;
            break;
        case 4:
            status |= 0x800;
            break;
    }
    return npcDamageMario(npc, part, &part->position, status, damage, flags);
}

// Attacks Mario with the given part, without damage while he is invincible
void fn_8021F4B0(NPCEntry * npc, NPCPart * part)
{
    s32 damage = part->attackPower;
    u32 status = 0;
    if (marioGetPtr()->invincibilityTimer != 0.0f)
    {
        damage = 0;
        status |= 0xC;
    }
    if (fn_8021F370(npc, part, status, damage))
    {
        npc->unitWork[0] = 1;
        spsndSFXOn_3D("SFX_E_NOROINOROI_ATTACK1", &npc->position);
    }
}

// For types 1 and 2, frees the NPC from Mario's grip and attacks him with its main part
s32 fn_8021F550(NPCEntry * npc, s32 type)
{
    NPCPart * part = npcGetMainPart(npc, fn_801BD0CC(marioGetPtr(), npc) != 0);
    if (part == NULL)
        return 0;
    switch (type)
    {
        case 1:
        case 2:
            npcDropFromCatch(0);
            fn_8021F4B0(npc, part);
            break;
        default:
            return 1;
    }
    return 0;
}

}
