#include <common.h>
#include <spm/spmario.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <wii/tpl.h>
#include <spm/seq_load_sub.h>

extern "C" {

extern SeqLoadButtonDef lbl_803E8EC0[14];
extern GXColor lbl_803E8FA0[6][2];
extern s32 lbl_8056D0B8;
void loadInit();

typedef struct
{
    Vec2 pos;
    Vec2 velocity;
} SeqLoadBgItem;
SIZE_ASSERT(SeqLoadBgItem, 0x10)

extern SeqLoadBgItem lbl_803E9078[8];
void fn_8017C4F4();
void fn_8017D674(TPLHeader * tpl, u32 id, f32 x, f32 y);
void fn_8017D94C(TPLHeader * tpl, u32 first);

static SeqLoadSubWork loadWork;
static SeqLoadSubWork * wp = &loadWork;

void loadInit()
{
    memset(wp, 0, sizeof(*wp));
    wp->state = 0;
    wp->fileselTpl = NULL;
    wp->curSelection = 0;
    wp->prevSelection = wp->curSelection;
    wp->colorIntplProgress = 0;
    wp->lastBgGradientTop = lbl_803E8FA0[wp->curSelection][0];
    wp->lastBgGradientBottom = lbl_803E8FA0[wp->curSelection][1];
    wp->cursorPos.x = wp->destCursorPos.x = lbl_803E8EC0[wp->curSelection].cursorPos.x;
    wp->cursorPos.y = wp->destCursorPos.y = lbl_803E8EC0[wp->curSelection].cursorPos.y;
    wp->headerMsgName = "filesel_09";

    // After a game over, start at the file that was played.
    if (lbl_8056D0B8 == -1)
        wp->curSelection = gp->lastSaveLoaded;
    else
        wp->curSelection = lbl_8056D0B8;
    wp->cursorPos.x = wp->destCursorPos.x = lbl_803E8EC0[wp->curSelection].cursorPos.x;
    wp->cursorPos.y = wp->destCursorPos.y = lbl_803E8EC0[wp->curSelection].cursorPos.y;
    wp->prevSelection = wp->curSelection;
}

void fn_8017C4F4()
{
    fileFree(wp->fileselTpl);
}

// NOT_DECOMPILED loadMain

void fn_8017D674(TPLHeader * tpl, u32 id, f32 x, f32 y)
{
    CamEntry * cam = camGetCurPtr();
    GXTexObj tex;
    TPLGetGXTexObjFromPalette(tpl, &tex, id);
    GXLoadTexObj(&tex, GX_TEXMAP0);
    f32 width = GXGetTexObjWidth(&tex);
    f32 height = GXGetTexObjHeight(&tex);
    width *= 4.0f;
    height *= 4.0f;
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false,
                      GX_PTIDENTITY);

    for (s32 i = 0; i < 5; i++)
    {
        for (s32 j = 0; j < 5; j++)
        {
            Mtx34 mtx;
            PSMTXTrans(mtx, (-304.0f + 608.0f * (i - 2)) + x, (240.0f - 480.0f * (j - 2)) + y,
                       0.0f);
            PSMTXConcat(cam->viewMtx, mtx, mtx);
            GXLoadPosMtxImm(mtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXEnd();
        }
    }
}

void fn_8017D94C(TPLHeader * tpl, u32 first)
{
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_ALWAYS, false);

    SeqLoadBgItem * item = lbl_803E9078;
    for (u32 i = 0; i < 8; i++, item++)
    {
        item->pos.x += 0.5f * item->velocity.x;
        item->pos.y += 0.5f * item->velocity.y;
        if (item->pos.x < 0.0f)
            item->pos.x += 608.0f;
        if (item->pos.x > 608.0f)
            item->pos.x -= 608.0f;
        if (item->pos.y < 0.0f)
            item->pos.y += 480.0f;
        if (item->pos.y > 480.0f)
            item->pos.y -= 480.0f;
        fn_8017D674(tpl, first + i, item->pos.x, item->pos.y);
    }
}

// NOT_DECOMPILED fn_8017DBD4

}
