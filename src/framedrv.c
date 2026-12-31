#include <common.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <spm/imgdrv.h>
#include <spm/offscreendrv.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <spm/icondrv.h>
#include <spm/framedrv.h>

extern "C" {

void fn_8006A294(s32 cameraId, void * param);
void fn_80077004(ImgEntry * img, s32 index);
f32 fn_80069930(Vec3 position);
void fn_8006AC84(const char * name, const char * groupName, Vec3 * posOut);

// These two effects scale the frame opacity during transitions.
BOOL fn_80180ACC();
f32 fn_80180BFC();
BOOL fn_80181D88();
f32 fn_80181EB4();
double tan(double angle);
void fn_80067B7C(FrameEntry * frame);
void fn_800679F4();
void fn_80067A0C();
void fn_80067F8C(FrameEntry * frame);
void fn_800681C0(s32 value);
FrameEntry * fn_80068A6C(const char * name, f32 x, f32 y, f32 width, f32 height);
void fn_80068D1C(const char * name, f32 x, f32 y, f32 width, f32 height);
void fn_80068F38(const char * name, f32 x, f32 y);
s32 fn_80069474(const char * name);
bool fn_80069554(const char * name);
s32 fn_800696D4(const char * name);
void fn_8006A098(s32 cameraId, void * param);

static FrameWork work;
static FrameWork * frameWork = &work;

typedef void (FrameOffscreenCallback)(const char * offscreenName, bool enable);

#define FRAME_NAME_LENGTH 16

void frameInit()
{
    memset(frameWork, 0, sizeof(FrameWork));
    frameWork->num = 64;
    frameWork->entries = (FrameEntry *) __memAlloc(HEAP_MAIN, frameWork->num * sizeof(FrameEntry));
}

void fn_800679F4()
{
    memset(frameWork->entries, 0, frameWork->num * sizeof(FrameEntry));
}

void fn_80067A0C()
{
    s32 i;
    FrameEntry * entry = frameWork->entries;
    for (i = 0; i < frameWork->num; i++, entry++)
    {
        if (entry->flags & FRAME_ACTIVE)
        {
            switch (entry->type)
            {
                case FRAME_TYPE_OFFSCREEN:
                    fn_80067B7C(entry);
                    break;
                case FRAME_TYPE_WIRE:
                    if (entry->wireColor.a != 255)
                        dispEntry(entry->wireCamId, 10, dispCalcZ(&entry->wireWorldPos),
                                  fn_8006A294, entry);
                    else
                        dispEntry(entry->wireCamId, 4, dispCalcZ(&entry->wireWorldPos),
                                  fn_8006A294, entry);
                    break;
                case FRAME_TYPE_LINE:
                    fn_80067F8C(entry);
                    break;
                case FRAME_TYPE_EVT:
                    // With flag 0x20 the frame blinks.
                    if (gp->frameCounter % 16 < 10 || !(entry->flags & FRAME_FLAG_0x20))
                    {
                        if (camCheck3d(CAM_ID_3D))
                            dispEntry(CAM_ID_3D, 7, dispCalcZ(&entry->evtWorldPos),
                                      (DispCallback *) frameDisp, entry);
                        else
                            dispEntry(CAM_ID_10, 7, dispCalcZ(&entry->evtWorldPos),
                                      (DispCallback *) frameDisp, entry);
                    }
                    break;
            }
        }
    }
}

void frameOffscreenSetImgAnim(const char * instanceName, const char * imgAnimDef)
{
    FrameEntry * fp = frameNameToPtr(instanceName);
    ImgEntry * img = fn_80076F54(fp->instanceName, 0);
    SPM_ASSERT_(713, fp->type == FRAME_TYPE_OFFSCREEN, "フレームのタイプが違います")
    strcpy(fp->animDef, imgAnimDef);
    img->paperAnimName = fp->animDef;
    img->paperStartTime = animTimeGetTime(0);
    img->flags &= ~2;
}

// NOT_DECOMPILED fn_80067B7C

void fn_80067F8C(FrameEntry * frame)
{
    s32 duration = 30;
    duration = (s32) (duration / frame->drawSpeed);
    switch (frame->drawState)
    {
        case 0:
            if (frame->drawIntplProgress < duration)
            {
                frame->drawIntplProgress++;
                frame->size.x = intplGetValue(11, 0.0f, frame->destSize.x,
                                              frame->drawIntplProgress, duration);
                frame->size.y = intplGetValue(11, 0.0f, frame->destSize.y,
                                              frame->drawIntplProgress, duration);
            }
            else
                frame->flags |= FRAME_LINE_DRAW_FINISHED;
            break;
        case 1:
            break;
        case 10:
            if (frame->drawIntplProgress < duration)
            {
                frame->drawIntplProgress++;
                frame->size.x = intplGetValue(11, frame->destSize.x, 0.0f,
                                              frame->drawIntplProgress, duration);
                frame->size.y = intplGetValue(11, frame->destSize.y, 0.0f,
                                              frame->drawIntplProgress, duration);
                frame->screenPos.x =
                    frame->destScreenPos.x + (frame->destSize.x - frame->size.x);
                frame->screenPos.y =
                    frame->destScreenPos.y - (frame->destSize.y - frame->size.y);
            }
            else
                frame->flags |= FRAME_LINE_DRAW_FINISHED;
            break;
    }

    if (gp->frameCounter % 16 < 10 || !(frame->flags & FRAME_FLAG_0x20))
        dispEntry(CAM_ID_2D, 4, 1000.0f, (DispCallback *) frameDisp, frame);
}

FrameEntry * frameNameToPtr(const char * instanceName)
{
    s32 count;
    FrameWork * local = frameWork;
    s32 i;
    FrameEntry * entry = local->entries;
    count = local->num;
    for (i = 0; i < count; i++, entry++)
    {
        if ((entry->flags & FRAME_ACTIVE) && strcmp(instanceName, entry->instanceName) == 0)
            break;
    }
    if (i < local->num)
        return entry;
    return NULL;
}

void fn_800681C0(s32 value)
{
    AnimWork * anim = animGetPtr();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_OR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_LEQUAL, false);
    anim->unknown_0xe0 = value;
}

// All frame types share one table. Names must be unique among active entries.
static inline FrameEntry * createFrame(const char * name, s32 type, s32 & i, s32 nameLine,
                                       s32 duplicateLine, s32 capacityLine)
{
    SPM_ASSERT_(nameLine, strlen(name) < FRAME_NAME_LENGTH, "名前が長すぎ [ %s ]", name)

    s32 num;
    FrameWork * wp = frameWork;
    FrameEntry * fp = wp->entries;
    num = wp->num;
    for (i = 0; i < num; i++, fp++)
    {
        if ((fp->flags & FRAME_ACTIVE) && strcmp(name, fp->instanceName) == 0)
            break;
    }
    SPM_ASSERT_(duplicateLine, i >= wp->num, "名前が重複しています [ %s ]", name)

    wp = frameWork;
    fp = wp->entries;
    num = wp->num;
    for (i = 0; i < num; i++, fp++)
    {
        if (!(fp->flags & FRAME_ACTIVE))
            break;
    }
    SPM_ASSERT_(capacityLine, i < wp->num, "登録できません")

    memset(fp, 0, sizeof(FrameEntry));
    strcpy(fp->instanceName, name);
    fp->flags |= FRAME_ACTIVE;
    fp->type = (u16) type;
    return fp;
}

FrameEntry * frameOffscreenEntry(const char * name, const char * animPoseName,
                                 const char * animDef, f32 x, f32 y, f32 width, f32 height)
{
    s32 i;
    FrameEntry * fp = createFrame(name, FRAME_TYPE_OFFSCREEN, i, 306, 313, 320);

    x -= (f32) fmod(x, 4.0);
    y -= (f32) fmod(y, 4.0);
    width -= (f32) fmod(width, 4.0);
    height -= (f32) fmod(height, 4.0);
    if (x < 0.0f)
        x = 0.0f;
    if (y < 0.0f)
        y = 0.0f;
    if (x + width > 608.0f)
        width = 608.0f - x;
    if (y + height > 480.0f)
        height = 480.0f - y;
    x -= 304.0f;
    y = 240.0f - y;

    fp->destScreenPos.x = x;
    fp->destScreenPos.y = y;
    fp->destSize.x = width;
    fp->destSize.y = height;
    fp->screenPos.x = x;
    fp->screenPos.y = y;
    fp->size.x = 0.0f;
    fp->size.y = 0.0f;
    fp->drawState = 0;
    fp->drawIntplProgress = 0;
    fp->color = (GXColor) {0, 0, 0, 255};
    fp->lineWidth = 10;
    fp->rotation.x = 0.0f;
    fp->rotation.y = 0.0f;
    fp->rotation.z = 0.0f;

    fp->animPoseId = animPaperPoseEntry(animPoseName, 0);
    fn_80076B74(fp->instanceName, 0);
    ImgEntry * img = fn_80076F54(fp->instanceName, 0);
    img->paperPoseId = animPaperPoseGetId(animPoseName, 0);
    img->paperStartTime = animTimeGetTime(0);
    img->z = (f32) i;
    img->flags |= 2;
    animPoseSetGXFunc(fp->animPoseId, fn_800681C0, NULL);
    animPoseSetLocalTimeRate(fp->animPoseId, 2.0f);
    animPoseSetMaterialFlagOn(fp->animPoseId, 0x60000000);
    fp->offscreenId = -1;
    strcpy(fp->animPoseName, animPoseName);
    strcpy(fp->animDef, animDef);
    fp->flags |= FRAME_CURSOR_DISP;
    fp->cursorAlpha = 255;
    return fp;
}

FrameEntry * frameWireEntry(const char * name, const char * animPoseName, const char * animDef,
                            Vec3 * position, f32 drawScale)
{
    s32 i;
    FrameEntry * fp = createFrame(name, FRAME_TYPE_WIRE, i, 412, 419, 426);

    fp->drawState = 0;
    fp->drawIntplProgress = 0;
    fp->color = (GXColor) {255, 255, 255, 255};
    fp->animPoseId = animPoseEntry(animPoseName, 0);
    animPoseWorldPositionEvalOn(fp->animPoseId);
    animPoseSetAnim(fp->animPoseId, animDef, true);

    AnimPose * pose = animPoseGetAnimPosePtr(fp->animPoseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    s32 count = pose->worldPositionCount;
    for (s32 j = 0; j < count; j++, positions++)
        *positions = (Vec3) {0.0f, 0.0f, 0.0f};

    // The parts of a wire are the groups A0, A1, ... then B0, B1, ... and so on.
    char groupName[32];
    fp->wireSubCount = 0;
    for (s32 j = 0; j < 26; j++)
    {
        sprintf(groupName, "%c0", j + 'A');
        if (animPoseGetGroupIdxSubname(fp->animPoseId, groupName) == -1)
            break;
        fp->wireSubCount++;
    }
    fp->wireSubs[0] =
        (FrameWireSub *) __memAlloc(HEAP_MAP, fp->wireSubCount * sizeof(FrameWireSub));
    memset(fp->wireSubs[0], 0, fp->wireSubCount * sizeof(FrameWireSub));
    for (s32 j = 0; j < fp->wireSubCount; j++)
    {
        FrameWireSub * sub = &fp->wireSubs[0][j];
        sub->flags = 0;
        sub->unknown_0x04 = 0.0f;
        sub->grpIndices = 0;
        sub->unknown_0x0c = 0;
        if (j == 0)
            sub->flags |= 1;
        for (s32 k = 0; k < 1000; k++)
        {
            sprintf(groupName, "%c%d", j + 'A', k);
            if (animPoseGetGroupIdxSubname(fp->animPoseId, groupName) == -1)
                break;
            sub->grpIndices++;
        }
        sub->grpIndexMap = __memAlloc(HEAP_MAP, sub->grpIndices * sizeof(s32));
    }

    fp->wireWorldPos = *position;
    fp->wireDrawScale = drawScale;
    fp->wireLineWidth = 6;
    fp->wireColor = (GXColor) {0, 0, 0, 255};
    fp->drawSpeed = 1.0f;
    fp->wireDrawRotation.x = 0.0f;
    fp->wireDrawRotation.y = 0.0f;
    fp->wireDrawRotation.z = 0.0f;
    fp->wireCamId = CAM_ID_3D;
    strcpy(fp->animPoseName, animPoseName);
    strcpy(fp->animDef, animDef);
    return fp;
}

FrameEntry * fn_80068A6C(const char * name, f32 x, f32 y, f32 width, f32 height)
{
    s32 i;
    FrameEntry * fp = createFrame(name, FRAME_TYPE_LINE, i, 516, 523, 530);

    if (x < 0.0f)
        x = 0.0f;
    if (y < 0.0f)
        y = 0.0f;
    if (x + width > 608.0f)
        width = 608.0f - x;
    if (y + height > 480.0f)
        height = 480.0f - y;
    fp->lineScissorScreenPos.x = (s32) (u32) x;
    fp->lineScissorScreenPos.y = (s32) (u32) y;
    fp->lineScissorDestSize.x = (s32) (u32) width;
    fp->lineScissorDestSize.y = (s32) (u32) height;
    x -= 304.0f;
    y = 240.0f - y;

    fp->destScreenPos.x = x;
    fp->destScreenPos.y = y;
    fp->destSize.x = width;
    fp->destSize.y = height;
    fp->screenPos.x = x;
    fp->screenPos.y = y;
    fp->size.x = 0.0f;
    fp->size.y = 0.0f;
    fp->drawState = 0;
    fp->drawIntplProgress = 0;
    fp->color = (GXColor) {0, 0, 0, 255};
    fp->lineWidth = 10;
    fp->rotation.x = 0.0f;
    fp->rotation.y = 0.0f;
    fp->rotation.z = 0.0f;
    fp->drawSpeed = 1.0f;
    return fp;
}

void fn_80068D1C(const char * name, f32 x, f32 y, f32 width, f32 height)
{
    fn_80068A6C(name, x, y, width, height)->flags |= FRAME_LINE_THOREAU_GRAB;
}

void frameEvtEntry(const char * name, Vec3 * position, f32 width, f32 height)
{
    s32 i;
    FrameEntry * fp = createFrame(name, FRAME_TYPE_EVT, i, 604, 611, 618);

    fp->evtWorldPos = *position;
    fp->size.x = width;
    fp->size.y = height;
    fp->color = (GXColor) {0, 0, 0, 255};
    fp->lineWidth = 10;
    fp->rotation.x = 0.0f;
    fp->rotation.y = 0.0f;
    fp->rotation.z = 0.0f;
}

void fn_80068F38(const char * name, f32 x, f32 y)
{
    FrameEntry * fp = frameNameToPtr(name);
    SPM_ASSERT_(647, fp->type == FRAME_TYPE_OFFSCREEN, "フレームのタイプが違います")

    if (x < 0.0f)
        x = 0.0f;
    if (y < 0.0f)
        y = 0.0f;
    if (x + fp->size.x > 608.0f)
        x = 608.0f - fp->size.x;
    if (y + fp->size.y > 480.0f)
        y = 480.0f - fp->size.y;
    x -= 304.0f;
    y = 240.0f - y;
    if (!(fp->flags & FRAME_OFFSCREEN_DRAW))
    {
        ImgEntry * img = fn_80076F54(fp->instanceName, 0);
        img->x = x - fp->destScreenPos.x;
        img->y = fp->destScreenPos.y - y;
    }
    fp->screenPos.x = x;
    fp->screenPos.y = y;
}

void frameBindOffscreenEntry(const char * instanceName, const char * offsInstanceName)
{
    FrameEntry * fp = frameNameToPtr(instanceName);
    SPM_ASSERT_(683, fp->type == FRAME_TYPE_OFFSCREEN, "フレームのタイプが違います")
    strcpy(fp->offscreenName, offsInstanceName);
    fp->offscreenId = offscreenNameToId(offsInstanceName);
}

void frameOffscreenSetCallback(const char * instanceName, void * callback)
{
    FrameEntry * fp = frameNameToPtr(instanceName);
    SPM_ASSERT_(698, fp->type == FRAME_TYPE_OFFSCREEN, "フレームのタイプが違います")
    fp->offscreenCb = callback;
}

// NOT_DECOMPILED fn_80069308

s32 fn_80069474(const char * name)
{
    FrameEntry * fp = frameNameToPtr(name);
    ImgEntry * img = fn_80076F54(fp->instanceName, 0);
    SPM_ASSERT_(750, fp->type == FRAME_TYPE_OFFSCREEN, "フレームのタイプが違います")
    if (img->paperLoops >= 1.0f)
        return true;
    return false;
}

bool fn_80069554(const char * name)
{
    FrameEntry * fp = frameNameToPtr(name);
    SPM_ASSERT_(764, fp->type == FRAME_TYPE_OFFSCREEN, "フレームのタイプが違います")
    if (!(fp->flags & FRAME_OFFSCREEN_DRAW))
        return false;
    return (fp->flags & FRAME_OFFSCREEN_DRAW_FINISHED) != 0;
}

bool frameWireCheckDrawFinished(const char * instanceName)
{
    FrameEntry * fp = frameNameToPtr(instanceName);
    SPM_ASSERT_(783, fp->type == FRAME_TYPE_WIRE, "フレームのタイプが違います")
    if (fp->flags & FRAME_WIRE_DRAW_FINISHED)
        return true;
    return false;
}

s32 fn_800696D4(const char * name)
{
    FrameEntry * fp = frameNameToPtr(name);
    SPM_ASSERT_(798, fp->type == FRAME_TYPE_LINE, "フレームのタイプが違います")
    if (fp->flags & FRAME_LINE_DRAW_FINISHED)
        return true;
    return false;
}

void frameDeleteEntry(const char * instanceName)
{
    s32 i;
    FrameEntry * fp = frameNameToPtr(instanceName);
    if (fp->type == FRAME_TYPE_OFFSCREEN)
    {
        ImgEntry * img = fn_80076F54(fp->instanceName, 0);
        fn_80077070(img, 0);
        animPaperPoseRelease(fp->animPoseId);
        fp->flags &= ~FRAME_ACTIVE;
        if (!(fp->flags & FRAME_OFFSCREEN_FUNC_RUNNING) && fn_80035100(fp->offscreenName) &&
            fp->offscreenCb != NULL)
            ((FrameOffscreenCallback *) fp->offscreenCb)(fp->offscreenName, false);
    }
    else if (fp->type == FRAME_TYPE_WIRE)
    {
        animPoseRelease(fp->animPoseId);
        for (i = 0; i < fp->wireSubCount; i++)
            __memFree(HEAP_MAP, fp->wireSubs[0][i].grpIndexMap);
        __memFree(HEAP_MAP, fp->wireSubs[0]);
        fp->flags &= ~FRAME_ACTIVE;
    }
    else if (fp->type == FRAME_TYPE_LINE)
        fp->flags &= ~FRAME_ACTIVE;
    else if (fp->type == FRAME_TYPE_EVT)
        fp->flags &= ~FRAME_ACTIVE;
    else
        SPM_ASSERT_(861, 0, "おかしい [ %s ]", instanceName)
}

// NOT_DECOMPILED fn_80069930

void frameDisp(CameraId camId, FrameEntry * frame)
{
    CamEntry * cam = camGetPtr(camId);
    f32 x = frame->screenPos.x;
    f32 y = frame->screenPos.y;
    f32 width = frame->size.x;
    f32 height = frame->size.y;
    f32 destWidth = frame->destSize.x;
    f32 destHeight = frame->destSize.y;
    if (frame->type != FRAME_TYPE_EVT && (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9))
    {
        x *= 4.0f / 3.0f;
        width *= 4.0f / 3.0f;
        destWidth *= 4.0f / 3.0f;
    }

    Mtx34 mtx, scale, rotation;
    if (frame->type == FRAME_TYPE_EVT)
        PSMTXTrans(mtx, frame->evtWorldPos.x, frame->evtWorldPos.y, frame->evtWorldPos.z);
    else if (!(frame->flags & FRAME_LINE_THOREAU_GRAB))
        PSMTXTrans(mtx, x + width / 2.0f, y - height / 2.0f, 0.0f);
    else
        PSMTXTrans(mtx, x + destWidth / 2.0f, y - destHeight / 2.0f, 0.0f);
    PSMTXRotRad(DEG_TO_RAD(frame->rotation.x), rotation, 'x');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(frame->rotation.y), rotation, 'y');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(frame->rotation.z), rotation, 'z');
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(scale, width, height, 1.0f);
    PSMTXConcat(mtx, scale, mtx);

    if (camId == CAM_ID_10)
    {
        // Look straight at the frame from the distance that shows the full height.
        CamEntry * cam3d = camGetPtr(CAM_ID_3D);
        f32 viewHeight = fabsf(cam3d->top - cam3d->bottom);
        if (viewHeight < 1.0f)
            viewHeight = 1.0f;
        Mtx34 view;
        Vec3 target;
        target = cam3d->target;
        target.z = frame->evtWorldPos.z;
        Vec3 eye;
        eye = target;
        eye.z += viewHeight / 2.0f / (f32) tan(DEG_TO_RAD(12.5f));
        Vec3 up;
        up = (Vec3) {0.0f, 1.0f, 0.0f};
        C_MTXLookAt(view, &eye, &up, &target);
        PSMTXConcat(view, mtx, mtx);
    }
    else
        PSMTXConcat(cam->viewMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    if (camId == CAM_ID_2D)
    {
        GXSetZMode(false, GX_ALWAYS, false);
        GXSetZCompLoc(true);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
    }
    else if (camId == CAM_ID_10)
        GXSetZScaleOffset(fn_80069930(frame->evtWorldPos), 0.0f);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    // These maps need white lines.
    GXColor colour = frame->color;
    const char * map = gp->mapName;
    if ((strncmp(map, "ls", 2) == 0 && strcmp(map, "ls4_12") != 0) || strcmp(map, "sp4_17") == 0)
    {
        colour.r = colour.g = colour.b = 255;
    }

    if ((fn_80180ACC() || fn_80181D88()) && (camId == CAM_ID_10 || camId == CAM_ID_2D))
    {
        if (fn_80180ACC())
            colour.a = (u8) (colour.a * (1.0f - fn_80180BFC()));
        if (fn_80181D88())
            colour.a = (u8) (colour.a * (1.0f - fn_80181EB4()));
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
        GXSetZMode(false, GX_ALWAYS, false);
    }

    GXSetLineWidth((u8) frame->lineWidth, 0);
    GXSetChanMatColor(GX_COLOR0A0, colour);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXEnd();
    GXSetZScaleOffset(1.0f, 0.0f);
}

void fn_8006A098(s32 cameraId, void * param)
{
    FrameEntry * frame = (FrameEntry *) param;
    camGetPtr(cameraId);
    if (frame->flags & FRAME_CURSOR_DISP)
    {
        f32 x = frame->screenPos.x;
        f32 y = frame->screenPos.y;
        f32 width = frame->size.x;
        f32 height = frame->size.y;
        if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        {
            x *= 4.0f / 3.0f;
            width *= 4.0f / 3.0f;
        }

        Mtx34 trans, scale, rotation;
        PSMTXTrans(trans, 3.0f + (x + (20.0f + width)), y - (20.0f + height) - 5.0f, 0.0f);
        PSMTXScale(scale, 0.5f, 0.5f, 1.0f);
        PSMTXRotRad(PI / 4.0f, rotation, 'z');
        PSMTXConcat(trans, scale, trans);
        PSMTXConcat(trans, rotation, trans);
        iconDispGxCol(trans, 16, 312, (GXColor) {0, 0, 0, (u8) (frame->cursorAlpha / 3)});

        PSMTXTrans(trans, x + (20.0f + width), y - (20.0f + height), 0.0f);
        PSMTXScale(scale, 0.5f, 0.5f, 1.0f);
        PSMTXRotRad(PI / 4.0f, rotation, 'z');
        PSMTXConcat(trans, scale, trans);
        PSMTXConcat(trans, rotation, trans);
        iconDispGxCol(trans, 16, 312, (GXColor) {255, 255, 255, (u8) frame->cursorAlpha});
    }
}

// NOT_DECOMPILED fn_8006A294
// The caller must supply a group suffix present in this wire model.
void fn_8006AC84(const char * name, const char * groupName, Vec3 * posOut)
{
    FrameEntry * fp = frameNameToPtr(name);
    SPM_ASSERT_(1404, fp, "ありません %s", name)
    SPM_ASSERT_(1405, fp->type == FRAME_TYPE_WIRE, "タイプが違います %s", name)

    AnimPose * pose = animPoseGetAnimPosePtr(fp->animPoseId);
    Vec3 * positions = (Vec3 *) pose->worldPositions->data;
    s32 index = animPoseGetGroupIdxSubname(fp->animPoseId, groupName);
    *posOut = positions[index];
    posOut->y += 2000.0f;
}

}
