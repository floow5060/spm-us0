#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/dispdrv.h>
#include <spm/filemgr.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <spm/camdrv.h>

extern "C" {

void fn_80057DD0(s32 id, f32 x, f32 y, f32 z);

extern s32 lbl_8056D7D8;
double tan(double angle);
void fn_8005ADDC();
struct RoadFile;
void fn_8004F60C(RoadFile * file);
bool fn_8003F5A4();
s32 fn_800E1208();
u8 SCGetAspectRatio();
GXRenderModeObj * fn_801A8898();

typedef struct
{
/* 0x0 */ const char * name;
/* 0x4 */ f32 height; // in units of 10
} CamMapHeight;
SIZE_ASSERT(CamMapHeight, 0x8)

extern CamMapHeight lbl_803C87A8[14];
extern f32 lbl_8056CF9C;
extern f32 lbl_8056CFA0;

void fn_80056830(CamEntry * cam);
f32 fn_80058270(s32 id);

extern Vec3 lbl_803C8750;
extern Vec3 lbl_803C875C;
extern Vec3 lbl_804C85BC;
CamEntry * fn_80054AE8(f32 fovY, f32 aspect, f32 near, f32 far, f32 viewportNear,
                       f32 viewportFar, s32 cam_no, CamDispFunc * callback);
CamEntry * fn_80054D48(f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far, s32 cam_no,
                       CamDispFunc * callback);
void fn_80053088();
void fn_80054688();
void fn_80129380();
void fn_800546EC();
void fn_80054FE0(s32 id, s32 part, s32 count);
bool fn_80055724(const char * mapName);
s32 fn_80055A38();
BOOL fn_80055A40(HitCheckQuery * query, HitObj * hitObj);
BOOL fn_80055A9C(HitCheckQuery * query, HitObj * hitObj);
f32 fn_80055AF8(HitObj * hit_p);
void fn_80057B98(CamEntry * cp);
void fn_80057BB0(CamEntry * cp);
void fn_80057BC8(CamEntry * cp);
void fn_80057C88(s32 id, Vec3 pos, Vec3 target, s32 duration, s32 destCamId);
void fn_80057D34(s32 id, s32 duration, s32 destCamId);
bool fn_80057DAC(s32 id);
void fn_80058010(s32 destId, s32 srcId);
void fn_800582EC(s32 id, s32 param);
BOOL fn_80058584(s32 id);
void fn_800585B0(f32 value1, f32 value2, f32 value3, s32 id, Vec3 * position);
void fn_80058688(f32 x, f32 y, f32 z, s32 id, u32 duration);
s32 fn_800586E8(s32 id);
s32 fn_80058704();
void fn_80058728(f32 value);
bool fn_8005873C();
void fn_80058744(s32 cameraId, void * param);
void fn_800550F0();
void fn_800589FC();

typedef struct
{
/* 0x00 */ s32 unknown_0x0;
/* 0x04 */ s32 unknown_0x4;
/* 0x08 */ s32 unknown_0x8; // -1 after the setup
/* 0x0C */ s32 unknown_0xc;
/* 0x10 */ u8 unknown_0x10[0x34 - 0x10];
/* 0x34 */ s32 unknown_0x34;
} CamWork;
extern CamWork * lbl_8056CF98;

typedef struct
{
/* 0x00 */ GXProjectionType projectionType;
/* 0x04 */ f32 height;
/* 0x08 */ f32 distance;
/* 0x0C */ f32 angle;
/* 0x10 */ f32 fovY;
/* 0x14 */ f32 aspect;
/* 0x18 */ f32 near;
/* 0x1C */ f32 far;
} CamProfile;
SIZE_ASSERT(CamProfile, 0x20)

extern CamProfile lbl_803C8768[2];

static inline void setInitialCameraPosition(s32 id, f32 distance)
{
    Vec3 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = distance;
    camPtrTbl[id]->pos = pos;
}

void fn_800546EC()
{
    camPtrTbl[CAM_ID_0] =
        fn_80054D48(240.0f, -240.0f, -304.0f, 304.0f, 1.0f, 32768.0f, CAM_ID_0, NULL);
    camPtrTbl[CAM_ID_1] =
        fn_80054D48(0.0f, 480.0f, 0.0f, 608.0f, 1.0f, 32768.0f, CAM_ID_1, NULL);
    camPtrTbl[CAM_ID_2] =
        fn_80054D48(0.0f, 480.0f, 0.0f, 608.0f, 1.0f, 32768.0f, CAM_ID_2, NULL);
    camPtrTbl[CAM_ID_3] =
        fn_80054D48(-240.0f, 240.0f, -304.0f, 304.0f, 1.0f, 32768.0f, CAM_ID_3, NULL);

    // Set the viewing distance from the vertical field of view and half-height.
    camPtrTbl[CAM_ID_4] = fn_80054AE8(50.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.9f, 1.0f,
                                      CAM_ID_4, NULL);
    setInitialCameraPosition(CAM_ID_4, 240.0f / (f32) tan(DEG_TO_RAD(50.0f / 2.0f)));
    camPtrTbl[CAM_ID_3D] = fn_80054AE8(25.0f, 608.0f / 480.0f, 1.0f, 32768.0f, 0.2f, 1.0f,
                                       CAM_ID_3D, cam3dMain);
    camPtrTbl[CAM_ID_6] = fn_80054AE8(25.0f, 4.0f / 3.0f, 1.0f, 32768.0f, 0.2f, 1.0f,
                                      CAM_ID_6, fn_80057B98);
    setInitialCameraPosition(CAM_ID_6, 24.0f / (f32) tan(DEG_TO_RAD(25.0f / 2.0f)));
    camPtrTbl[CAM_ID_7] = fn_80054AE8(25.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.2f, 0.3f,
                                      CAM_ID_7, fn_80057BB0);
    camPtrTbl[CAM_ID_8] = fn_80054AE8(25.0f, 4.0f / 3.0f, 1.0f, 32768.0f, 0.2f, 1.0f,
                                      CAM_ID_8, fn_80057B98);
    setInitialCameraPosition(CAM_ID_8, 24.0f / (f32) tan(DEG_TO_RAD(25.0f / 2.0f)));
    camPtrTbl[CAM_ID_9] = fn_80054AE8(25.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.2f, 0.3f,
                                      CAM_ID_9, fn_80057BB0);
    camPtrTbl[CAM_ID_10] = fn_80054AE8(25.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.2f, 0.3f,
                                       CAM_ID_10, fn_80057BC8);
    setInitialCameraPosition(CAM_ID_10, 240.0f / (f32) tan(DEG_TO_RAD(25.0f / 2.0f)));
    camPtrTbl[CAM_ID_2D] = fn_80054AE8(50.0f, 608.0f / 480.0f, 100.0f, 10000.0f, 0.1f, 0.2f,
                                       CAM_ID_2D, NULL);
    setInitialCameraPosition(CAM_ID_2D, 240.0f / (f32) tan(DEG_TO_RAD(50.0f / 2.0f)));
    camPtrTbl[CAM_ID_12] = fn_80054AE8(25.0f, 4.0f / 3.0f, 1.0f, 32768.0f, 0.0f, 0.1f,
                                       CAM_ID_12, NULL);
    setInitialCameraPosition(CAM_ID_12, 24.0f / (f32) tan(DEG_TO_RAD(25.0f / 2.0f)));
    camPtrTbl[CAM_ID_DEBUG] =
        fn_80054D48(0.0f, 480.0f, 0.0f, 608.0f, 1.0f, 32768.0f, CAM_ID_DEBUG, NULL);
    camPtrTbl[CAM_ID_DEBUG_3D] = fn_80054AE8(25.0f, 608.0f / 480.0f, 1.0f, 32768.0f, 0.0f, 1.0f,
                                             CAM_ID_DEBUG_3D, NULL);

    lbl_8056CF98->unknown_0x0 = 0;
    lbl_8056CF98->unknown_0x4 = 0;
    lbl_8056CF98->unknown_0x8 = -1;
    lbl_8056CF98->unknown_0xc = 0;
}

CamEntry * fn_80054AE8(f32 fovY, f32 aspect, f32 near, f32 far, f32 viewportNear,
                       f32 viewportFar, s32 cam_no, CamDispFunc * callback)
{
    CamEntry * cp = (CamEntry *) __memAlloc(HEAP_MAIN, sizeof(CamEntry));
    memset(cp, 0, sizeof(CamEntry));
    if (SCGetAspectRatio() == 1 && callback != fn_80057B98)
    {
        aspect *= 4.0f / 3.0f;
        cp->flag |= CAMFLAG_16_9;
    }
    C_MTXPerspective(cp->projMtx, fovY, aspect, near, far);
    cp->projectionType = GX_PERSPECTIVE;
    cp->cam_no = cam_no;
    cp->pos = lbl_803C8750;
    cp->target = lbl_804C85BC;
    cp->up = lbl_803C875C;
    cp->near = near;
    cp->far = far;
    cp->targetAngle = 0.0f;
    cp->targetDistance = PSVECDistance(&cp->pos, &cp->target);
    cp->dispFunc = callback;
    cp->cameraMode = 0;
    cp->in3d = 0;
    cp->fovY = fovY;
    cp->aspect = aspect;
    cp->unknown_0x84 = 0.0f;
    cp->unknown_0x88 = cp->unknown_0x8c = cp->unknown_0x90 = 0.0f;
    PSMTXIdentity(cp->unknown_0x260);
    cp->scissor[0] = 0;
    cp->scissor[1] = 0;
    cp->scissor[2] = fn_801A8898()->fbWidth;
    cp->scissor[3] = fn_801A8898()->efbHeight;
    cp->viewport[0] = 0.0f;
    cp->viewport[1] = 0.0f;
    cp->viewport[2] = fn_801A8898()->fbWidth;
    cp->viewport[3] = fn_801A8898()->efbHeight;
    cp->viewport[4] = viewportNear;
    cp->viewport[5] = viewportFar;
    return cp;
}

CamEntry * fn_80054D48(f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far, s32 cam_no,
                       CamDispFunc * callback)
{
    CamEntry * cp = (CamEntry *) __memAlloc(HEAP_MAIN, sizeof(CamEntry));
    memset(cp, 0, sizeof(CamEntry));
    if (SCGetAspectRatio() == 1 && cam_no != CAM_ID_0 && cam_no != CAM_ID_1 &&
        cam_no != CAM_ID_DEBUG)
    {
        left *= 416.0f / 304.0f;
        right *= 416.0f / 304.0f;
        cp->flag |= CAMFLAG_16_9;
    }
    C_MTXOrtho(cp->projMtx, top, bottom, left, right, near, far);
    cp->projectionType = GX_ORTHOGRAPHIC;
    cp->cam_no = cam_no;
    cp->pos = lbl_803C8750;
    cp->target = lbl_804C85BC;
    cp->up = lbl_803C875C;
    cp->top = top;
    cp->bottom = bottom;
    cp->left = left;
    cp->right = right;
    cp->near = near;
    cp->far = far;
    cp->targetAngle = 0.0f;
    cp->targetDistance = PSVECDistance(&cp->pos, &cp->target);
    cp->dispFunc = callback;
    cp->cameraMode = 0;
    cp->unknown_0x84 = 0.0f;
    cp->unknown_0x88 = cp->unknown_0x8c = cp->unknown_0x90 = 0.0f;
    cp->aspect = fabsf((right - left) / (bottom - top));
    cp->fovY = 25.0f;
    PSMTXIdentity(cp->unknown_0x260);
    cp->scissor[0] = 0;
    cp->scissor[1] = 0;
    cp->scissor[2] = fn_801A8898()->fbWidth;
    cp->scissor[3] = fn_801A8898()->efbHeight;
    cp->viewport[0] = 0.0f;
    cp->viewport[1] = 0.0f;
    cp->viewport[2] = fn_801A8898()->fbWidth;
    cp->viewport[3] = fn_801A8898()->efbHeight;
    cp->viewport[4] = 0.0f;
    cp->viewport[5] = 1.0f;
    return cp;
}

void fn_80054FE0(s32 id, s32 part, s32 count)
{
    CamEntry * cp = camPtrTbl[id];
    cp->viewport[0] = 0.0f;
    cp->viewport[1] = (f32) part * (gp->framebufferHeight / (f32) count);
    cp->viewport[2] = gp->framebufferWidth;
    cp->viewport[3] = gp->framebufferHeight / (f32) count;
    cp->scissor[0] = 0;
    cp->scissor[1] = (u16) (part * (gp->framebufferHeight / count));
    cp->scissor[2] = gp->framebufferWidth;
    cp->scissor[3] = (u16) (gp->framebufferHeight / count);
    lbl_803C8768[0].aspect = lbl_803C8768[1].aspect = cp->viewport[2] / cp->viewport[3];
}

// Depth after a perspective projection, for a point at the given distance from the camera.
static inline f32 projectDepth(f32 distance, f32 far, f32 near)
{
    return (distance * near - near * far) / (far - near) / distance;
}

void fn_800550F0()
{
    lbl_8056CFA0 = projectDepth(lbl_8056CF9C, lbl_803C8768[1].far, lbl_803C8768[1].near);
    fn_800589FC();
    for (s32 i = 0; i < CAM_ID_MAX; i++)
    {
        CamEntry * cp = camPtrTbl[i];
        if (cp == NULL)
            continue;
        if (cp->dispFunc != NULL)
            cp->dispFunc(cp);
        C_MTXLookAt(cp->viewMtx, &cp->pos, &cp->up, &cp->target);

        Mtx34 rotation, translation;
        if (camPtrTbl[i]->in3d == 0)
            PSMTXRotRad(DEG_TO_RAD(cp->unknown_0x84), rotation, 'z');
        else
            PSMTXRotRad(DEG_TO_RAD(cp->unknown_0x84), rotation, 'x');
        PSMTXTrans(translation, cp->unknown_0x88, cp->unknown_0x8c, cp->unknown_0x90);

        if (cp->flag & 0x80000)
        {
            u64 now = (u64) gp->time;
            if (cp->shakeDuration > 0 &&
                OSTicksToMilliseconds((OSTime) (now - cp->unknown_0x290)) > cp->shakeDuration)
            {
                cp->flag &= ~0x80000;
                wpadRumbleOff(0);
            }
            else
            {
                // A stronger shake has longer pulses and shorter breaks, in milliseconds.
                f32 ratio = sqrtf(cp->shakeIntensityX * cp->shakeIntensityX +
                                  cp->shakeIntensityY * cp->shakeIntensityY +
                                  cp->shakeIntensityZ * cp->shakeIntensityZ) / 500.0f;
                s32 on = (s32) (13000.0f * ratio);
                s32 off = (s32) (50.0f * (1.0f - ratio));
                if ((s32) cp->unknown_0x2a8 != -1 && on != 0 && off != 0)
                {
                    bool toggle = false;
                    if (cp->unknown_0x2a8 == 0)
                    {
                        wpadRumbleOn(0);
                        if (OSTicksToMilliseconds((OSTime) (now - cp->unknown_0x2b0)) > on)
                            toggle = true;
                    }
                    else
                    {
                        wpadRumbleOff(0);
                        if (OSTicksToMilliseconds((OSTime) (now - cp->unknown_0x2b0)) > off)
                            toggle = true;
                    }
                    if (toggle)
                    {
                        cp->unknown_0x2a8 = 1 - cp->unknown_0x2a8;
                        cp->unknown_0x2b0 = (u64) gp->time;
                    }
                }

                // Two frames to one side, then two frames to the other
                if ((gp->frameCounter & 3) < 2)
                    PSMTXTrans(cp->unknown_0x260, cp->shakeIntensityX,
                               cp->shakeIntensityY, cp->shakeIntensityZ);
                else
                    PSMTXTrans(cp->unknown_0x260, -cp->shakeIntensityX,
                               -cp->shakeIntensityY, -cp->shakeIntensityZ);
                PSMTXConcat(cp->unknown_0x260, translation, translation);

                // Moving along z is not visible without perspective, so the size changes.
                if (cp->projectionType == GX_ORTHOGRAPHIC && cp->shakeIntensityZ > 0.0f)
                {
                    f32 top = cp->targetDistance * (f32) tan(DEG_TO_RAD(cp->fovY / 2.0f));
                    f32 wave = cosf((PI / 2.0f * gp->frameCounter) / 4.0f);
                    f32 amplitude = cp->targetDistance * (cp->shakeIntensityZ - 1.0f);
                    top += amplitude * (1.0f - wave) / 2.0f;
                    f32 right = top * cp->aspect;
                    cp->top = top;
                    cp->bottom = -top;
                    cp->left = -right;
                    cp->right = right;
                    C_MTXOrtho(cp->projMtx, cp->top, cp->bottom, cp->left, cp->right, cp->near,
                               cp->far);
                }
            }
        }
        PSMTXConcat(rotation, cp->viewMtx, cp->viewMtx);
        PSMTXConcat(translation, cp->viewMtx, cp->viewMtx);
    }
}

void camDraw()
{
    dispSort();
    for (s32 i = 0; i < CAM_ID_MAX; i++)
    {
        CamEntry * cp = camPtrTbl[i];
        if (cp == NULL || (cp->flag & 0x20000))
            continue;
        lbl_8056D7D8 = i;
        if (gp->flags & 8)
        {
            cp->near = 1.0f;
            cp->far = 32767.0f;
            if (cp->projectionType == GX_PERSPECTIVE)
                C_MTXPerspective(cp->projMtx, cp->fovY, cp->aspect, cp->near, cp->far);
            else
                C_MTXOrtho(cp->projMtx, cp->top, cp->bottom, cp->left, cp->right, cp->near,
                           cp->far);
        }
        GXSetViewport(cp->viewport[0], cp->viewport[1], cp->viewport[2], cp->viewport[3],
                      cp->viewport[4], cp->viewport[5]);
        GXSetScissor(cp->scissor[0], cp->scissor[1], cp->scissor[2], cp->scissor[3]);
        GXSetProjection(cp->projMtx, cp->projectionType);
        GXGetProjectionv(cp->projection);
        dispDraw(i);
    }
    fn_8005ADDC();
}

bool fn_80055724(const char * mapName)
{
    CamEntry * cp = camPtrTbl[CAM_ID_3D];
    if (cp->flag & CAMFLAG_LoadBin)
        __assert2(__FILE__, 844, "!flag(cp->flag, CAMFLAG_LoadBin)", "すでにロードされています");

    FileEntry * file = fileAsyncf(0, NULL, "%s/%s/camera_road.bin", getMapdataDvdRoot(), mapName);
    if (file == NULL)
        return false;
    if ((s32) file == -1)
        return true;
    file = fileAllocf(0, "%s/%s/camera_road.bin", getMapdataDvdRoot(), mapName);
    if (file == NULL || (s32) file == -1)
        return true;

    cp->cameraRoad = __memAlloc(HEAP_MAP, (file->sp->size + 31) & ~31);
    memcpy(cp->cameraRoad, file->sp->data, file->sp->size);
    fileFree(file);
    cp->flag |= CAMFLAG_LoadBin | 2 | 4;
    fn_8004F60C((RoadFile *) cp->cameraRoad);
    cp->cameraMode = 1;
    cp->unknown_0x110 = 0;
    cp->unknown_0x114 = 0;
    cp->targetAngle = 0.0f;
    cp->in3d = 0;
    cp->unknown_0xec = 1.0f;
    cp->unknown_0xe8 = 0.0f;
    cp->flag &= ~0x800;
    return true;
}

void camLoadRoadNoRead(void * file)
{
    CamEntry * cp = camPtrTbl[CAM_ID_3D];
    if (cp->flag & CAMFLAG_LoadBin)
        __assert2(__FILE__, 888, "!flag(cp->flag, CAMFLAG_LoadBin)", "すでにロードされています");
    cp->cameraRoad = file;
    cp->flag |= CAMFLAG_LoadBin | 2;
    fn_8004F60C((RoadFile *) file);
    cp->cameraMode = 1;
    cp->unknown_0x110 = 0;
    cp->unknown_0x114 = 0;
    cp->targetAngle = 0.0f;
    cp->in3d = 0;
    cp->unknown_0xec = 1.0f;
    cp->unknown_0xe8 = 0.0f;
    cp->flag &= ~0x800;
}

void camUnloadRoad()
{
    CamEntry * cp = camPtrTbl[CAM_ID_3D];
    if ((cp->flag & CAMFLAG_LoadBin) && (cp->flag & 4))
    {
        __memFree(HEAP_MAP, cp->cameraRoad);
        cp->cameraRoad = NULL;
        cp->flag &= ~7;
    }
    else
        cp->flag &= ~3;
    fn_8004F60C(NULL);
    cp->cameraMode = 0;
    cp->unknown_0x110 = 0;
    cp->unknown_0x114 = 0;
    cp->flag &= ~0x800;
    cp->flag &= ~0x20000000;
    cp->flag &= ~0x200000;
    cp->flag &= ~0x80000;
    wpadRumbleOff(0);
    camPtrTbl[CAM_ID_2D]->flag &= ~0x4000;
}

CamEntry * camGetPtr(s32 id)
{
    return camPtrTbl[id];
}

CamEntry * camGetCurPtr()
{
    return camPtrTbl[lbl_8056D7D8];
}

s32 fn_80055A38()
{
    return lbl_8056D7D8;
}

BOOL fn_80055A40(HitCheckQuery * query, HitObj * hitObj)
{
    (void) query;
    u32 attr = hitObj->attr;
    if (camPtrTbl[CAM_ID_3D]->in3d)
    {
        if (attr & 0x40000000)
            return false;
    }
    else
    {
        if (attr & 0x20000000)
            return false;
    }
    if (attr & 0x7c800)
        return true;
    return false;
}

BOOL fn_80055A9C(HitCheckQuery * query, HitObj * hitObj)
{
    (void) query;
    u32 attr = hitObj->attr;
    if (camPtrTbl[CAM_ID_3D]->in3d)
    {
        if (attr & 0x40000000)
            return false;
    }
    else
    {
        if (attr & 0x20000000)
            return false;
    }
    if (attr & 0x80000000)
        return false;
    return !(attr & 0x2000);
}

f32 fn_80055AF8(HitObj * hit_p)
{
    if (hit_p == NULL)
        __assert2(__FILE__, 1023, "hit_p", "おかしい");
    u32 attr = hit_p->attr;
    if (attr & 0x4000)
        return 0.0f;
    if (attr & 0x8000)
        return 25.0f;
    if (attr & 0x10000)
        return 50.0f;
    if (attr & 0x20000)
        return 75.0f;
    if (attr & 0x40000)
        return 100.0f;
    if (attr & 0x800)
        return 125.0f;
    __assert2(__FILE__, 1041, "0", "おかしい");
    return 125.0f;
}

// NOT_DECOMPILED fn_80055BC8
// Limits the camera height in the maps that have an entry in the table.
void fn_80056830(CamEntry * cam)
{
    u32 i;
    for (i = 0; i < 14; i++)
    {
        if (strcmp(gp->mapName, lbl_803C87A8[i].name) == 0)
            break;
    }
    if (i < 14)
    {
        f32 height = 10.0f * lbl_803C87A8[i].height;
        if (camPtrTbl[cam->cam_no]->in3d == 0)
        {
            if (cam->unknown_0x10c > height - 225.0f)
                cam->unknown_0x10c = height - 225.0f;
            if (cam->unknown_0x10c < 35.0f)
                cam->unknown_0x10c = 35.0f;
        }
        else
        {
            if (cam->unknown_0x10c > height - 190.0f)
                cam->unknown_0x10c = height - 190.0f;
            if (cam->unknown_0x10c < 0.0f)
                cam->unknown_0x10c = 0.0f;
        }
    }
}
// NOT_DECOMPILED cam3dMain

void fn_80057B98(CamEntry * cp)
{
    C_MTXPerspective(cp->projMtx, cp->fovY, cp->aspect, cp->near, cp->far);
}

void fn_80057BB0(CamEntry * cp)
{
    fn_80058010(cp->cam_no, camPtrTbl[CAM_ID_3D]->cam_no);
}

void fn_80057BC8(CamEntry * cp)
{
    CamEntry * cam = camPtrTbl[CAM_ID_3D];
    if (!cam->in3d)
    {
        f32 height = fabsf(cam->top - cam->bottom);
        if (height < 1.0f)
            height = 1.0f;
        cp->target = cam->target;
        cp->pos = cam->pos;
        cp->pos.z = height / 2.0f / (f32) tan(DEG_TO_RAD(12.5f));
    }
}

void fn_80057C88(s32 id, Vec3 pos, Vec3 target, s32 duration, s32 destCamId)
{
    CamEntry * cam = camPtrTbl[id];
    cam->zoomStartPos = cam->pos;
    cam->zoomStartTarget = cam->target;
    cam->zoomDestPos = pos;
    cam->zoomDestTarget = target;
    cam->zoomStartTime = gp->time;
    cam->zoomDuration = duration;
    cam->zoomDestCamId = destCamId;
    cam->unknown_0xe4 = 0;
    cam->cameraMode = 2;
    cam->unknown_0x250 = 0;
    cam->zoomProjection = cam->projectionType;
}

void fn_80057D34(s32 id, s32 duration, s32 destCamId)
{
    CamEntry * cam = camPtrTbl[id];
    cam->zoomStartPos = cam->pos;
    cam->zoomStartTarget = cam->target;
    cam->zoomStartTime = gp->time;
    cam->zoomDuration = duration;
    cam->zoomDestCamId = destCamId;
    cam->unknown_0xe4 = 0;
    cam->cameraMode = 2;
    cam->unknown_0x250 = 1;
}

bool fn_80057DAC(s32 id)
{
    return camPtrTbl[id]->cameraMode == 2;
}

void fn_80057DD0(s32 id, f32 x, f32 y, f32 z)
{
    lbl_803C8768[0].near = 1.0f;
    lbl_803C8768[1].near = 1.0f;
    lbl_803C8768[0].far = 8192.0f;
    lbl_803C8768[1].far = 2000.0f;

    CamEntry * cp = camPtrTbl[id];
    cp->unknown_0x19c.x = x;
    cp->unknown_0x19c.y = y + lbl_803C8768[0].height;
    cp->unknown_0x19c.z = z + lbl_803C8768[0].distance;
    cp->unknown_0x1a8.x = cp->unknown_0x19c.x;
    cp->unknown_0x1a8.y = cp->unknown_0x19c.y + lbl_803C8768[0].distance *
                             (f32) sin(DEG_TO_RAD(lbl_803C8768[0].angle));
    cp->unknown_0x1a8.z = cp->unknown_0x19c.z - lbl_803C8768[0].distance *
                             (f32) cos(DEG_TO_RAD(lbl_803C8768[0].angle));
    cp->unknown_0x1c0 = lbl_803C8768[0].fovY;
    cp->unknown_0x1c4 = lbl_803C8768[0].aspect;
    cp->unknown_0x1c8 = lbl_803C8768[0].near;
    cp->unknown_0x1cc = lbl_803C8768[0].far;
    cp->isOrthoToggle = lbl_803C8768[0].projectionType;

    cp->unknown_0xd8 = (u64) gp->time;
    cp->unknown_0xe0 = 266;
    cp->unknown_0xe4 = 266;
    cp->cameraMode = 1;
    cp->in3d = 0;
    cp->unknown_0x25c = 0;
    if (!(cp->flag & 0x10))
    {
        cp->unknown_0x100 = (Vec3) {x, y, z};
        cp->unknown_0x10c = y;
    }
    cp->flag &= ~0x10;
    fn_80053088();
    fn_80054688();
    cp->flag |= 0x100;
    cp->flag &= ~0x600;

    cp->unknown_0x2c4 = 0.0f;
    cp->unknown_0x2c8 = 0.0f;
    cp->unknown_0x2cc = (Vec3) {0.0f, 0.0f, 0.0f};
    cp->unknown_0x2d8 = 1.0f;
    cp->unknown_0x2dc = 0.0f;
    lbl_8056CF98->unknown_0x4 = 0;
    CamEntry * overlay = camPtrTbl[CAM_ID_2D];
    overlay->flag &= ~0x1000;
    overlay->barAlpha = 0;
    cp->unknown_0x84 = 0.0f;
    cp->unknown_0x10 = (u64) OSGetTime();
    cp->unknown_0x2e4 = 1.0f;
}

void fn_80058010(s32 destId, s32 srcId)
{
    PSMTXCopy(camPtrTbl[srcId]->viewMtx, camPtrTbl[destId]->viewMtx);
    PSMTX44Copy(camPtrTbl[srcId]->projMtx, camPtrTbl[destId]->projMtx);
    camPtrTbl[destId]->projectionType = camPtrTbl[srcId]->projectionType;
    camPtrTbl[destId]->pos = camPtrTbl[srcId]->pos;
    camPtrTbl[destId]->target = camPtrTbl[srcId]->target;
    camPtrTbl[destId]->up = camPtrTbl[srcId]->up;
    camPtrTbl[destId]->top = camPtrTbl[srcId]->top;
    camPtrTbl[destId]->bottom = camPtrTbl[srcId]->bottom;
    camPtrTbl[destId]->left = camPtrTbl[srcId]->left;
    camPtrTbl[destId]->right = camPtrTbl[srcId]->right;
    camPtrTbl[destId]->far = camPtrTbl[srcId]->far;
    camPtrTbl[destId]->near = camPtrTbl[srcId]->near;
    camPtrTbl[destId]->fovY = camPtrTbl[srcId]->fovY;
    camPtrTbl[destId]->targetDistance = camPtrTbl[srcId]->targetDistance;
    camPtrTbl[destId]->targetAngle = camPtrTbl[srcId]->targetAngle;
}

void getScreenPoint(Vec3 * worldPos, Vec3 * screenPosOut)
{
    CamEntry * cp = camPtrTbl[CAM_ID_3D];
    GXProject(worldPos->x, worldPos->y, worldPos->z, cp->viewMtx, cp->projection, cp->viewport,
              &screenPosOut->x, &screenPosOut->y, &screenPosOut->z);
    screenPosOut->x -= 304.0f;
    screenPosOut->y = 240.0f - screenPosOut->y;
    screenPosOut->x *= gp->framebufferHeight * cp->aspect / gp->framebufferWidth;
}

bool camCheck3d(s32 camId)
{
    return camPtrTbl[camId]->in3d != 0;
}

f32 fn_80058270(s32 id)
{
    if (camPtrTbl[id]->in3d != 0)
        return lbl_8056CFA0;
    return -1.0f;
}

// NOT_DECOMPILED fn_8005829C

void fn_800582EC(s32 id, s32 param)
{
    CamEntry * cp = camPtrTbl[id];
    if (param == 0 && !cp->in3d)
    {
        cp->in3d = 1;
        cp->isOrthoToggle = lbl_803C8768[1].projectionType;
        cp->projectionType = lbl_803C8768[1].projectionType;
    }
    else if (param != 0 && cp->in3d)
    {
        cp->in3d = 0;
        cp->isOrthoToggle = lbl_803C8768[0].projectionType;
    }
    else
        return;

    fn_80053088();
    fn_80054688();
    if (param == 0)
    {
        // Start with a narrow angle from far away, which looks nearly like the 2D view.
        cp->fovY = 8.0f;
        f32 distance = cp->top / (f32) tan(DEG_TO_RAD(cp->fovY / 2.0f));
        cp->pos.x = distance * -(f32) sin(DEG_TO_RAD(camPtrTbl[CAM_ID_3D]->targetAngle)) +
                    cp->target.x;
        cp->pos.z = distance * (f32) cos(DEG_TO_RAD(camPtrTbl[CAM_ID_3D]->targetAngle)) +
                    cp->target.z;
        cp->near = 1.0f;
        cp->far = 65535.0f;
    }

    cp->unknown_0x1d0 = cp->projectionType;
    cp->unknown_0x1d4 = cp->pos;
    cp->unknown_0x1e0 = cp->target;
    cp->unknown_0x1f8 = cp->fovY;
    cp->unknown_0x1fc = cp->aspect;
    cp->unknown_0x200 = cp->near;
    cp->unknown_0x204 = cp->far;
    cp->unknown_0xd8 = (u64) gp->time;
    cp->unknown_0xe0 = 266;
    cp->unknown_0xe4 = 0;
    fn_80129380();

    cp->targetDistance = PSVECDistance(&cp->pos, &cp->target);
    cp->targetAngle = angleABf(cp->pos.x, cp->pos.z, cp->target.x, cp->target.z);
    if (cp->projectionType == GX_ORTHOGRAPHIC)
    {
        f32 top = cp->targetDistance * (f32) tan(DEG_TO_RAD(cp->fovY / 2.0f));
        f32 right = top * cp->aspect;
        cp->top = top;
        cp->bottom = -top;
        cp->left = -right;
        cp->right = right;
        C_MTXOrtho(cp->projMtx, cp->top, cp->bottom, cp->left, cp->right, cp->near, cp->far);
    }
    else
        C_MTXPerspective(cp->projMtx, cp->fovY, cp->aspect, cp->near, cp->far);
    cp->unknown_0x10 = (u64) OSGetTime();
    cp->flag &= ~0x800;
}

BOOL fn_80058584(s32 id)
{
    return camPtrTbl[id]->unknown_0xe4 >= camPtrTbl[id]->unknown_0xe0;
}

void fn_800585B0(f32 value1, f32 value2, f32 value3, s32 id, Vec3 * position)
{
    CamEntry * cam = camPtrTbl[id];
    cam->unknown_0x2cc = *position;
    cam->unknown_0x2d8 = value1;
    cam->unknown_0x2c8 = value2;
    cam->unknown_0x2dc = value3;
}

void camShakeInit(f32 x, f32 y, f32 z, CameraId camId, u32 duration)
{
    CamEntry * cam = camPtrTbl[camId];
    cam->flag |= 0x80000;
    cam->unknown_0x290 = (u64) gp->time;
    cam->shakeIntensityX = x;
    cam->shakeIntensityY = y;
    cam->shakeIntensityZ = z;
    cam->shakeDuration = (s32) ((s32) duration * gp->gameSpeed);
    cam->unknown_0x2a8 = 0;
    cam->unknown_0x2b0 = (u64) gp->time;
}

void fn_80058688(f32 x, f32 y, f32 z, s32 id, u32 duration)
{
    CamEntry * cam = camPtrTbl[id];
    cam->flag |= 0x80000;
    cam->unknown_0x290 = (u64) gp->time;
    cam->shakeIntensityX = x;
    cam->shakeIntensityY = y;
    cam->shakeIntensityZ = z;
    cam->shakeDuration = (s32) duration;
    cam->unknown_0x2a8 = 0xffffffff;
    cam->unknown_0x2b0 = (u64) gp->time;
}

s32 fn_800586E8(s32 id)
{
    return (camPtrTbl[id]->flag & 0x80000) != 0;
}

s32 fn_80058704()
{
    return camPtrTbl[CAM_ID_3D]->unknown_0x2e0 > 1.0f;
}

void fn_80058728(f32 value)
{
    camPtrTbl[CAM_ID_3D]->unknown_0x2e4 = value;
}

bool fn_8005873C()
{
    return false;
}

void fn_80058744(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    CamEntry * cam = camPtrTbl[CAM_ID_2D];
    if (cam->barAlpha == 0)
        return;

    f32 viewport[GX_VIEWPORT_SZ];
    f32 projection[GX_PROJECTION_SZ];
    u32 x, y, width, height;
    GXGetViewportv(viewport);
    GXGetProjectionv(projection);
    GXGetScissor(&x, &y, &width, &height);

    GXSetProjection(cam->projMtx, cam->projectionType);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(true);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(false, GX_LEQUAL, false);
    GXSetNumChans(1);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, (u8) cam->barAlpha});
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                  GX_AF_NONE);
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    if (!(camPtrTbl[CAM_ID_2D]->flag & CAMFLAG_16_9) && !(gp->flags & 0x200))
    {
        GXBegin(GX_QUADS, GX_VTXFMT0, 8);
        GXPosition3s16(-304, 240, 0);
        GXPosition3s16(304, 240, 0);
        GXPosition3s16(304, (s16) (240 - cam->topBarHeight), 0);
        GXPosition3s16(-304, (s16) (240 - cam->topBarHeight), 0);
        GXPosition3s16(-304, (s16) (cam->bottomBarHeight - 240), 0);
        GXPosition3s16(304, (s16) (cam->bottomBarHeight - 240), 0);
        GXPosition3s16(304, -240, 0);
        GXPosition3s16(-304, -240, 0);
        GXEnd();
    }
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    GXSetProjectionv(projection);
    GXSetScissor(x, y, width, height);
}

void fn_800589FC()
{
    CamEntry * cp = camPtrTbl[CAM_ID_2D];
    if (func_80058c80())
    {
        if (!(cp->flag & 0x1000))
        {
            cp->flag |= 0x1000;
            cp->barAlpha = 255;
            cp->topBarHeight = 0;
            cp->bottomBarHeight = 0;
        }
    }
    else if (seqGetSeq() != SEQ_MAPCHANGE)
        cp->flag &= ~0x1000;

    if ((cp->flag & 0x1000) || lbl_8056CF98->unknown_0x34 != 0)
    {
        if (cp->flag & 0x2000)
        {
            cp->flag &= ~0x2000;
            cp->topBarHeight = 49;
            cp->bottomBarHeight = 44;
        }
        cp->barAlpha = 255;
        cp->topBarHeight += 3;
        if (cp->topBarHeight > 49)
            cp->topBarHeight = 49;
        cp->bottomBarHeight += 3;
        if (cp->bottomBarHeight > 44)
            cp->bottomBarHeight = 44;
    }
    else
    {
        if (cp->flag & 0x2000)
        {
            cp->flag &= ~0x2000;
            cp->barAlpha = 0;
        }
        cp->barAlpha -= (255 / gp->fps) * 2;
        if (cp->barAlpha < 0)
        {
            cp->barAlpha = 0;
            cp->topBarHeight = 0;
            cp->bottomBarHeight = 0;
        }
    }
    dispEntry(CAM_ID_2D, 0, 0.0f, fn_80058744, NULL);
}

s32 func_80058c80()
{
    CamEntry * cp = camPtrTbl[CAM_ID_2D];
    if (lbl_8056CF98->unknown_0x34 != 0)
        return 1;
    if (fn_8003F5A4())
        return 1;
    if (seqGetSeq() == SEQ_GAME && (marioKeyOffChk() || marioCtrlOffChk()) && !fn_800E1208() &&
        !(cp->flag & 0x4000) && spmarioGetSystemLevel() == 0)
        return 1;
    if (seqGetSeq() == SEQ_MAPCHANGE && !(cp->flag & 0x4000) && (cp->flag & 0x1000))
        return 1;
    return 0;
}

}
