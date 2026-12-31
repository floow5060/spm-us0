/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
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

s32 fn_801D578C(void * param, s32 animGroupIdx, Mtx34 model);

// The five layers fade in 30 frames apart. The last three fades wrap around the loop.
s32 fn_801D578C(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    NPCPart * part = npcGetPartById(npc, 2);
    s32 frame = (s32) (150.0f * animPoseGetLoopTimes(part->m_Anim.m_nPoseId)) % 150;
    s32 alpha;
    if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria1"))
    {
        if (frame <= 15)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame, 15);
        else if (frame <= 19)
            alpha = 255;
        else if (frame <= 100)
            alpha = (s32) intplGetValue(0, 255.0f, 0.0f, frame - 20, 80);
        else
            alpha = 0;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria2"))
    {
        if (frame <= 29)
            alpha = 0;
        else if (frame <= 45)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 30, 15);
        else if (frame <= 49)
            alpha = 255;
        else if (frame <= 130)
            alpha = (s32) intplGetValue(0, 255.0f, 0.0f, frame - 50, 80);
        else
            alpha = 0;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria3"))
    {
        if (frame <= 10)
            alpha = (s32) intplGetValue(0, 30.0f, 0.0f, frame, 10);
        else if (frame <= 59)
            alpha = 0;
        else if (frame <= 75)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 60, 15);
        else if (frame <= 79)
            alpha = 255;
        else if (frame <= 150)
            alpha = (s32) intplGetValue(0, 255.0f, 30.0f, frame - 80, 70);
        else
            alpha = 30;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria4"))
    {
        if (frame <= 40)
            alpha = (s32) intplGetValue(0, 127.0f, 0.0f, frame, 40);
        else if (frame <= 89)
            alpha = 0;
        else if (frame <= 105)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 90, 15);
        else if (frame <= 109)
            alpha = 255;
        else if (frame <= 150)
            alpha = (s32) intplGetValue(0, 255.0f, 127.0f, frame - 110, 40);
        else
            alpha = 127;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria5"))
    {
        if (frame <= 70)
            alpha = (s32) intplGetValue(0, 221.0f, 0.0f, frame, 70);
        else if (frame <= 119)
            alpha = 0;
        else if (frame <= 135)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 120, 15);
        else if (frame <= 139)
            alpha = 255;
        else if (frame <= 150)
            alpha = (s32) intplGetValue(0, 255.0f, 221.0f, frame - 140, 10);
        else
            alpha = 221;
    }
    else
        alpha = 255;

    const GXColor & color = part->m_Anim.color;
    GXColor tint = {color.r, color.g, color.b, (u8) alpha};
    animPoseSetMaterialEvtColor(part->m_Anim.m_nPoseId, tint);
    animPoseSetMaterialFlagOn(part->m_Anim.m_nPoseId, 0x2000);
    return 0;
}

// NOT_DECOMPILED fn_801D5CC8
// NOT_DECOMPILED fn_801D636C
// NOT_DECOMPILED fn_801D6378
// NOT_DECOMPILED fn_801D637C
// NOT_DECOMPILED fn_801D6388

s32 fn_801D5BEC(EvtEntry * script, bool isFirstCall);

s32 fn_801D5BEC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[3] = 0.0f;
    NPCPart * part = npcGetPartById(npc, 2);
    animPoseSetDispCallback(part->m_Anim.m_nPoseId, fn_801D578C, npc);
    part->flag2c |= 6;
    part->m_Anim.scale.x = npc->unitWorkF[3];
    part->m_Anim.scale.y = npc->unitWorkF[3];
    npcGetPartById(npc, 3)->flag2c |= 0x800000;
    npcGetPartById(npc, 4)->flag2c |= 0x800000;
    npcGetPartById(npc, 5)->flag2c |= 0x800000;
    npcGetPartById(npc, 6)->flag2c |= 0x800000;
    return EVT_RET_CONTINUE;
}

}
