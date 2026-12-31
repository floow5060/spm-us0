/*
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

#define AUDIENCE_LEVEL_COUNT 5
#define AUDIENCE_MEMBER_COUNT 50
#define AUDIENCE_DURATION_OFF 1000 // the effect stays until the soft delete

extern f32 lbl_803CB0F8[16]; // vertical movement for each phase
extern s32 lbl_803CB138[AUDIENCE_LEVEL_COUNT]; // number of records in use for each level

EffEntry * fn_800615C4();

// The first record contains the values of the whole effect.
typedef struct
{
/* 0x00 */ s32 level;
/* 0x04 */ f32 x, y, z;
/* 0x10 */ f32 baseX, baseY, baseZ;
/* 0x1C */ f32 angle; // in degrees
/* 0x20 */ s32 frame;
/* 0x24 */ s32 duration; // in frames
/* 0x28 */ s32 phase;
/* 0x2C */ s32 alpha;
/* 0x30 */ s32 texture;
} AudienceWork;
SIZE_ASSERT(AudienceWork, 0x34)

EffEntry * fn_800CF5C0(s32 level, s32 duration, f32 x, f32 y, f32 z);
void fn_800CFA64(EffEntry * entry);
void fn_800CFC7C(s32 cameraId, void * param);
void fn_800D0070(EffEntry * entry, s32 change);

// The audience at the edge of the screen while Mario does stylish moves
EffEntry * fn_800CF5C0(s32 level, s32 duration, f32 x, f32 y, f32 z)
{
    AudienceWork * work;
    EffEntry * entry = fn_800615C4();
    entry->effName = "Audience";
    entry->count = 1 + AUDIENCE_MEMBER_COUNT;
    work = (AudienceWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(AudienceWork));
    entry->userWork = work;
    entry->mainFunc = fn_800CFA64;
    entry->flags |= 2;
    work->level = level;
    work->baseX = x;
    work->baseY = y;
    work->baseZ = z;
    work->frame = 0;
    work->duration = duration > 0 ? duration : AUDIENCE_DURATION_OFF;
    work->phase = 0;

    work++;
    s32 i;
    for (i = 1; i < entry->count; i++, work++)
    {
        bool inner = false;
        f32 angle;
        if (i < 15)
        {
            angle = -80.0f + 160.0f * i / 15.0f;
            angle += -5.0f + frand(10.0f);
        }
        else if (i < 40)
        {
            angle = 90.0f + 180.0f * (i - 15) / 25.0f;
            angle += -5.0f + frand(10.0f);
        }
        else
        {
            angle = 135.0f + frand(90.0f);
            inner = true;
        }

        // Moves the point from the circle to the edge of a rectangle
        f32 s, c;
        sincosf(angle, &s, &c);
        f32 absS = fabsf(s);
        f32 absC = fabsf(c);
        f32 factor;
        if (absS > absC)
            factor = 1.0f / absS;
        else
            factor = 1.0f / absC;
        if (inner)
            factor *= 0.85f + frand(0.95f - 0.85f);
        work->baseX = 274.0f * s * factor;
        work->baseY = 210.0f * -c * factor;
        work->angle = angleABf(0.0f, 0.0f, s, -c);
        work->baseZ = i;
        work->phase = rand() & 15;
        work->frame = 0;
        work->texture = rand() % 5;
    }

    // Mixes the members, because lower levels only use the first ones
    work = (AudienceWork *) entry->userWork;
    for (i = 0; i < 100; i++)
    {
        s32 first = irand(AUDIENCE_MEMBER_COUNT - 1) + 1;
        s32 second = irand(AUDIENCE_MEMBER_COUNT - 1) + 1;
        AudienceWork temp;
        temp = work[first];
        work[first] = work[second];
        work[second] = temp;
    }
    return entry;
}

void fn_800CFA64(EffEntry * entry)
{
    AudienceWork * work = (AudienceWork *) entry->userWork;
    bool fading = false;
    // Fading uses a common distance. Otherwise each member computes its own.
    f32 distance;
    s32 alpha;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->duration = 16;
    }
    if (work->duration < AUDIENCE_DURATION_OFF)
        work->duration--;
    if (work->duration < 12)
    {
        work->alpha = work->duration * 23;
        distance = intplGetValue(INTPL_MODE_COS_IN_OUT, 100.0f, 0.0f, work->duration, 11);
        alpha = work->alpha;
        fading = true;
    }
    if (work->duration < 0)
    {
        effDelete(entry);
        return;
    }

    s32 i;
    s32 count = lbl_803CB138[work->level];
    work++;
    for (i = 1; i < count; i++, work++)
    {
        f32 angle = angleABf(0.0f, 0.0f, work->baseX, work->baseY);
        work->baseY += lbl_803CB0F8[work->phase];
        if (!fading)
        {
            // The members come in from the outside
            s32 frame = ++work->frame;
            if (frame < 12)
            {
                work->alpha = frame * 23 + 2;
                distance = intplGetValue(INTPL_MODE_COS_IN_OUT, 100.0f, 0.0f, work->frame, 11);
            }
            else
            {
                work->alpha = 255;
                distance = 0.0f;
            }
        }
        else
            work->alpha = alpha;
        work->x = work->baseX + distance * sinf(DEG_TO_RAD(angle));
        work->y = work->baseY + -distance * cosf(DEG_TO_RAD(angle));
        work->z = work->baseZ;
        work->phase = (work->phase + 1) & 15;
    }
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_800CFC7C, entry);
}

void fn_800CFC7C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    CamEntry * camera = camGetPtr(cameraId);
    AudienceWork * work = (AudienceWork *) entry->userWork;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(true, GX_LEQUAL, false);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCullMode(GX_CULL_NONE);

    Mtx34 mtx, rotation, base;
    f32 x = work->x;
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        x *= 4.0f / 3.0f;
    PSMTXTrans(mtx, x, work->y, work->z);
    PSMTXConcat(camera->viewMtx, mtx, base);

    s32 i;
    s32 count = lbl_803CB138[work->level];
    work++;
    for (i = 1; i < count; i++, work++)
    {
        GXTexObj tex;
        effGetTexObj(work->texture + 28, &tex);
        GXLoadTexObj(&tex, GX_TEXMAP0);
        x = work->x;
        if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
            x *= 4.0f / 3.0f;
        GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, (u8) work->alpha});
        PSMTXTrans(mtx, x, work->y, work->z);
        PSMTXRotRad(DEG_TO_RAD(work->angle), rotation, 'z');
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXConcat(base, mtx, mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        f32 width = GXGetTexObjWidth(&tex) / 2.0f;
        f32 height = GXGetTexObjHeight(&tex) / 2.0f;
        width *= 1.5f;
        height *= 1.5f;
        GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXEnd();
    }
}

void fn_800D0070(EffEntry * entry, s32 change)
{
    AudienceWork * work = (AudienceWork *) entry->userWork;
    work->level += change;
    if (work->level >= AUDIENCE_LEVEL_COUNT)
        work->level = AUDIENCE_LEVEL_COUNT - 1;
}

}
