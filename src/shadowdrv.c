/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Shadow work and initialization adapted from doldecomp/ttyd (see LICENSE-ttyd.txt).
    The three passes share a prefix in US0. Only observed fields are named.
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/offscreendrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx/GXAttr.h>
#include <wii/gx/GXPixel.h>
#include <wii/gx/GXTexture.h>
#include <wii/gx/GXTransform.h>
#include <wii/mtx.h>

extern "C" {

enum { MAX_SHADOWOBJ = 320 };

typedef struct
{
    u16 flags;
    u8 mode;
    u8 unknown_0x3;
    Vec3 position;
    f32 sizeX;
    f32 sizeY;
    f32 unknown_0x18;
    s16 unknown_0x1c;
    s16 cameraId;
    f32 unknown_0x20;
    f32 unknown_0x24;
    f32 unknown_0x28;
    u8 unknown_0x2c;
    u8 unknown_0x2d[0x30 - 0x2d];
    Mtx34 modelMtx;
} ShadowEntry;
SIZE_ASSERT(ShadowEntry, 0x60)
OFFSET_ASSERT(ShadowEntry, modelMtx, 0x30)
OFFSET_ASSERT(ShadowEntry, cameraId, 0x1e)

typedef struct
{
    s32 mode;
    Vec3 eye;
    Vec3 up;
    Vec3 target;
    f32 halfWidth;
    f32 halfHeight;
    f32 nearPlane;
    f32 farPlane;
    GXProjectionType projection;
    u32 unknown_0x3c; // Values above 2 select 256 depth steps instead of 16.
    s32 sizeIndex;
    f32 depthBias;
} ShadowConfig;
SIZE_ASSERT(ShadowConfig, 0x48)

struct ShadowPass
{
    u32 flags;
    s32 drawCount;
    s32 configId;
    Mtx34 viewMtx;
    Mtx44 projMtx;
    Mtx34 texMtx;
    Mtx34 depthMtx;
    GXTexObj texture;
    SmartAllocation * image;
    GXColor colour;
};
SIZE_ASSERT(ShadowPass, 0x104)
OFFSET_ASSERT(ShadowPass, texture, 0xdc)

typedef struct
{
    ShadowPass pass;
    s32 count;
    ShadowEntry * entries;
    s32 unknown_0x10c;
    s32 mode;
    f32 unknown_0x114;
    s32 collision;
} CharShadowWork;
SIZE_ASSERT(CharShadowWork, 0x11c)
OFFSET_ASSERT(CharShadowWork, entries, 0x108)

static CharShadowWork charWork;
static ShadowPass projWork;
static ShadowPass depthWork;
static CharShadowWork * cswp = &charWork;
static ShadowPass * pswp = &projWork;
static ShadowPass * dswp = &depthWork;

extern ShadowConfig lbl_803C69C0[2];
extern u16 lbl_803C6A50[4];
extern Vec3 lbl_803C6C80[];
extern GXColor lbl_803C6F60[];
static GXTexObj lbl_804C7080;
static GXTexObj lbl_804C70A0;
// The two shadow passes save and restore the same camera state.
static f32 savedViewport[6];
static u32 savedScissor[4];
static Mtx34 savedViewMtx;

void fn_80035578();

extern Vec3 lbl_803C6AA0[];
void fn_800377AC(ShadowConfig * config, Mtx34 view, Mtx34 outDepth, Mtx34 outLight);
void fn_800374B0(s32 id, u8 value);
void fn_800374C8(s32 id, u8 value);
void fn_800374E0(s32 id, f32 x, f32 y, f32 z);
void fn_80037520(s32 id, f32 a, f32 b, f32 c);
void fn_80037540(s32 id);
void fn_8003755C(s32 id, f32 x, f32 y);
void fn_80037578(s32 id, s16 cameraId);
void fn_800375C4(s32 id, u16 mask);
GXTexObj * fn_800375E0();
Mtx34 * fn_80037604();
GXColor fn_80037610();
s32 fn_8003761C();
GXTexObj * fn_80037628();
GXTexObj * fn_80037634();
s32 fn_80037640();
GXTexObj * fn_80037654();
Mtx34 * fn_80037678();
Mtx34 * fn_80037684();
ShadowConfig * fn_80037724();
s32 fn_80037740();
GXTexObj * fn_80037754();
Mtx34 * fn_80037778();
GXColor fn_80037784();
ShadowConfig * fn_80037790();
DispEntry * fn_8005B40C();
void fn_80036E78(s32 cameraId, void * param);
void fn_800362F4(s32 cameraId, void * param);

// US0 calls shadowCharShadowInit out of line. MWCC currently inlines it here.
void shadowInit()
{
    shadowCharShadowInit();
    dswp->flags = 2;
    dswp->drawCount = 0;
    dswp->configId = 0;
    dswp->colour = (GXColor) {0, 0, 0, 64};
    pswp->flags = 2;
    pswp->drawCount = 0;
    pswp->configId = 0;
    pswp->colour = (GXColor) {0, 0, 0, 64};
}

void fn_80035578()
{
    dispEntry(CAM_ID_3D, 9, 0.0f, shadowDisp, NULL);
    dispEntry(CAM_ID_1, 9, 0.0f, shadowDisp, NULL);
    dispEntry(CAM_ID_7, 9, 0.0f, shadowDisp, NULL);
    dispEntry(CAM_ID_9, 9, 0.0f, shadowDisp, NULL);
    if (cswp->unknown_0x10c)
        dispEntry(CAM_ID_2, 2, 0.0f, shadowDisp, NULL);
    dispEntry(CAM_ID_2, 4, 0.0f, shadowDisp, NULL);
    dispEntry(CAM_ID_2, 10, 0.0f, shadowDisp, NULL);
    dispEntry(CAM_ID_2, 14, 0.0f, shadowDisp, NULL);

    cswp->count = 0;
    cswp->pass.flags &= ~1;
    cswp->pass.drawCount = 0;
    if (strncmp(gp->mapName, "ls", 2) == 0)
        cswp->pass.colour.r = cswp->pass.colour.g = cswp->pass.colour.b = 255;
    else
        cswp->pass.colour.r = cswp->pass.colour.g = cswp->pass.colour.b = 0;

    pswp->flags &= ~1;
    pswp->drawCount = 0;
    dswp->flags &= ~1;
    dswp->drawCount = 0;
}

static inline void beginShadowPass(ShadowPass * pass, bool depth)
{
    GXInvalidateTexAll();
    u32 size = lbl_803C6A50[lbl_803C69C0[pass->configId].sizeIndex];
    if (depth)
        GXSetColorUpdate(false);
    GXGetViewportv(savedViewport);
    GXGetScissor(&savedScissor[0], &savedScissor[1], &savedScissor[2], &savedScissor[3]);
    GXSetViewport(0.0f, 0.0f, (f32) size, (f32) size, 0.0f, 1.0f);
    GXSetScissor(1, 1, size - 2, size - 2);

    ShadowConfig * config = &lbl_803C69C0[pass->configId];
    Vec3 eye;
    eye = config->eye;
    C_MTXLookAt(pass->viewMtx, &eye, &config->up, &config->target);
    if (config->projection == GX_PERSPECTIVE)
        C_MTXFrustum(pass->projMtx, config->halfHeight, -config->halfHeight,
                     config->halfWidth, -config->halfWidth, config->nearPlane, config->farPlane);
    else
        C_MTXOrtho(pass->projMtx, config->halfHeight, -config->halfHeight,
                   config->halfWidth, -config->halfWidth, config->nearPlane, config->farPlane);
    GXSetProjection(pass->projMtx, lbl_803C69C0[pass->configId].projection);
    PSMTXCopy(camGetCurPtr()->viewMtx, savedViewMtx);
    PSMTXCopy(pass->viewMtx, camGetCurPtr()->viewMtx);
}

// The pass ordering is visible in US0. Register allocation still differs.
void shadowDisp(s32 cameraId, void * param)
{
    DispEntry * entry = fn_8005B40C();
    if (cameraId == CAM_ID_3D || cameraId == CAM_ID_1 || cameraId == CAM_ID_7 ||
        cameraId == CAM_ID_9)
    {
        if (camGetPtr(cameraId)->projectionType == GX_ORTHOGRAPHIC)
            return;
        if (!strncmp(gp->mapName, "sp1", 3) || !strncmp(gp->mapName, "sp3", 3))
            return;

        shadowCharShadowDisp_Polygon(cameraId, param);
        camGetCurPtr();
        polygonInit();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX8);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetArray(GX_VA_POS, lbl_803C6C80, sizeof(Vec3));
        GXSetArray(GX_VA_CLR0, lbl_803C6F60, sizeof(GXColor));
        fn_80036E78(cameraId, param);
        shadowCharShadowDisp_Texture(cameraId, param);
    }
    else if (cameraId == CAM_ID_2)
    {
        switch ((u8) entry->renderMode)
        {
            case 2:
            {
                fn_800362F4(cameraId, param);
                ShadowConfig * config = &lbl_803C69C0[cswp->pass.configId];
                if (config->mode == 1)
                {
                    CamEntry * cam = camGetPtr(CAM_ID_3D);
                    config->eye.x = cam->target.x;
                    config->eye.y = 1000.0f + cam->target.y;
                    config->eye.z = cam->target.z;
                    config->up.x = 0.0f;
                    config->up.y = 0.0f;
                    config->up.z = -1.0f;
                    config->target = cam->target;
                }
                beginShadowPass(&cswp->pass, false);
                shadowCharShadowDisp_Projection(cameraId, param);
                projShadowEnd(cameraId, &cswp->pass);
                break;
            }
            case 4:
                beginShadowPass(pswp, false);
                break;
            case 10:
                projShadowEnd(cameraId, pswp);
                beginShadowPass(dswp, true);
                break;
            case 14:
                depthShadowEnd(cameraId, dswp);
                break;
        }
    }
}

void shadowCharShadowInit()
{
    cswp->pass.flags = 0;
    cswp->pass.drawCount = 0;
    cswp->pass.configId = 1;
    cswp->pass.colour = (GXColor) {0, 0, 0, 110};
    cswp->unknown_0x10c = 1;
    cswp->mode = 2;
    cswp->unknown_0x114 = 20.0f;
    cswp->collision = 1;
    cswp->count = 0;
    cswp->entries = (ShadowEntry *) __memAlloc(HEAP_MAIN, MAX_SHADOWOBJ * sizeof(ShadowEntry));
    CharShadowWork * work = cswp;
    u16 size = lbl_803C6A50[0];
    work->pass.image = smartAlloc(GXGetTexBufferSize(size, size, GX_TF_IA4, false, 0), 0);
}

void polygonInit()
{
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP,
                  GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, cswp->pass.colour);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_RASA, GX_CA_ZERO);
    GXSetFog(GX_FOG_NONE, (GXColor) {0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(true, GX_LEQUAL, false);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetArray(GX_VA_POS, lbl_803C6AA0, sizeof(Vec3));
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
}

void textureInit()
{
    GXTexObj texture;
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP,
                  GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, cswp->pass.colour);
    effGetTexObjN64(1, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetFog(GX_FOG_NONE, (GXColor) {0, 0, 0, 0}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(true, GX_LEQUAL, false);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

BOOL _filter(HitCheckQuery * query, HitObj * hit)
{
    u32 attr = hitGetAttr(hit);
    if (attr & 0x80000)
        return false;
    if (attr & 0x40000000)
        return false;
    if (attr & 0x80000000)
    {
        if (hit->owner.mobj->flag0 & 0x100)
            return false;
        if (fabsf(query->targetPos.x - hit->processedPosition.x) > 150.0f)
            return false;
    }
    return true;
}

void fn_800362F4(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    ShadowEntry * entry = cswp->entries;
    camGetCurPtr();
    for (s32 i = 0; i < cswp->count; i++, entry++)
    {
        Mtx34 * mtx = &entry->modelMtx;
        if (!entry->sizeX || !entry->sizeY)
            continue;
        if (entry->flags & 2)
            continue;
        if (entry->mode != 3 && (entry->flags & 1))
        {
            HitCheckQuery data;
            HitCheckQuery * query = &data;
            query->targetPos = entry->position;
            query->targetPos.y += 1.0f;
            query->targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
            query->targetDistance = 150.0f;
            if (hitCheckVecFilter(query, _filter) == NULL)
                continue;

            f32 height = entry->unknown_0x18;
            (*mtx)[0][3] = query->hitPos.x + query->hitNormal.x;
            (*mtx)[1][3] = query->hitPos.y + query->hitNormal.y;
            (*mtx)[2][3] = query->hitPos.z + query->hitNormal.z;

            (*mtx)[1][0] = query->hitNormal.x * entry->sizeX;
            (*mtx)[1][1] = query->hitNormal.y * height;
            (*mtx)[1][2] = query->hitNormal.z * entry->sizeY;

            (*mtx)[2][0] = 0.0f;
            (*mtx)[2][1] = query->hitNormal.z * entry->sizeY;
            (*mtx)[2][2] = -query->hitNormal.y * entry->sizeY;

            (*mtx)[0][0] = entry->sizeX * (-query->hitNormal.y * query->hitNormal.y -
                                           query->hitNormal.z * query->hitNormal.z);
            (*mtx)[0][1] = entry->sizeX * (query->hitNormal.x * query->hitNormal.y);
            (*mtx)[0][2] = entry->sizeX * (query->hitNormal.x * query->hitNormal.z);
        }
        else
        {
            PSMTXTrans(*mtx, entry->position.x, 1.5f + entry->position.y, entry->position.z);
            (*mtx)[0][0] = entry->sizeX;
            (*mtx)[2][2] = entry->sizeY;
            (*mtx)[1][1] = entry->unknown_0x18;
        }
        entry->flags |= 2;
    }
}

static inline void shadowVertex(f32 x, f32 y, f32 z, u8 alpha)
{
    GXPosition3f32(x, y, z);
    GXColor4u8(0, 0, 0, alpha);
}

// Fills the character shadow texture, then fades its four edges out.
void shadowCharShadowDisp_Projection(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    CharShadowWork * work = cswp;
    ShadowConfig * config = &lbl_803C69C0[work->pass.configId];
    camGetCurPtr();
    u8 alpha = cswp->pass.colour.a;
    polygonInit();
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {alpha, alpha, alpha, 255});
    GXSetZMode(false, GX_LEQUAL, false);
    if (work->pass.drawCount == 0)
        return;

    Mtx44 proj;
    C_MTXOrtho(proj, config->halfHeight, -config->halfHeight, config->halfWidth,
               -config->halfWidth, config->nearPlane, config->farPlane);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP,
                  GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);

    Vec3 eye = {0.0f, 1000.0f, 0.0f};
    Vec3 up = {0.0f, 0.0f, -1.0f};
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mtx34 view;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);

    f32 centre = 0.0f;
    f32 width = -config->halfWidth;
    f32 height = config->halfHeight;
    f32 fadeX = 0.2f * width;
    f32 fadeZ = 0.2f * height;
    GXBegin(GX_QUADS, GX_VTXFMT0, 16);
    shadowVertex(centre - width, centre, centre - height, 255);
    shadowVertex(centre + width, centre, centre - height, 255);
    shadowVertex(centre + width, centre, fadeZ + (centre - height), 0);
    shadowVertex(centre - width, centre, fadeZ + (centre - height), 0);

    shadowVertex(centre - width, centre, centre + height, 255);
    shadowVertex(centre + width, centre, centre + height, 255);
    shadowVertex(centre + width, centre, centre + height - fadeZ, 0);
    shadowVertex(centre - width, centre, centre + height - fadeZ, 0);

    shadowVertex(centre - width, centre, centre - height, 255);
    shadowVertex(centre - width, centre, centre + height, 255);
    shadowVertex(fadeX + (centre - width), centre, centre + height, 0);
    shadowVertex(fadeX + (centre - width), centre, centre - height, 0);

    shadowVertex(centre + width, centre, centre - height, 255);
    shadowVertex(centre + width, centre, centre + height, 255);
    shadowVertex(centre + width - fadeX, centre, centre + height, 0);
    shadowVertex(centre + width - fadeX, centre, centre - height, 0);
    GXEnd();
}

void shadowCharShadowDisp_Polygon(s32 cameraId, void * param)
{
    (void) param;
    ShadowEntry * entry = cswp->entries;
    CamEntry * cam = camGetCurPtr();
    Mtx34 * view = &cam->viewMtx;
    polygonInit();
    for (s32 i = 0; i < cswp->count; i++, entry++)
    {
        if (!entry->sizeX || !entry->sizeY)
            continue;
        if (entry->mode != 0)
            continue;
        if (!(entry->flags & 2))
            continue;
        if (entry->cameraId != cameraId)
            continue;

        if (cameraId == CAM_ID_1)
        {
            sysWaitDrawSync();
            GXClearBoundingBox();
        }
        Mtx34 mtx;
        PSMTXConcat(*view, entry->modelMtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 6);
        GXPosition1x8(0);
        GXPosition1x8(1);
        GXPosition1x8(2);
        GXPosition1x8(3);
        GXPosition1x8(4);
        GXPosition1x8(5);
        GXEnd();
        if (cameraId == CAM_ID_1)
        {
            u16 left, top, right, bottom;
            sysWaitDrawSync();
            GXReadBoundingBox(&left, &top, &right, &bottom);
            offscreenAddBoundingBox(entry->unknown_0x1c, left, top, right, bottom);
        }
    }
}

void shadowCharShadowDisp_Texture(s32 cameraId, void * param)
{
    (void) param;
    ShadowEntry * entry = cswp->entries;
    CamEntry * cam = camGetCurPtr();
    Mtx34 * view = &cam->viewMtx;
    textureInit();
    f32 size = 2.5f;
    for (s32 i = 0; i < cswp->count; i++, entry++)
    {
        if (!entry->sizeX || !entry->sizeY)
            continue;
        if (entry->mode != 1)
            continue;
        if (!(entry->flags & 2))
            continue;
        if (entry->cameraId != cameraId)
            continue;

        if (cameraId == CAM_ID_1)
        {
            sysWaitDrawSync();
            GXClearBoundingBox();
        }
        Mtx34 mtx;
        PSMTXConcat(*view, entry->modelMtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-size / 2.0f, 0.0f, size / 2.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(size / 2.0f, 0.0f, size / 2.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(size / 2.0f, 0.0f, -size / 2.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-size / 2.0f, 0.0f, -size / 2.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
        if (cameraId == CAM_ID_1)
        {
            u16 left, top, right, bottom;
            sysWaitDrawSync();
            GXReadBoundingBox(&left, &top, &right, &bottom);
            offscreenAddBoundingBox(entry->unknown_0x1c, left, top, right, bottom);
        }
    }
}

// NOT_DECOMPILED cylinder
// NOT_DECOMPILED fn_80036E78

s32 shadowEntry(f32 x, f32 y, f32 z, f32 size)
{
    s32 id = cswp->count;
    ShadowEntry * entry = &cswp->entries[id];
    if (id >= MAX_SHADOWOBJ)
        __assert2(__FILE__, 1723, "id < MAX_SHADOWOBJ", "shadowdrv:Entry Overflow\n");
    entry->flags = 0;
    if (cswp->collision)
        entry->flags |= 1;
    entry->position = (Vec3) {x, y, z};
    entry->sizeX = entry->sizeY = size;
    entry->unknown_0x18 = cswp->unknown_0x114;
    entry->mode = (u8) cswp->mode;
    entry->unknown_0x3 = 0;
    entry->unknown_0x1c = -1;
    entry->cameraId = CAM_ID_3D;
    entry->unknown_0x20 = 1.0f;
    entry->unknown_0x24 = 0.2f;
    entry->unknown_0x28 = 0.4f;
    entry->unknown_0x2c = 255;
    cswp->count++;
    return id;
}

s32 shadowEntryMode(f32 x, f32 y, f32 z, f32 size, u8 mode)
{
    s32 id = cswp->count;
    ShadowEntry * entry = &cswp->entries[id];
    if (id >= MAX_SHADOWOBJ)
        __assert2(__FILE__, 1780, "id < MAX_SHADOWOBJ", "shadowdrv:Entry Overflow\n");
    entry->flags = 0;
    if (cswp->collision)
        entry->flags |= 1;
    entry->position = (Vec3) {x, y, z};
    entry->sizeX = entry->sizeY = size;
    entry->unknown_0x18 = cswp->unknown_0x114;
    entry->mode = mode;
    entry->unknown_0x3 = 0;
    entry->unknown_0x1c = -1;
    entry->cameraId = CAM_ID_3D;
    entry->unknown_0x20 = 1.0f;
    entry->unknown_0x24 = 0.2f;
    entry->unknown_0x28 = 0.4f;
    entry->unknown_0x2c = 255;
    cswp->count++;
    return id;
}

void fn_800374B0(s32 id, u8 value)
{
    cswp->entries[id].unknown_0x3 = value;
}

void fn_800374C8(s32 id, u8 value)
{
    cswp->entries[id].unknown_0x2c = value;
}

void fn_800374E0(s32 id, f32 x, f32 y, f32 z)
{
    cswp->entries[id].position = (Vec3) {x, y, z};
}

void fn_80037520(s32 id, f32 a, f32 b, f32 c)
{
    ShadowEntry * entry = &cswp->entries[id];
    entry->unknown_0x20 = a;
    entry->unknown_0x24 = b;
    entry->unknown_0x28 = c;
}

void fn_80037540(s32 id)
{
    ShadowEntry * entry = &cswp->entries[id];
    entry->sizeX = entry->sizeY;
}

void fn_8003755C(s32 id, f32 x, f32 y)
{
    ShadowEntry * entry = &cswp->entries[id];
    entry->sizeX = x;
    entry->sizeY = y;
}

void fn_80037578(s32 id, s16 cameraId)
{
    cswp->entries[id].cameraId = cameraId;
}

void shadowSetCollision(s32 id, BOOL enabled)
{
    ShadowEntry * entry = &cswp->entries[id];
    if (enabled)
        entry->flags |= 1;
    else
        entry->flags &= ~1;
}

void fn_800375C4(s32 id, u16 mask)
{
    cswp->entries[id].flags &= ~mask;
}

GXTexObj * fn_800375E0()
{
    if (cswp->pass.flags & 1)
        return smartTexObj(&cswp->pass.texture, cswp->pass.image);
    return NULL;
}

Mtx34 * fn_80037604()
{
    return &cswp->pass.texMtx;
}

GXColor fn_80037610()
{
    return cswp->pass.colour;
}

s32 fn_8003761C()
{
    return cswp->unknown_0x10c;
}

GXTexObj * fn_80037628()
{
    return &lbl_804C7080;
}

GXTexObj * fn_80037634()
{
    return &lbl_804C70A0;
}

s32 fn_80037640()
{
    return dswp->drawCount++;
}

GXTexObj * fn_80037654()
{
    if (dswp->flags & 1)
        return smartTexObj(&dswp->texture, dswp->image);
    return NULL;
}

Mtx34 * fn_80037678()
{
    return &dswp->depthMtx;
}

Mtx34 * fn_80037684()
{
    return &dswp->texMtx;
}

GXColor shadowGetDepthShadowColor()
{
    GXColor colour;
    colour.r = (u8) ((255 - dswp->colour.r) * dswp->colour.a / 255);
    colour.g = (u8) ((255 - dswp->colour.g) * dswp->colour.a / 255);
    colour.b = (u8) ((255 - dswp->colour.b) * dswp->colour.a / 255);
    colour.a = 0;
    return colour;
}

ShadowConfig * fn_80037724()
{
    return &lbl_803C69C0[dswp->configId];
}

s32 fn_80037740()
{
    return pswp->drawCount++;
}

GXTexObj * fn_80037754()
{
    if (pswp->flags & 1)
        return smartTexObj(&pswp->texture, pswp->image);
    return NULL;
}

Mtx34 * fn_80037778()
{
    return &pswp->texMtx;
}

GXColor fn_80037784()
{
    return pswp->colour;
}

ShadowConfig * fn_80037790()
{
    return &lbl_803C69C0[pswp->configId];
}

void fn_800377AC(ShadowConfig * config, Mtx34 view, Mtx34 outDepth, Mtx34 outLight)
{
    bool fine = config->unknown_0x3c > 2;
    if (outLight != NULL)
    {
        Mtx34 light;
        if (config->projection == GX_PERSPECTIVE)
            C_MTXLightFrustum(light, -config->halfHeight, config->halfHeight, config->halfWidth,
                              -config->halfWidth, config->nearPlane, 0.5f, 0.5f, 0.5f, 0.5f);
        else
            C_MTXLightOrtho(light, -config->halfHeight, config->halfHeight, config->halfWidth,
                              -config->halfWidth, 0.5f, 0.5f, 0.5f, 0.5f);
        PSMTXConcat(light, view, outLight);
    }
    if (outDepth != NULL)
    {
        Mtx34 depth;
        f32 nearPlane = config->nearPlane;
        f32 farPlane = config->farPlane;
        f32 range = farPlane - nearPlane;
        PSMTXScale(depth, 0.0f, 0.0f, 0.0f);
        f32 steps = fine ? 256.0f : 16.0f;
        if (config->projection == GX_PERSPECTIVE)
        {
            depth[0][2] = farPlane / range;
            depth[0][3] = farPlane * nearPlane / range;
            depth[1][2] = depth[0][2] * steps;
            depth[1][3] = depth[0][3] * steps;
            depth[2][2] = 1.0f;
            depth[2][3] = config->depthBias;
        }
        else
        {
            depth[0][2] = -1.0f / range;
            depth[0][3] = -nearPlane / range;
            depth[1][2] = depth[0][2] * steps;
            depth[1][3] = depth[0][3] * steps;
            depth[2][3] = 1.0f + config->depthBias;
        }
        PSMTXConcat(depth, view, outDepth);
    }
}

// Restores the camera after a shadow pass and copies the drawn shadows into its texture.
void projShadowEnd(s32 cameraId, ShadowPass * pass)
{
    (void) cameraId;
    PSMTXCopy(savedViewMtx, camGetCurPtr()->viewMtx);
    GXSetViewport(savedViewport[0], savedViewport[1], savedViewport[2], savedViewport[3],
                  savedViewport[4], savedViewport[5]);
    GXSetScissor(savedScissor[0], savedScissor[1], savedScissor[2], savedScissor[3]);
    if (pass->drawCount != 0)
    {
        ShadowConfig * config = &lbl_803C69C0[pass->configId];
        u16 size = lbl_803C6A50[config->sizeIndex];
        if (pass->flags & 2)
        {
            u32 imageSize;
            if (pass->flags & 4)
                imageSize = GXGetTexBufferSize((u16) (size >> 1), (u16) (size >> 1),
                                               GX_TF_IA4, false, 0);
            else
                imageSize = GXGetTexBufferSize(size, size, GX_TF_IA4, false, 0);
            pass->image = smartAlloc(imageSize, SMART_TYPE_3);
        }

        GXSetTexCopySrc(0, 0, size, size);
        if (pass->flags & 4)
            GXSetTexCopyDst((u16) (size >> 1), (u16) (size >> 1), GX_TF_IA4, true);
        else
            GXSetTexCopyDst(size, size, GX_TF_IA4, false);
        GXSetZMode(true, GX_LEQUAL, true);
        GXCopyTex(pass->image->data, true);
        GXPixModeSync();

        if (pass->flags & 4)
            GXInitTexObj(&pass->texture, pass->image->data, (u16) (size >> 1), (u16) (size >> 1),
                         GX_TF_IA4, GX_CLAMP, GX_CLAMP, false);
        else
            GXInitTexObj(&pass->texture, pass->image->data, size, size, GX_TF_IA4, GX_CLAMP,
                         GX_CLAMP, false);
        GXInitTexObjLOD(&pass->texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false,
                        GX_ANISO_1);
        fn_800377AC(&lbl_803C69C0[pass->configId], pass->viewMtx, NULL, pass->texMtx);
        pass->flags |= 1;
    }
}
// NOT_DECOMPILED depthShadowEnd

}
