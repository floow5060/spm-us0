/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Shadow work and initialization adapted from doldecomp/ttyd (see LICENSE-ttyd.txt).
    The three passes share a prefix in US0. Only observed fields are named.
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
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
    u8 unknown_0x2d[0x60 - 0x2d];
} ShadowEntry;
SIZE_ASSERT(ShadowEntry, 0x60)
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
    u8 unknown_0x3c[4];
    s32 sizeIndex;
    u8 unknown_0x44[4];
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
extern GXTexObj lbl_804C7080;
extern GXTexObj lbl_804C70A0;
extern f32 lbl_804C70C0[6];
extern u32 lbl_804C70D8[4];
extern Mtx34 lbl_804C70E8;

void fn_80035578();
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
    GXGetViewportv(lbl_804C70C0);
    GXGetScissor(&lbl_804C70D8[0], &lbl_804C70D8[1], &lbl_804C70D8[2], &lbl_804C70D8[3]);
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
    PSMTXCopy(camGetCurPtr()->viewMtx, lbl_804C70E8);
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
        polygonInit(camGetCurPtr());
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

// NOT_DECOMPILED polygonInit
// NOT_DECOMPILED textureInit
// NOT_DECOMPILED _filter
// NOT_DECOMPILED fn_800362F4
// NOT_DECOMPILED shadowCharShadowDisp_Projection
// NOT_DECOMPILED shadowCharShadowDisp_Polygon
// NOT_DECOMPILED shadowCharShadowDisp_Texture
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
    colour.a = 0;
    colour.r = (u8) ((255 - dswp->colour.r) * dswp->colour.a / 255);
    colour.g = (u8) ((255 - dswp->colour.g) * dswp->colour.a / 255);
    colour.b = (u8) ((255 - dswp->colour.b) * dswp->colour.a / 255);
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

// NOT_DECOMPILED fn_800377AC
// NOT_DECOMPILED projShadowEnd
// NOT_DECOMPILED depthShadowEnd

}
