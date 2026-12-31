/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/fadedrv.h>
#include <spm/imgdrv.h>
#include <spm/memory.h>
#include <msl/string.h>

extern "C" {

static FadeWork * wp;
void fn_80066440(f32 x, f32 y, f32 z);
bool fn_8006770C(s32 index);
void fn_80067724(s32 index);
void fn_800678C0();

void fn_80067470();

void fadeInit()
{
    wp = (FadeWork *) __memAlloc(HEAP_MAIN, sizeof(FadeWork));
    memset(wp, 0, sizeof(FadeWork));
    wp->mapChangeInTransition = 2;
    wp->mapChangeOutTransition = 1;
    wp->fadeOutTime = 300;
    wp->fadeInTime = 300;

    for (s32 i = 0; i < 4; i++)
    {
        FadeEntry * entry = &wp->entries[i];
        entry->unkAnimposeId = -1;
        entry->unkAnimPaperPoseId = -1;
        entry->fadeCenterPosition.x = 0.0f;
        entry->fadeCenterPosition.y = 0.0f;
        entry->fadeCenterPosition.z = 0.0f;
        entry->unknown_0x88 = 0;
    }
    wp->unknown_0x248 = -1;
}

// NOT_DECOMPILED fadeEntry

void fn_80066440(f32 x, f32 y, f32 z)
{
    FadeEntry * entry = &wp->entries[0];
    entry->fadeCenterPosition.x = x;
    entry->fadeCenterPosition.y = y;
    entry->fadeCenterPosition.z = z;
}

// NOT_DECOMPILED fn_80066454

// NOT_DECOMPILED fn_80066D34

// Fills the view of camera 12 with opaque black or white.
void fn_80067470()
{
    CamEntry * cam = camGetPtr(CAM_ID_12);
    f32 projection[GX_PROJECTION_SZ];
    GXGetProjectionv(projection);

    GXSetProjection(cam->projMtx, cam->projectionType);
    GXSetZCompLoc(false);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
    GXSetZMode(false, GX_ALWAYS, false);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    if (wp->flags & 0x8000)
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 255});
    else
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 x = 32.0f;
    f32 y = 24.0f;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        x *= 853.0f / 640.0f;
    GXPosition3f32(-x, y, 0.0f);
    GXPosition3f32(x, y, 0.0f);
    GXPosition3f32(x, -y, 0.0f);
    GXPosition3f32(-x, -y, 0.0f);
    GXEnd();

    GXSetProjectionv(projection);
}

bool fadeIsFinish()
{
    if (wp->unknown_0x248 == -1)
        return true;
    return fn_8006770C(wp->unknown_0x248);
}

bool fn_8006770C(s32 index)
{
    return (wp->entries[index].flags & 2) != 0;
}

void fn_80067724(s32 index)
{
    FadeEntry * entry = &wp->entries[index];
    if (entry->unkAnimposeId >= 0)
        animPoseRelease(entry->unkAnimposeId);
    if (entry->unkAnimPaperPoseId >= 0)
        animPaperPoseRelease(entry->unkAnimPaperPoseId);
    // The field named animPoseAnimName is passed as the release type in US0.
    if (entry->ip != NULL)
        fn_80077070((ImgEntry *) entry->ip, entry->animPoseAnimName);

    memset(entry, 0, sizeof(*entry));
    entry->unkAnimposeId = -1;
    entry->unkAnimPaperPoseId = -1;
    entry->fadeCenterPosition.x = 0.0f;
    entry->fadeCenterPosition.y = 0.0f;
    entry->fadeCenterPosition.z = 0.0f;
}

s32 fadeGetMapChangeInTransition()
{
    return wp->mapChangeInTransition;
}

s32 fadeGetMapChangeOutTransition()
{
    return wp->mapChangeOutTransition;
}

void fadeSetMapChangeTransition(s32 in, s32 out)
{
    wp->mapChangeInTransition = in;
    wp->mapChangeOutTransition = out;
}

s32 fadeGetFadeOutLength()
{
    return wp->fadeOutTime;
}

s32 fadeGetFadeInLength()
{
    return wp->fadeInTime;
}

void fadeSetTransitionLengths(s32 out, s32 in)
{
    wp->fadeOutTime = out;
    wp->fadeInTime = in;
}

// NOT_DECOMPILED fn_80067810

// NOT_DECOMPILED fn_800678B8

void fn_800678C0()
{
    FadeEntry * entry = wp->entries;
    for (s32 i = 0; i < 4; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->flags & 4))
            fn_80067724(i);
    }
}

}
