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
#include <spm/system.h>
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
        entry->delay = 0;
    }
    wp->unknown_0x248 = -1;
}

static inline void setLightFade(GXColor * colour)
{
    colour->r = 230;
    colour->g = 230;
    colour->b = 230;
    colour->a = 255;
}

void fadeEntry(s32 type, s32 lengthMsec, GXColor colour)
{
    FadeEntry * wp2;
    s32 index;
    s32 camera = CAM_ID_12;
    // The high flag selects the second slot for the basic transitions.
    s32 alternate = type & 0x10000;
    type &= 0xffff;
    if (type == 0)
        return;

    // Normalize the alternate colour and camera variants.
    switch (type)
    {
    case 9:
        setLightFade(&colour);
        type = 1;
        break;
    case 10:
        setLightFade(&colour);
        type = 2;
        break;
    case 11:
        setLightFade(&colour);
        type = 3;
        break;
    case 12:
        setLightFade(&colour);
        type = 4;
        break;
    case 13:
        setLightFade(&colour);
        type = 5;
        break;
    case 14:
        setLightFade(&colour);
        type = 6;
        break;
    case 15:
        setLightFade(&colour);
        type = 7;
        break;
    case 16:
        setLightFade(&colour);
        type = 8;
        break;
    case 17:
        type = 1;
        camera = CAM_ID_3D;
        break;
    case 18:
        type = 2;
        camera = CAM_ID_3D;
        break;
    case 19:
        type = 5;
        camera = CAM_ID_3D;
        break;
    case 20:
        type = 6;
        camera = CAM_ID_3D;
        break;
    case 21:
        type = 7;
        camera = CAM_ID_3D;
        break;
    case 22:
        type = 8;
        camera = CAM_ID_3D;
        break;
    case 23:
        setLightFade(&colour);
        type = 1;
        camera = CAM_ID_3D;
        break;
    case 24:
        setLightFade(&colour);
        type = 2;
        camera = CAM_ID_3D;
        break;
    }

    switch (type)
    {
    case 3:
    case 4:
    case 7:
    case 8:
        if (lengthMsec > 0 && lengthMsec < 1000)
            lengthMsec = 1000;
        else if (lengthMsec < 0)
            lengthMsec *= -1;
        break;
    case 5:
    case 6:
        lengthMsec = 1000;
        break;
    }

    switch (type)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (alternate)
        {
            index = 1;
            wp2 = &wp->entries[index];
        }
        else
        {
            index = 0;
            wp2 = &wp->entries[index];
        }
        fn_80067724(2);
        wp2->delay = 0;
        switch (type)
        {
        case 1:
        case 3:
        case 5:
        case 7:
            if (lengthMsec != 0)
                wp2->delay = 2;
            break;
        }
        break;

    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
        index = 2;
        wp2 = &wp->entries[index];
        fn_80067724(0);
        fn_80067724(1);
        break;

    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
        index = 3;
        wp2 = &wp->entries[index];
        switch (type)
        {
        case 25:
        case 27:
        case 29:
        case 31:
            SPM_ASSERT_(326, wp2->ip, "前もって、キャプチャしてないので、表示すべき Img がありません。");
            fn_80067724(0);
            break;
        }
        break;

    default:
        SPM_ASSERT_(394, 0, "それはありません。[ %d ]", type);
    }

    wp2->flags = 0;
    wp2->flags |= 1;
    wp2->transitionType = type;
    wp2->lengthMsec = lengthMsec;
    wp2->colour = colour;
    wp2->colour2 = colour;
    wp2->camera = camera;
    wp2->unknown_0x2c = 0.0f;
    wp2->unknown_0x30 = 0.0f;
    wp2->elapsedMsec = 0.0f;
    wp2->state = 0;
    wp->unknown_0x248 = index;

    switch (type)
    {
    case 1:
    case 3:
    case 5:
    case 7:
        wp2->unknown_0x2c = 1.0f;
        break;
    }

    switch (type)
    {
    case 35:
        wp2->animPoseName = "OFF_d_dokan_down";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 36:
        wp2->animPoseName = "OFF_d_dokan_down";
        wp2->animName = "A_2";
        wp2->releaseType = 2;
        break;
    case 33:
        wp2->animPoseName = "OFF_d_dokan_up";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 34:
        wp2->animPoseName = "OFF_d_dokan_up";
        wp2->animName = "A_2";
        wp2->releaseType = 2;
        break;
    case 37:
        wp2->animPoseName = "OFF_d_dokan_left";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 38:
        wp2->animPoseName = "OFF_d_dokan_left";
        wp2->animName = "A_2";
        wp2->releaseType = 2;
        break;
    case 39:
        wp2->animPoseName = "OFF_d_dokan_right";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 40:
        wp2->animPoseName = "OFF_d_dokan_right";
        wp2->animName = "A_2";
        wp2->releaseType = 2;
        break;
    case 25:
        wp2->animPoseName = "OFF_wall_bara";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 26:
        wp2->animPoseName = "OFF_wall_bara";
        wp2->animName = "Z_1";
        wp2->releaseType = 2;
        break;
    case 27:
        wp2->animPoseName = "OFF_house_01";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 28:
        wp2->animPoseName = "OFF_house_01";
        wp2->animName = "A_2";
        wp2->releaseType = 2;
        break;
    case 29:
        wp2->animPoseName = "OFF_d_biri";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 30:
        wp2->animPoseName = "OFF_d_biri";
        wp2->animName = "Z_1";
        wp2->releaseType = 2;
        break;
    case 31:
        wp2->animPoseName = "OFF_d_bom";
        wp2->animName = "A_1";
        wp2->releaseType = 2;
        break;
    case 32:
        wp2->animPoseName = "OFF_d_bom";
        wp2->animName = "Z_1";
        wp2->releaseType = 2;
        break;
    }
}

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
    if (entry->ip != NULL)
        fn_80077070((ImgEntry *) entry->ip, entry->releaseType);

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
