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

#include <spm/npc_80207178.h>

extern "C" {

extern NpcWork56DA20 * lbl_8056DA20;

void fn_8004D854(s32 id);
void fn_80207270(void * param);
s32 fn_80207434(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_8020764C(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_80207654(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_8020765C(void * param, s32 animGroupIdx, Mtx34 model, s32 side);

// NOT_DECOMPILED fn_80207178

// Hides or replaces animation groups of the NPC. Returns 1 for a group that isn't drawn.
s32 fn_80207434(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) param;
    u32 i;
    AnimPose * pose = animGetPtr()->currentPose;
    pose->dispCallback2 = NULL;
    if (lbl_8056DA20->flags & 1)
    {
        for (i = 0; i < 3; i++)
        {
            if (animGroupIdx == lbl_8056DA20->unknown_0x24[i])
            {
                pose->dispCallback2 = (void *) fn_80207270;
                break;
            }
        }
    }
    if (lbl_8056DA20->flags & 2)
    {
        for (i = 0; i < 8; i++)
        {
            if (animGroupIdx == lbl_8056DA20->unknown_0x30[i])
            {
                pose->dispCallback2 = (void *) fn_80207270;
                break;
            }
        }
    }
    if (lbl_8056DA20->flags & 4)
    {
        if (animGroupIdx == lbl_8056DA20->unknown_0x20)
        {
            Mtx34 translation;
            PSMTXTrans(translation, 0.0f, -8.0f, 0.0f);
            PSMTXConcat(model, translation, model);
        }
    }
    else
    {
        for (i = 0; i < 15; i++)
        {
            if (pose->curAnimIndex == lbl_8056DA20->unknown_0x50[i])
                break;
        }
        if (i >= 15)
        {
            for (i = 0; i < 23; i++)
            {
                if (animGroupIdx == lbl_8056DA20->unknown_0x8c[i])
                    return 1;
            }
        }
    }
    if (!(lbl_8056DA20->flags & 0x20))
    {
        if (animGroupIdx == lbl_8056DA20->unknown_0x10)
        {
            NPCPart * part = npcGetPartById(lbl_8056DA20->npc, 6);
            fn_8004D854(part->m_Anim.m_nPoseId);
        }
        if (animGroupIdx == lbl_8056DA20->unknown_0x14)
        {
            NPCPart * part = npcGetPartById(lbl_8056DA20->npc, 7);
            Mtx34 scale;
            PSMTXScale(scale, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(model, scale, model);
            fn_8004D854(part->m_Anim.m_nPoseId);
        }
    }
    return 0;
}

s32 fn_8020764C(void * param, s32 animGroupIdx, Mtx34 model)
{
    return fn_8020765C(param, animGroupIdx, model, 0);
}

s32 fn_80207654(void * param, s32 animGroupIdx, Mtx34 model)
{
    return fn_8020765C(param, animGroupIdx, model, 1);
}

// Stagger the color change across four animation groups.
s32 fn_8020765C(void * param, s32 animGroupIdx, Mtx34 model, s32 side)
{
    (void) param;
    (void) model;
    s32 i;
    AnimPose * pose = animGetPtr()->currentPose;
    s32 mask = 8;
    s32 latch = 0x100;
    if (side)
    {
        mask = 0x10;
        latch = 0x100; // both sides use the same latch in US0
    }
    pose->dispCallback2 = NULL;
    if (lbl_8056DA20->flags & mask)
    {
        for (i = 0; i < 8; i++)
        {
            if (animGroupIdx == lbl_8056DA20->unknown_0xf8[i])
            {
                pose->dispCallback2 = (void *) fn_80207270;
                break;
            }
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (animGroupIdx == lbl_8056DA20->unknown_0xe8[i])
            break;
    }
    if (i < 4)
    {
        GXColor bright = {0, 255, 0, 255};
        GXColor muted = {50, 127, 50, 255};
        f32 t = intplGetValue(INTPL_MODE_COS_IN_OUT, 0.0f, 1.0f,
                              (s32) (gp->frameCounter - (u32) i * 20), 60);
        if (lbl_8056DA20->flags & latch)
        {
            pose->materialEvtColor2 = muted;
            pose->flag_f4 |= 0x1000;
        }
        else
        {
            pose->materialEvtColor2.r = (u8) (bright.r * t + muted.r * (1.0f - t));
            pose->materialEvtColor2.g = (u8) (bright.g * t + muted.g * (1.0f - t));
            pose->materialEvtColor2.b = (u8) (bright.b * t + muted.b * (1.0f - t));
            pose->flag_f4 |= 0x1000;
            if ((lbl_8056DA20->flags & mask) && t == 0.0f)
                lbl_8056DA20->flags |= latch;
        }
    }
    else
    {
        pose->flag_f4 &= ~0x1000;
    }
    return 0;
}

// NOT_DECOMPILED fn_80207270
// NOT_DECOMPILED fn_802078F0

}
