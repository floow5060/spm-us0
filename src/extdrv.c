#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <spm/spmario.h>
#include <spm/dispdrv.h>
#include <wii/os.h>
#include <spm/extdrv.h>

extern "C" {

void fn_80064A40();
s32 fn_800656FC(void * lhs, void * rhs);
s32 fn_80065730();
void extDraw();
void extLoadRenderMode();
void extLoadVertex();
void extLoadTev();
void fn_80064E60(s32 cameraId, void * param);
void extLoadTexture();

#define EXT_DL_SIZE 128

typedef struct
{
/* 0x00 */ u32 flags; // 1 visible, 2 turns towards the camera
/* 0x04 */ f32 angle;
/* 0x08 */ u8 unknown_0x8[0xc - 0x8];
/* 0x0C */ Mtx34 * matrix;
/* 0x10 */ s32 textureId;
/* 0x14 */ f32 dispAngle; // moves to targetAngle
/* 0x18 */ u8 unknown_0x18[0x1c - 0x18];
/* 0x1C */ f32 targetAngle;
} ExtPose;
SIZE_ASSERT(ExtPose, 0x20)

typedef struct
{
/* 0x00 */ SmartAllocation * image;
/* 0x04 */ GXTexObj obj;
/* 0x24 */ GXTexRegion region;
} ExtTexture;
SIZE_ASSERT(ExtTexture, 0x34)

typedef struct
{
/* 0x0 */ s32 index;
/* 0x4 */ f32 key;
} ExtOrder;
SIZE_ASSERT(ExtOrder, 0x8)

typedef struct
{
/* 0x00 */ s32 count;
/* 0x04 */ s32 textureCount;
/* 0x08 */ ExtPose * poses;
/* 0x0C */ ExtTexture * textures;
/* 0x10 */ Mtx34 * matrices;
/* 0x14 */ f32 * positions;
/* 0x18 */ void * unknown_0x18;
/* 0x1C */ void * unknown_0x1c;
/* 0x20 */ void * texCoords;
/* 0x24 */ ExtOrder * order;
/* 0x28 */ u8 * displayLists;
/* 0x2C */ u32 * dl_size;
/* 0x30 */ ExtCallback * update;
/* 0x34 */ ExtCallback * display;
/* 0x38 */ s32 currentTexture;
/* 0x3C */ Mtx34 matrix;
/* 0x6C */ u32 bankEnd;
} ExtWork;
SIZE_ASSERT(ExtWork, 0x70)

static ExtWork work;
static ExtWork * wp = &work;

ExtPose * fn_80065724();

extern s32 anim_ext_tex_size;
void fn_8004B220(const char * group, const char * anim, f32 value, f32 scale,
                 GXTexObj * obj, SmartAllocation ** image, s32 * left, s32 * top,
                 s32 * right, s32 * bottom);
extern f32 lbl_803C9628[6];
extern f32 lbl_803C9640[8];
extern u32 lbl_8056CFC4;

void fn_80064A40()
{
    wp->count = 0;
    wp->poses = NULL;
}

void fn_80064A58(s32 count, ExtPoseDef * defs, ExtCallback * init, ExtCallback * update,
                 ExtCallback * display)
{
    if (wp->poses != NULL)
    {
        SPM_ASSERT_NM_(203, !"だめっす。すでにえんとりしてるみたいです。\n")
    }

    s32 textureCount = 0;
    ExtPoseDef * def = defs;
    while (def->group)
    {
        def++;
        textureCount++;
    }

    wp->poses = (ExtPose *) __memAlloc(HEAP_EXT, count * sizeof(ExtPose));
    wp->count = count;
    wp->update = update;
    wp->display = display;
    wp->textures = (ExtTexture *) __memAlloc(HEAP_EXT, textureCount * sizeof(ExtTexture));
    wp->textureCount = textureCount;
    wp->matrices = (Mtx34 *) __memAlloc(HEAP_EXT, count * sizeof(Mtx34));
    wp->positions = (f32 *) __memAlloc(HEAP_EXT, textureCount * 12 * sizeof(f32));
    wp->unknown_0x18 = lbl_803C9628;
    wp->unknown_0x1c = &lbl_8056CFC4;
    wp->texCoords = lbl_803C9640;
    wp->order = (ExtOrder *) __memAlloc(HEAP_EXT, count * sizeof(ExtOrder));
    wp->displayLists = (u8 *) __memAlloc(HEAP_EXT, (u32) textureCount * EXT_DL_SIZE);
    DCInvalidateRange(wp->displayLists, (u32) textureCount * EXT_DL_SIZE);
    wp->dl_size = (u32 *) __memAlloc(HEAP_EXT, textureCount * sizeof(u32));
    memset(wp->poses, 0, wp->count * sizeof(ExtPose));
    for (s32 i = 0; i < count; i++)
    {
        wp->order[i].index = i;
        wp->poses[i].matrix = &wp->matrices[i];
    }
    PSMTXIdentity(wp->matrix);
    dispEntry(CAM_ID_0, 7, 0.0f, fn_80064E60, defs);
    if (init)
        init();
}

void fn_80064E60(s32 cameraId, void * param)
{
    (void) cameraId;
    f32 scale = 4.0f;
    f32 unit = 2.0f / scale;
    ExtPoseDef * pose = (ExtPoseDef *) param;
    ExtTexture * texture = wp->textures;
    anim_ext_tex_size = 0;
    for (s32 i = 0; i < wp->textureCount; i++, pose++, texture++)
    {
        s32 left, top, right, bottom;
        fn_8004B220(pose->group, pose->anim, pose->unknown_0x8, scale, &texture->obj,
                    &texture->image, &left, &top, &right, &bottom);

        s32 index = 12 * i;
        wp->positions[index++] = left * unit;
        wp->positions[index++] = -top * unit;
        wp->positions[index++] = 0.0f;
        wp->positions[index++] = right * unit;
        wp->positions[index++] = -top * unit;
        wp->positions[index++] = 0.0f;
        wp->positions[index++] = right * unit;
        wp->positions[index++] = -bottom * unit;
        wp->positions[index++] = 0.0f;
        wp->positions[index++] = left * unit;
        wp->positions[index++] = -bottom * unit;
        wp->positions[index] = 0.0f;

        GXBeginDisplayList(&wp->displayLists[i * EXT_DL_SIZE], EXT_DL_SIZE);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        index = 4 * i;
        GXPosition1x16((u16) index++);
        GXTexCoord1x16(0);
        GXPosition1x16((u16) index++);
        GXTexCoord1x16(1);
        GXPosition1x16((u16) index++);
        GXTexCoord1x16(2);
        GXPosition1x16((u16) index);
        GXTexCoord1x16(3);
        GXEnd();
        wp->dl_size[i] = GXEndDisplayList();
        SPM_ASSERT_(360, wp->dl_size[i] < EXT_DL_SIZE, "ＤＬバッファオーバーフロー")
    }
    SPM_ASSERT_(364, anim_ext_tex_size < 1024*1024,
                "EXT Texture を imgAlloc() で取り過ぎ [ %d ]", anim_ext_tex_size)
}

void fn_80065200()
{
    if (wp->poses)
        __memFree(HEAP_EXT, wp->poses);
    if (wp->textures)
        __memFree(HEAP_EXT, wp->textures);
    if (wp->matrices)
        __memFree(HEAP_EXT, wp->matrices);
    if (wp->positions)
        __memFree(HEAP_EXT, wp->positions);
    if (wp->order)
        __memFree(HEAP_EXT, wp->order);
    if (wp->displayLists)
        __memFree(HEAP_EXT, wp->displayLists);
    if (wp->dl_size)
        __memFree(HEAP_EXT, wp->dl_size);
    memset(wp, 0, sizeof(ExtWork));
}

// NOT_DECOMPILED fn_800652D4

s32 fn_800656FC(void * lhs, void * rhs)
{
    ExtOrder * a = (ExtOrder *) lhs;
    ExtOrder * b = (ExtOrder *) rhs;
    if (a->key > b->key)
        return 1;
    if (a->key < b->key)
        return -1;
    return 0;
}

ExtPose * fn_80065724()
{
    return wp->poses;
}

s32 fn_80065730()
{
    return wp->count;
}

void extDraw()
{
    ExtOrder * order = wp->order;
    for (s32 i = wp->count - 1; i >= 0; i--, order++)
    {
        ExtPose * pose = &wp->poses[order->index];
        if (pose->flags & 1)
        {
            s32 textureId = pose->textureId;
            if (textureId != wp->currentTexture)
            {
                ExtTexture * texture = &wp->textures[textureId];
                GXLoadTexObjPreLoaded(smartTexObj(&texture->obj, texture->image),
                                      &texture->region, GX_TEXMAP0);
                wp->currentTexture = textureId;
            }
            Mtx34 mtx;
            PSMTXConcat(camGetCurPtr()->viewMtx, *pose->matrix, mtx);
            GXLoadPosMtxImm(mtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXCallDisplayList(&wp->displayLists[textureId * EXT_DL_SIZE], wp->dl_size[textureId]);
        }
    }
}

void extLoadRenderMode()
{
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(false);
    GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(true, GX_LEQUAL, true);
}

void extLoadVertex()
{
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetArray(GX_VA_POS, wp->positions, sizeof(Vec3));
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetArray(GX_VA_TEX0, wp->texCoords, 2 * sizeof(f32));
    GXSetCullMode(GX_CULL_NONE);
}

void extLoadTexture()
{
    ExtTexture * texture = wp->textures;
    s32 i;
    u32 bank_adr = 0;
    GXInvalidateTexAll();
    for (i = 0; i < wp->textureCount; i++, texture++)
    {
        u32 size = GXGetTexBufferSize(GXGetTexObjWidth(&texture->obj),
                                      GXGetTexObjHeight(&texture->obj),
                                      GXGetTexObjFmt(&texture->obj), false, 0);
        SPM_ASSERT_(839, bank_adr+size < 2*512*1024, "プレロードテクスチャメモリ領域がいっぱいです。\n")
        if (bank_adr < 0x80000 && bank_adr + size >= 0x80000)
            bank_adr = 0x80000;
        GXInitTexPreLoadRegion(&texture->region, bank_adr, size, 0, 0);
        GXPreLoadEntireTexture(smartTexObj(&texture->obj, texture->image), &texture->region);
        bank_adr += size;
    }
    wp->bankEnd = bank_adr;
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
}

// NOT_DECOMPILED fn_80065A48

void extLoadTev()
{
    GXColor white = {255, 255, 255, 255};
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetFog(GX_FOG_NONE, white, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}

}
