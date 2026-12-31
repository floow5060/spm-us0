/*
    This file is not linked into the final DOL.
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

EffEntry * fn_800615C4();

// The first element holds the common values, the others one character each.
typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position; // world position, or the offset of a character
/* 0x10 */ Vec3 screenPosition;
/* 0x1C */ Vec3 target;
/* 0x28 */ f32 scale;
/* 0x2C */ s16 rotation;
/* 0x2E */ s16 timer;
/* 0x30 */ s16 unknown_0x30;
/* 0x32 */ s16 delay; // frames until the character appears
/* 0x34 */ s16 id; // digit, 10 for '-' or 11 for 'x'
/* 0x36 */ s16 alpha;
} ScoreWork;
SIZE_ASSERT(ScoreWork, 0x38)

EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z);
void fn_800D1C50(EffEntry * entry);
void fn_800D1E7C(s32 cameraId, void * param);

EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z)
{
    s32 i;
    char buffer[40];
    EffEntry * entry = fn_800615C4();
    if (multiplier > 1)
        sprintf(buffer, "%dx%d", xp, multiplier);
    else
        sprintf(buffer, "%d", xp);

    s32 count = (s32) strlen(buffer) + 1;
    entry->effName = "Score";
    entry->count = count;
    ScoreWork * work = (ScoreWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(ScoreWork));
    entry->userWork = work;
    entry->mainFunc = fn_800D1C50;

    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->unknown_0x30 = 0;
    work->timer = 0;
    work->scale = 0.375f;

    // The effect heap zeroes the screen positions until each delay expires.
    work++;
    f32 total = 0.0f;
    for (i = 1; i < entry->count; i++)
    {
        switch (buffer[i - 1])
        {
            case '1':
                total += 16.0f;
                break;
            default:
                total += 48.0f;
                break;
        }
        if (i != entry->count - 1)
            total += 5.0f;
    }

    f32 offset = 0.0f;
    for (i = 1; i < entry->count; i++, work++)
    {
        f32 width = 48.0f;
        switch (buffer[i - 1])
        {
            case '-':
                work->id = 10;
                break;
            case 'x':
                work->id = 11;
                break;
            case '1':
                width = 16.0f;
                work->id = (s16) (buffer[i - 1] - '0');
                break;
            default:
                work->id = (s16) (buffer[i - 1] - '0');
                break;
        }
        work->position.x = -total / 2.0f + offset + width / 2.0f;
        work->position.y = -40.0f;
        work->position.z = 0.0f;
        work->target.x = 0.0f;
        work->target.y = 210.0f;
        work->target.z = 0.0f;
        work->rotation = 0;
        work->unknown_0x30 = 0;
        work->timer = 0;
        work->delay = (s16) ((i - 1) * 5);
        work->alpha = 255;
        offset += width;
        offset += 5.0f;
    }
    return entry;
}

// The characters rise one after another, then fly to the target and fade out.
void fn_800D1C50(EffEntry * entry)
{
    ScoreWork * work = (ScoreWork *) entry->userWork;
    s32 i;
    Vec3 pos = {work->position.x, work->position.y, work->position.z};
    Vec3 screen;
    getScreenPoint(&pos, &screen);
    work->timer++;

    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
        {
            work->delay--;
            continue;
        }
        work->timer++;
        f32 rise = (work->timer < 10) ? intplGetValue(12, 0.0f, 40.0f, work->timer, 10) : 40.0f;
        work->screenPosition.x = screen.x + rise;
        work->screenPosition.y = screen.y + rise;
        work->screenPosition.z = 0.0f;

        s32 start = 60 + 5 * i;
        if (work->timer >= start)
        {
            s32 frame = work->timer - start;
            f32 t = intplGetValue(11, 0.0f, 1.0f, frame, 60);
            work->rotation += 10.0f;
            work->screenPosition.x = work->target.x * t + (1.0f - t) * work->screenPosition.x;
            work->screenPosition.y = work->target.y * t + (1.0f - t) * work->screenPosition.y;
            work->screenPosition.z = work->target.z * t + (1.0f - t) * work->screenPosition.z;
            work->alpha -= 4;
            if (work->alpha < 0)
                work->alpha = 0;
            if (frame >= 60)
            {
                effDelete(entry);
                return;
            }
        }
    }
    dispEntry(CAM_ID_2D, 4, 1000.0f, fn_800D1E7C, entry);
}

// Dot patterns of the characters, 3 columns by 5 rows
extern u16 lbl_803CB188[];

// Draws each character as a pattern of textured squares.
void fn_800D1E7C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ScoreWork * work = (ScoreWork *) entry->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    f32 scale = work->scale;

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(true, GX_LEQUAL, false);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    GXTexObj texture;
    effGetTexObj(38, &texture);
    GXLoadTexObj(&texture, GX_TEXMAP0);

    GXColor colour;
    if (work[1].id == 10) // a minus sign
        colour = (GXColor) {255, 0, 0, 255};
    else
        colour = (GXColor) {255, 255, 255, 255};

    Mtx34 mtx, scaleMtx, rotation, view, dot;
    f32 dotSize = 16.0f;
    s32 i, col, row;
    work++;
    for (i = 1; i < entry->count; i++, work++)
    {
        s32 timer = work->timer;
        colour.a = (u8) work->alpha;
        GXSetChanMatColor(GX_COLOR0A0, colour);

        PSMTXTrans(mtx, work->screenPosition.x, work->screenPosition.y, work->screenPosition.z);
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
        PSMTXScale(scaleMtx, scale, scale, scale);
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXConcat(mtx, scaleMtx, mtx);
        PSMTXConcat(cam->viewMtx, mtx, view);

        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXRotRad(DEG_TO_RAD(work->rotation), rotation, 'z');
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXConcat(view, mtx, mtx);

        // The columns and rows appear one per frame.
        for (col = 0; col < timer && col < 3; col++)
        {
            for (row = 0; row < timer && row < 5; row++)
            {
                if (lbl_803CB188[work->id] & (1 << ((4 - row) * 3 + (2 - col))))
                {
                    PSMTXTrans(dot, (col - 1) * dotSize, -(row - 2) * dotSize, 0.0f);
                    PSMTXConcat(mtx, dot, dot);
                    GXLoadPosMtxImm(dot, GX_PNMTX0);
                    GXSetCurrentMtx(GX_PNMTX0);
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(-dotSize / 2.0f, dotSize / 2.0f, 0.0f);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(dotSize / 2.0f, dotSize / 2.0f, 0.0f);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(dotSize / 2.0f, -dotSize / 2.0f, 0.0f);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(-dotSize / 2.0f, -dotSize / 2.0f, 0.0f);
                    GXTexCoord2f32(0.0f, 1.0f);
                    GXEnd();
                }
            }
        }
    }
}

}
