/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/fontmgr.h>
#include <spm/mario.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <wii/os/OSCache.h>

extern "C" {

typedef struct
{
    u8 visible;
    u8 padding[3];
    Vec2 position;
    Vec2 previous;
    Vec2 history[3];
    s32 historyIndex;
    Vec2 unknown_0x30;
} ScissorPoint;
SIZE_ASSERT(ScissorPoint, 0x38)

typedef struct
{
    s32 poseId;
    Vec3 position;
    Vec3 center;
    f32 scale;
    f32 width;
    f32 height;
    f32 baseWidth;
    f32 baseHeight;
    f32 angle;
} ScissorTarget;
SIZE_ASSERT(ScissorTarget, 0x34)

typedef struct
{
/* 0x0000 */ s32 state;
/* 0x0004 */ s32 timer;
/* 0x0008 */ s16 growthTimer;
/* 0x000A */ s8 missTimer;
/* 0x000B */ s8 delay;
/* 0x000C */ s32 level;
/* 0x0010 */ ScissorPoint point;
/* 0x0048 */ Vec2 points[512];
/* 0x1048 */ s32 pointCount;
/* 0x104C */ Vec2 triangles[512][3];
/* 0x404C */ s32 triangleCount;
/* 0x4050 */ ScissorTarget target;
} ScissorWork;
SIZE_ASSERT(ScissorWork, 0x4084)

s32 fn_80022318(ScissorWork * work, Vec3 * point);
void fn_8001E70C(AcEntry * entry);
void fn_8001F284(s32 cameraId, void * param);
void fn_800208F0(ScissorTarget * target);
s32 fn_80021480(Vec2 * a, Vec2 * b, Vec2 * points, s32 count);
void fn_80021940(ScissorWork * work, Vec2 * points, s32 count);
s32 fn_80021F0C(ScissorWork * work);
s32 fn_80022108(ScissorWork * work);
f32 fn_8015DF84(s32 index);
f32 fn_8015DFC4(s32 index);
f32 fn_8015E00C(s32 index);
void fn_8015E054(s32 index, Vec3 * pos);
void fn_8001E5DC(AcEntry * entry);
void fn_8001EF18(AcEntry * entry);
void fn_8001F178(s32 cameraId, void * param);
void fn_800207B0(ScissorPoint * point);
s32 fn_80020B4C(Vec2 * a, Vec2 * b, Vec2 * c, Vec2 * d, Vec2 * out);
s32 fn_80021290(Vec2 * a, Vec2 * b, Vec2 * c, Vec2 * d, Vec2 * out);
s32 fn_800213A0(Vec2 * a, Vec2 * b, Vec2 * c, Vec2 * d, Vec2 * out);

void fn_8001E5DC(AcEntry * entry)
{
    // US0 issues both getters before allocating the command, even though it drops the results.
    marioGetPtr();
    camGetPtr(CAM_ID_3D);
    entry->results = 0;
    entry->flags |= AC_FLAG_POINTER;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(ScissorWork));
    ScissorWork * work = (ScissorWork *) entry->acDefEntry;
    memset(work, 0, sizeof(ScissorWork));
    work->state = 0;
    work->timer = 620;
    ScissorPoint * point = &work->point;
    fn_800207B0(point);
    point->visible = 0;
    work->target.poseId = animPoseEntry("e_killer_k2", 0);
    animPoseSetAnim(work->target.poseId, "O_1_a", true);
    animPoseSetMaterialFlagOn(work->target.poseId, 0x60000000);
    work->target.scale = fn_8015DF84(0);
    work->target.width = work->target.baseWidth = fn_8015DFC4(0);
    work->target.height = work->target.baseHeight = fn_8015E00C(0);
    fn_8015E054(0, &work->target.position);
    work->target.center.x = work->target.position.x;
    work->target.center.y = work->target.position.y;
    work->target.center.z = work->target.position.z;
    work->target.center.y += 0.5f * work->target.height;
    work->target.angle = 90.0f;
}

// Both history resets copy the offscreen sentinel by value from US0 writable data.
static Vec2 offscreen = {-1000.0f, -1000.0f};

static inline Vec2 getOffscreenPoint()
{
    return offscreen;
}

static inline void clearHistory(ScissorPoint * point)
{
    for (s32 i = 0; i < 3; i++)
        point->history[i] = getOffscreenPoint();
    point->historyIndex = 0;
}

void fn_8001E70C(AcEntry * entry)
{
    ScissorWork * work = (ScissorWork *) entry->acDefEntry;
    ScissorPoint * point = &work->point;
    Vec2 * points = work->points;
    ScissorTarget * target = &work->target;
    WpadWork * pad = wpadGetWork();

    point->visible = 0;
    if (pad->statuses[0][0].dpdStatus >= 2)
    {
        point->visible = 1;
        f32 width = gp->framebufferHeight * camGetPtr(CAM_ID_2D)->aspect;
        point->position.x = pad->statuses[0][0].pointingPos.x * width / 2.0f;
        point->position.y = pad->statuses[0][0].pointingPos.y * -gp->framebufferHeight / 2.0f;
    }

    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            point->previous.x = point->position.x;
            point->previous.y = point->position.y;
            for (s32 i = 0; i < 3; i++)
            {
                point->history[i].x = point->position.x;
                point->history[i].y = point->position.y;
            }
            point->historyIndex = 0;
            break;

        case 10:
            target->angle -= 360.0f / gp->fps;
            if (target->angle <= 0.0f)
            {
                target->angle = 0.0f;
                work->state = 20;
            }
            break;

        case 20:
            if (--work->timer < 0)
            {
                work->state = 50;
                break;
            }
            if (!point->visible)
            {
                clearHistory(point);
                break;
            }
            if (gp->frameCounter % 10 == 0 &&
                (fabsf(point->position.x - point->previous.x) >= 5.0f ||
                 fabsf(point->position.y - point->previous.y) >= 5.0f))
                spsndSFXOn("SFX_I_AC_LINE_DRAW1");

            if (gp->frameCounter % 2 == 0 && work->pointCount < 512 &&
                (point->position.x != point->previous.x || point->position.y != point->previous.y))
            {
                points[work->pointCount] = point->position;
                work->pointCount++;
                point->previous.x = point->position.x;
                point->previous.y = point->position.y;
            }
            if (gp->frameCounter % 3 == 0)
            {
                point->history[point->historyIndex] = point->position;
                if (++point->historyIndex >= 3)
                    point->historyIndex = 0;
            }

            if (fn_80021F0C(work))
            {
                Vec2 * copy = (Vec2 *) __memAlloc(HEAP_MAP, work->pointCount * sizeof(Vec2));
                memcpy(copy, work->points, work->pointCount * sizeof(Vec2));
                work->triangleCount = 0;
                fn_80021940(work, copy, work->pointCount);
                DCFlushRange(work->triangles, sizeof(work->triangles));
                if (fn_80022108(work))
                {
                    if (work->level < 4)
                    {
                        work->level++;
                        work->state = 30;
                    }
                }
                else
                    work->state = 40;
                clearHistory(point);
                work->pointCount = 0;
            }
            else if (work->pointCount >= 512)
                work->pointCount = 0;
            break;

        case 30:
            spsndSFXOn_3D("SFX_I_OBAKE_BIG1", &target->position);
            work->growthTimer = 0;
            work->state++;
            // fall through
        case 31:
        {
            f32 start = fn_8015DF84(work->level - 1);
            f32 end = fn_8015DF84(work->level);
            s32 changed = 0;
            work->growthTimer++;
            s32 step = work->growthTimer / 10;
            s32 frame = work->growthTimer % 10;
            if (frame == 4)
            {
                target->scale = start + (step + 1) * (end - start) / 3.0f;
                changed = 1;
            }
            else if (frame == 9)
            {
                target->scale = start + step * (end - start) / 3.0f;
                changed = 1;
            }
            else if (frame == 0 && step >= 4)
            {
                target->scale = end;
                work->pointCount = 0;
                work->state = 50;
                changed = 1;
            }
            if (changed)
            {
                target->width = target->baseWidth * target->scale;
                target->height = target->baseHeight * target->scale;
                target->position.y = target->center.y - 0.5f * target->height;
            }
            break;
        }

        case 40:
            spsndSFXOn("SFX_I_AC_BUTTON_NG1");
            work->missTimer = 0;
            work->state++;
            // fall through
        case 41:
            work->missTimer++;
            if (work->missTimer > 15)
            {
                work->pointCount = 0;
                work->state = 20;
            }
            break;

        case 50:
            target->angle += 1080.0f / gp->fps;
            if (target->angle >= 450.0f)
            {
                target->angle = 90.0f;
                work->delay = 0;
                work->state = 60;
            }
            break;

        case 60:
            work->delay++;
            if (work->delay > 10)
            {
                if (work->level >= 4 || work->timer < 0)
                    work->state = 70;
                else
                {
                    fn_800208F0(target);
                    work->state = 10;
                }
            }
            break;

        case 70:
            entry->results = work->level + 2;
            work->state++;
            break;
        case 71:
            break;
    }

    if (work->state < 70 && point->visible)
        dispEntry(CAM_ID_2D, 10, 700.0f, fn_8001F178, entry);
    if (work->state > 0 && work->state < 60)
        dispEntry(CAM_ID_2D, 4, 700.0f, fn_8001F284, entry);
}

void fn_8001EF18(AcEntry * entry)
{
    ScissorWork * work = (ScissorWork *) entry->acDefEntry;
    animPoseRelease(work->target.poseId);
    __memFree(HEAP_MAP, work);
}

void fn_8001EF54(s32 cameraId, void * param);

void fn_8001EF54(s32 cameraId, void * param)
{
    s32 hueOffset;
    Vec2 * point;
    AcEntry * entry = (AcEntry *) param;
    ScissorWork * work = (ScissorWork *) entry->acDefEntry;
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(camGetPtr(cameraId)->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetLineWidth(16, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    point = work->points;
    s32 i;
    for (i = 0, hueOffset = 0; i < work->pointCount - 1; i++, point++, hueOffset += 2)
    {
        GXColor hsv = {0, 255, 255, 255};
        hsv.r = (u8) (((gp->frameCounter + hueOffset) % 127) * 2);
        GXSetChanMatColor(GX_COLOR0A0, HSV2RGB(hsv));
        GXBegin(GX_LINES, GX_VTXFMT0, 2);
        GXPosition3f32(point[0].x, point[0].y, 0.0f);
        GXPosition3f32(point[1].x, point[1].y, 0.0f);
        GXEnd();
    }

    if (work->state < 70 && work->point.visible)
    {
        Vec3 pos;
        pos.x = work->point.position.x;
        pos.y = work->point.position.y - 14.0f;
        pos.z = 0.0f;
        iconDispGx(0.6f, &pos, 0x10, 0x1b);
    }
}


void fn_8001F178(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ScissorWork * work = (ScissorWork *) entry->acDefEntry;
    ScissorPoint * point = &work->point;
    s32 index = point->historyIndex - 1;
    if (index < 0)
        index = 2;
    for (s32 i = 0; i < 3; i++)
    {
        Mtx34 scale, translation;
        PSMTXScale(scale, 0.6f, 0.6f, 1.0f);
        PSMTXTrans(translation, point->history[index].x, point->history[index].y - 14.0f, 0.0f);
        PSMTXConcat(translation, scale, scale);
        iconDispGxCol(scale, 0x10, 0x1b, (GXColor) {255, 255, 255, (u8) (128 - i * 42)});
        if (--index < 0)
            index = 2;
    }
}

void fn_8001F284(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ScissorWork * work = (ScissorWork *) entry->acDefEntry;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    CamEntry saved;
    Mtx34 scale, rotation, translation;
    f32 viewport[GX_VIEWPORT_SZ];
    f32 projection[GX_PROJECTION_SZ];

    GXGetProjectionv(projection);
    GXGetViewportv(viewport);
    saved = *camGetCurPtr();
    GXSetProjection(cam->projMtx, cam->projectionType);
    *camGetCurPtr() = *cam;

    f32 size = 2.0f * work->target.scale;
    PSMTXScale(scale, size, size, size);
    f32 offset = -marioGetPtr()->unknown_0x170;
    PSMTXRotRad(DEG_TO_RAD(reviseAngle(work->target.angle + offset)), rotation, 'y');
    PSMTXConcat(rotation, scale, scale);
    PSMTXTrans(translation, work->target.position.x, work->target.position.y,
               work->target.position.z);
    PSMTXConcat(translation, scale, scale);

    animPoseSetMaterialFlagOn(work->target.poseId, 0x2000);
    animPoseSetMaterialEvtColor(work->target.poseId, (GXColor) {255, 255, 255, entry->colour.a});
    animPoseDrawMtx(work->target.poseId, scale, 1, 0.0f, 1.0f);
    animPoseDrawMtx(work->target.poseId, scale, 2, 0.0f, 1.0f);
    animPoseDrawMtx(work->target.poseId, scale, 3, 0.0f, 1.0f);

    GXSetProjectionv(projection);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    *camGetCurPtr() = saved;
}

void fn_800207B0(ScissorPoint * point)
{
    f32 angle = frand(359.0f);
    f32 radius = frand(1.0f);
    f32 sine, cosine;
    sincosf(angle, &sine, &cosine);
    if (sine > 0.0f)
        point->position.x = 50.0f + radius * (75.0f * sine);
    else if (sine < 0.0f)
        point->position.x = -50.0f + radius * (-75.0f * -sine);
    else
        point->position.x = 0.0f;

    if (cosine > 0.0f)
        point->position.y = 50.0f + radius * (25.0f * cosine);
    else if (cosine < 0.0f)
        point->position.y = -50.0f + radius * (-50.0f * -cosine);
    else
        point->position.y = 0.0f;

    point->previous.x = point->position.x;
    point->previous.y = point->position.y;
    for (s32 i = 0; i < 3; i++)
    {
        point->history[i].x = point->position.x;
        point->history[i].y = point->position.y;
    }
    point->historyIndex = 0;
    point->unknown_0x30.x = 0.0f;
    point->unknown_0x30.y = 0.0f;
}

// NOT_DECOMPILED fn_800208F0

s32 fn_80020B4C(Vec2 * a, Vec2 * b, Vec2 * c, Vec2 * d, Vec2 * out)
{
    Vec2 minAB, maxAB, minCD, maxCD;
    if (a->x <= b->x)
    {
        minAB.x = a->x;
        maxAB.x = b->x;
    }
    else
    {
        minAB.x = b->x;
        maxAB.x = a->x;
    }
    if (a->y <= b->y)
    {
        minAB.y = a->y;
        maxAB.y = b->y;
    }
    else
    {
        minAB.y = b->y;
        maxAB.y = a->y;
    }
    if (c->x <= d->x)
    {
        minCD.x = c->x;
        maxCD.x = d->x;
    }
    else
    {
        minCD.x = d->x;
        maxCD.x = c->x;
    }
    if (c->y <= d->y)
    {
        minCD.y = c->y;
        maxCD.y = d->y;
    }
    else
    {
        minCD.y = d->y;
        maxCD.y = c->y;
    }

    enum { SLOPED, VERTICAL, HORIZONTAL };
    s32 typeAB, typeCD;
    if (b->y == a->y)
        typeAB = HORIZONTAL;
    else if (b->x == a->x)
        typeAB = VERTICAL;
    else
        typeAB = SLOPED;
    if (d->y == c->y)
        typeCD = HORIZONTAL;
    else if (d->x == c->x)
        typeCD = VERTICAL;
    else
        typeCD = SLOPED;

    // Solve along the larger component of each segment. US0 substitutes
    // a small denominator when the two slopes coincide.
    f32 x, y, m, n, den;
    if (typeAB == SLOPED && typeCD == SLOPED)
    {
        f32 dx1 = b->x - a->x;
        f32 dy1 = b->y - a->y;
        f32 dx2 = d->x - c->x;
        f32 dy2 = d->y - c->y;
        if (fabsf(dx1) > fabsf(dy1))
        {
            m = dy1 / dx1;
            if (fabsf(dx2) > fabsf(dy2))
            {
                n = dy2 / dx2;
                if (m != n)
                    den = m - n;
                else
                    den = 0.000001f;
                x = ((c->y - a->y) + (m * a->x - n * c->x)) / den;
                y = m * (x - a->x) + a->y;
            }
            else
            {
                n = dx2 / dy2;
                if (1.0f != m * n)
                    den = 1.0f - m * n;
                else
                    den = 0.000001f;
                x = (n * ((-m * a->x + a->y) - c->y) + c->x) / den;
                y = m * (x - a->x) + a->y;
            }
        }
        else
        {
            m = dx1 / dy1;
            if (fabsf(dx2) > fabsf(dy2))
            {
                n = dy2 / dx2;
                if (1.0f != m * n)
                    den = 1.0f - m * n;
                else
                    den = 0.000001f;
                y = (n * ((-m * a->y + a->x) - c->x) + c->y) / den;
                x = m * (y - a->y) + a->x;
            }
            else
            {
                n = dx2 / dy2;
                if (m != n)
                    den = m - n;
                else
                    den = 0.000001f;
                y = ((c->x - a->x) + (m * a->y - n * c->y)) / den;
                x = m * (y - a->y) + a->x;
            }
        }
        out->x = x;
        out->y = y;
        if (x < minAB.x || x > maxAB.x || y < minAB.y || y > maxAB.y)
            return 0;
        if (x < minCD.x || x > maxCD.x || y < minCD.y || y > maxCD.y)
            return 0;
        return 1;
    }
    if (typeAB == SLOPED && typeCD == VERTICAL)
    {
        m = (b->y - a->y) / (b->x - a->x);
        x = c->x;
        y = m * (x - a->x) + a->y;
        out->x = x;
        out->y = y;
        if (x < minAB.x || x > maxAB.x || y < minCD.y || y > maxCD.y)
            return 0;
        return 1;
    }
    if (typeAB == VERTICAL && typeCD == SLOPED)
    {
        m = (d->y - c->y) / (d->x - c->x);
        x = a->x;
        y = m * (x - c->x) + c->y;
        out->x = x;
        out->y = y;
        if (x < minCD.x || x > maxCD.x || y < minAB.y || y > maxAB.y)
            return 0;
        return 1;
    }
    if (typeAB == SLOPED && typeCD == HORIZONTAL)
    {
        m = (b->y - a->y) / (b->x - a->x);
        y = c->y;
        x = (m * a->x + (y - a->y)) / m;
        out->y = y;
        out->x = x;
        if (x < minCD.x || x > maxCD.x || y < minAB.y || y > maxAB.y)
            return 0;
        return 1;
    }
    if (typeAB == HORIZONTAL && typeCD == SLOPED)
    {
        m = (d->y - c->y) / (d->x - c->x);
        y = a->y;
        x = (m * c->x + (y - c->y)) / m;
        out->y = y;
        out->x = x;
        if (x < minAB.x || x > maxAB.x || y < minCD.y || y > maxCD.y)
            return 0;
        return 1;
    }
    if (typeAB == VERTICAL && typeCD == VERTICAL)
    {
        if (a->x == c->x)
        {
            *out = *c;
            if (a->y >= minCD.y && a->y <= maxCD.y)
                return 1;
            if (b->y >= minCD.y && b->y <= maxCD.y)
                return 1;
        }
        return 0;
    }
    if (typeAB == VERTICAL && typeCD == HORIZONTAL)
    {
        out->x = a->x;
        out->y = c->y;
        if (a->x >= minCD.x && a->x <= maxCD.x && c->y >= minAB.y && c->y <= maxAB.y)
            return 1;
        return 0;
    }
    if (typeAB == HORIZONTAL && typeCD == VERTICAL)
    {
        out->x = c->x;
        out->y = a->y;
        if (c->x >= minAB.x && c->x <= maxAB.x && a->y >= minCD.y && a->y <= maxCD.y)
            return 1;
        return 0;
    }
    if (typeAB == HORIZONTAL && typeCD == HORIZONTAL)
    {
        if (a->y == c->y)
        {
            *out = *c;
            if (a->x >= minCD.x && a->x <= maxCD.x)
                return 1;
            if (b->x >= minCD.x && b->x <= maxCD.x)
                return 1;
        }
        return 0;
    }
    return 0;
}

s32 fn_80021290(Vec2 * a, Vec2 * b, Vec2 * c, Vec2 * d, Vec2 * out)
{
    Vec2 start, end;
    if (b->x != a->x)
    {
        f32 slope = (b->y - a->y) / (b->x - a->x);
        if (a->x >= b->x)
        {
            start.x = a->x + 1000.0f;
            start.y = a->y + 1000.0f * slope;
            end.x = b->x - 1000.0f;
            end.y = b->y - 1000.0f * slope;
        }
        else
        {
            start.x = a->x - 1000.0f;
            start.y = a->y - 1000.0f * slope;
            end.x = b->x + 1000.0f;
            end.y = b->y + 1000.0f * slope;
        }
    }
    else if (a->y >= b->y)
    {
        start.x = a->x;
        start.y = 1000.0f;
        end.x = b->x;
        end.y = -1000.0f;
    }
    else
    {
        start.x = a->x;
        start.y = -1000.0f;
        end.x = b->x;
        end.y = 1000.0f;
    }
    return fn_80020B4C(&start, &end, c, d, out);
}

s32 fn_800213A0(Vec2 * a, Vec2 * b, Vec2 * c, Vec2 * d, Vec2 * out)
{
    if (a->x == c->x && a->y == c->y)
    {
        *out = *a;
        return 1;
    }
    if (a->x == d->x && a->y == d->y)
    {
        *out = *a;
        return 1;
    }
    // US0 compares b.x to both coordinates here and below, then copies the whole point.
    if (b->x == c->x && b->x == c->y)
    {
        *out = *b;
        return 1;
    }
    if (b->x == d->x && b->x == d->y)
    {
        *out = *b;
        return 1;
    }
    return fn_80021290(a, b, c, d, out);
}

// NOT_DECOMPILED fn_80021480

// Both the three-point case and the no-split fallback consume the input polygon.
static inline void addTriangle(ScissorWork * work, Vec2 * points)
{
    Vec2 * triangle = work->triangles[work->triangleCount];
    triangle[0] = points[0];
    triangle[1] = points[1];
    triangle[2] = points[2];
    work->triangleCount++;
    __memFree(HEAP_MAP, points);
}

void fn_80021940(ScissorWork * work, Vec2 * points, s32 count)
{
    Vec2 * newPoints1;
    Vec2 * newPoints2;
    s32 numNewPt1, numNewPt2;

    if (count == 3)
    {
        addTriangle(work, points);
        return;
    }

    for (s32 i = 0; i < count; i++)
    {
        for (s32 j = 2; j < count - 1; j++)
        {
            if (fn_80021480(&points[i], &points[(i + j) % count], points, count))
            {
                numNewPt1 = j + 1;
                newPoints1 = (Vec2 *) __memAlloc(HEAP_MAP, numNewPt1 * sizeof(Vec2));
                for (s32 k = 0; k < numNewPt1; k++)
                    newPoints1[k] = points[(i + k) % count];

                numNewPt2 = count - j + 1;
                newPoints2 = (Vec2 *) __memAlloc(HEAP_MAP, numNewPt2 * sizeof(Vec2));
                newPoints2[0] = points[i];
                for (s32 k = 0; k < numNewPt2 - 1; k++)
                    newPoints2[k + 1] = points[(i + j + k) % count];

                SPM_ASSERT_(1463, numNewPt1 > 2, "頂点が２個以下になってしまってます");
                SPM_ASSERT_(1464, numNewPt2 > 2, "頂点が２個以下になってしまってます");
                __memFree(HEAP_MAP, points);
                fn_80021940(work, newPoints1, numNewPt1);
                fn_80021940(work, newPoints2, numNewPt2);
                return;
            }
        }
    }
    addTriangle(work, points);
}

// Close the path at the first earlier segment crossed by the newest segment.
s32 fn_80021F0C(ScissorWork * work)
{
    Vec2 * points = work->points;
    if (work->pointCount > 3)
    {
        for (s32 i = 0; i < work->pointCount - 3; i++)
        {
            Vec2 crossing;
            if (fn_80020B4C(&points[i], &points[i + 1], &points[work->pointCount - 2],
                            &points[work->pointCount - 1], &crossing))
            {
                Vec2 * last = &points[work->pointCount - 1];
                *last = crossing;
                points[i] = *last;
                for (s32 j = 0; j < i; j++)
                    points[j] = points[i];
                return 1;
            }
        }
    }
    return 0;
}

static inline void projectSample(Vec3 world, Vec3 * screen)
{
    marioGetScreenPos(&world, &screen->x, &screen->y, &screen->z);
    screen->x -= 304.0f;
    screen->y = 240.0f - screen->y;
}

s32 fn_80022108(ScissorWork * work)
{
    Vec3 position;
    position.x = work->target.position.x;
    position.y = work->target.position.y;
    position.z = work->target.position.z;
    f32 width = work->target.width;
    f32 height = work->target.height;
    s32 hits = 0;
    for (s32 i = 0; i < 10; i++)
    {
        for (s32 j = 0; j < 10; j++)
        {
            Vec3 sample;
            sample.x = position.x - 0.5f * width + width * i / 9.0f;
            sample.y = position.y + height * j / 9.0f;
            sample.z = position.z;
            Vec3 screen;
            projectSample(sample, &screen);
            if (fn_80022318(work, &screen))
                hits++;
        }
    }
    return hits / 100.0f > 0.8f;
}

// NOT_DECOMPILED fn_80022318

}
