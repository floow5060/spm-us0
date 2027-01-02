/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/fontmgr.h>
#include <spm/guide.h>
#include <spm/icondrv.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec3 offset;
/* 0x1C */ f32 angle;
/* 0x20 */ f32 radius;
/* 0x24 */ f32 rotation;
/* 0x28 */ f32 drawAngle;
/* 0x2C */ f32 scale;
/* 0x30 */ s32 timer;
/* 0x34 */ s32 frame;
/* 0x38 */ s32 textureIndex;
/* 0x3C */ s32 unknown_0x3c;
/* 0x40 */ s32 duration;
/* 0x44 */ NPCEntry * target; // -1 for Mario, -2 for the guide
/* 0x48 */ s32 alpha;
/* 0x4C */ s32 cameraId;
/* 0x50 */ u8 unknown_0x50[4];
/* 0x54 */ s32 rotationTimer;
/* 0x58 */ char message[32];
} FukidashiWork;
SIZE_ASSERT(FukidashiWork, 0x78)

extern const s8 * lbl_803CA808[8];
extern const s8 * lbl_803CA864[9];

void fn_800C3BB8(FukidashiWork * work, s32 index);
void fn_800C40D8(EffEntry * entry);
void fn_800C435C(s32 cameraId, void * param);
void fn_800C5CF4(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800C5D08(EffEntry * entry);
void fn_800C5EAC(s32 cameraId, void * param);

static inline void placeBalloon(FukidashiWork * work, Vec3 * origin, Mtx34 mtx, f32 radius)
{
    work->position.x = origin->x + work->offset.x + mtx[0][1] * radius;
    work->position.y = origin->y + work->offset.y + mtx[1][1] * radius;
    work->position.z = origin->z + work->offset.z + mtx[2][1] * radius;
}

void fn_800C3BB8(FukidashiWork * work, s32 index)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    Vec3 axis = {0};
    axis.x = sinf(DEG_TO_RAD(cam->targetAngle));
    axis.z = -cosf(DEG_TO_RAD(cam->targetAngle));
    Mtx34 mtx;
    PSMTXRotAxisRad(mtx, &axis, DEG_TO_RAD(-(work->angle - 20.0f + index * 20)));
    if ((s32) work->target == -1)
    {
        MarioWork * mp = marioGetPtr();
        placeBalloon(work, &mp->position, mtx, 16.0f + work->radius);
    }
    else if ((s32) work->target == -2)
    {
        GuideWork * guide = guideGetWork();
        placeBalloon(work, &guide->pos, mtx, 4.0f + work->radius);
    }
    else if (work->target != NULL)
        placeBalloon(work, &work->target->position, mtx, 16.0f + work->radius);
    else
    {
        f32 radius = 16.0f + work->radius;
        work->position.x = work->offset.x + mtx[0][1] * radius;
        work->position.y = work->offset.y + mtx[1][1] * radius;
        work->position.z = work->offset.z + mtx[2][1] * radius;
    }
    work->drawAngle = work->angle - 20.0f + index * 20;
}

// NOT_DECOMPILED fn_800C3E2C

static inline s32 nextTexture(FukidashiWork * work, s32 type)
{
    s32 texture;
    if (work->duration == 0)
        texture = lbl_803CA808[type][work->frame / 2];
    else
        texture = lbl_803CA864[type][work->frame / 2];
    work->frame++;
    work->textureIndex = texture;
    return texture;
}

void fn_800C40D8(EffEntry * entry)
{
    FukidashiWork * work = (FukidashiWork *) entry->userWork;
    Vec3 pos;
    pos.x = work->position.x;
    pos.y = work->position.y;
    pos.z = work->position.z;
    s32 type = work->type;
    s32 texture = nextTexture(work, type);
    if (texture < 0)
    {
        if (texture == -1)
        {
            effDelete(entry);
            return;
        }
        work->frame = (-10 - texture) * 2;
        nextTexture(work, type);
    }

    if (type == 6)
    {
        switch (work->rotationTimer)
        {
            case 0:
                work->rotation += 22.5f;
                if (work->rotation >= 0.0f)
                {
                    work->rotation = 0.0f;
                    work->rotationTimer++;
                }
                break;
            case 120:
                work->rotation -= 9.0f;
                if (work->rotation <= -90.0f)
                {
                    effDelete(entry);
                    return;
                }
                break;
            default:
                work->rotationTimer++;
                break;
        }
    }
    else if (work->duration > 0)
    {
        if (work->timer < 10000)
            work->timer--;
        if (work->timer < 0)
        {
            effDelete(entry);
            return;
        }
    }

    if (work->target != NULL)
        fn_800C3BB8(work, 1);
    if (work->type == 4)
        dispEntry(work->cameraId, 10, dispCalcZ(&pos), fn_800C435C, entry);
    else
        dispEntry(work->cameraId, 13, dispCalcZ(&pos), fn_800C435C, entry);
}

// NOT_DECOMPILED fn_800C435C
// NOT_DECOMPILED fn_800C5BC4

void fn_800C5CF4(EffEntry * entry, f32 x, f32 y, f32 z)
{
    FukidashiWork * work = (FukidashiWork *) entry->userWork;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
}

void fn_800C5D08(EffEntry * entry)
{
    FukidashiWork * work = (FukidashiWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->timer = 8;
        return;
    }
    if (work->duration < 600)
        work->duration++;
    if (work->duration < 8)
        work->alpha = work->duration * 32 + 31;
    if (work->duration > 300)
    {
        work->alpha = 255 - (work->duration - 300) * 32;
        if (work->alpha < 0)
            work->alpha = 0;
    }
    if (work->type >= 16)
        work->alpha = 0;
    if (work->timer < 1000)
        work->timer--;
    if (work->timer < 8)
        work->scale = work->timer / 8.0f;
    if (work->timer < 0)
    {
        effDelete(entry);
        return;
    }
    if (marioKeyOffChk() || marioCtrlOffChk() || marioGetPtr()->motionId == MOT_BOTTOMLESS)
    {
        if (work->position.y <= -5000.0f)
            return;
    }
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800C5EAC, entry);
}

void fn_800C5EAC(s32 cameraId, void * param)
{
    GXColor colour = {255, 255, 255, 255};
    EffEntry * entry = (EffEntry *) param;
    FukidashiWork * work = (FukidashiWork *) entry->userWork;
    Vec3 down;
    marioGetPtr();
    marioGetGravUnitDown(&down);

    Mtx34 mtx, temp, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), temp, 'y');
    PSMTXConcat(mtx, temp, mtx);
    PSMTXRotRad(DEG_TO_RAD(angleABf(0.0f, 0.0f, down.x, down.y)), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, scale, mtx);

    switch (work->type & 0xf)
    {
        case 0:
            iconDispGxCol(mtx, 0x8080, 322, colour);
            break;
        case 1:
            iconDispGxCol(mtx, 0x8080, 323, colour);
            break;
        case 2:
            iconDispGxCol(mtx, 0x8080, 324, colour);
            break;
        case 3:
            iconDispGxCol(mtx, 0x8080, 325, colour);
            break;
        case 4:
            iconDispGxCol(mtx, 0x8080, 326, colour);
            break;
    }
    const char * message = work->message;
    if (work->alpha != 0)
    {
        colour.a = (u8) work->alpha;
        PSMTXTrans(temp, 0.0f, 25.0f, 0.0f);
        PSMTXConcat(mtx, temp, mtx);
        iconDispGxCol(mtx, 0x8080, 327, colour);
        if (*message != '\0')
        {
            f32 width = FontGetMessageWidth(message);
            PSMTXTrans(temp, -width / 2.0f, 38.0f, 0.0f);
            PSMTXScale(scale, 0.4f, 0.5f, 1.0f);
            PSMTXConcat(mtx, scale, mtx);
            PSMTXConcat(mtx, temp, mtx);
            FontDrawStart_alpha(colour.a);
            GXSetZMode(false, GX_LEQUAL, false);
            FontDrawMessageMtx(mtx, message);
        }
    }
}

}
