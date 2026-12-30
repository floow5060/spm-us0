/*
    camdrv handles the game's cameras
*/

#pragma once

#include <common.h>
#include <wii/os.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::camdrv)

USING(wii::gx::GXProjectionType)
USING(wii::mtx::Vec3)
USING(wii::mtx::Mtx34)
USING(wii::mtx::Mtx44)
USING(wii::os::OSTime)

struct _CamEntry;
typedef void (CamDispFunc)(struct _CamEntry * entry);

#define CAMFLAG_16_9 0x10000000
#define CAMFLAG_LoadBin 0x1

enum CameraId
{
/* 0x0 */ CAM_ID_0,
/* 0x1 */ CAM_ID_1,
/* 0x2 */ CAM_ID_2,
/* 0x3 */ CAM_ID_3,
/* 0x4 */ CAM_ID_4,
/* 0x5 */ CAM_ID_3D,
/* 0x6 */ CAM_ID_6,
/* 0x7 */ CAM_ID_7,
/* 0x8 */ CAM_ID_8,
/* 0x9 */ CAM_ID_9,
/* 0xA */ CAM_ID_10,
/* 0xB */ CAM_ID_2D,
/* 0xC */ CAM_ID_12,
/* 0xD */ CAM_ID_DEBUG,
/* 0xE */ CAM_ID_DEBUG_3D,
/* 0xF */ CAM_ID_MAX
};

// US0 camera assignment (fn_80075A28) copies the unknown regions below as
// aligned pairs, words or individual floats. Their meanings remain unresolved.
typedef struct _CamEntry
{
/* 0x000 */ u32 flag; // CAMFLAG defines
/* 0x004 */ s32 cam_no; // CAM_ID defines
/* 0x008 */ u16 cameraMode;
/* 0x00A */ u16 in3d;
/* 0x010 */ u64 unknown_0x10;
/* 0x018 */ u16 scissor[4]; // x, y, width, height
/* 0x020 */ f32 viewport[6];
/* 0x038 */ f32 projection[7];
/* 0x054 */ Mtx34 viewMtx;
/* 0x084 */ f32 unknown_0x84;
/* 0x088 */ f32 unknown_0x88;
/* 0x08C */ f32 unknown_0x8c;
/* 0x090 */ f32 unknown_0x90;
/* 0x094 */ Mtx44 projMtx;
/* 0x0D8 */ u64 unknown_0xd8;
/* 0x0E0 */ s32 unknown_0xe0;
/* 0x0E4 */ s32 unknown_0xe4;
/* 0x0E8 */ f32 unknown_0xe8;
/* 0x0EC */ f32 unknown_0xec;
/* 0x0F0 */ f32 top;
/* 0x0F4 */ f32 bottom;
/* 0x0F8 */ f32 left;
/* 0x0FC */ f32 right;
/* 0x100 */ Vec3 unknown_0x100;
/* 0x10C */ f32 unknown_0x10c;
/* 0x110 */ u32 unknown_0x110;
/* 0x114 */ u32 unknown_0x114;
/* 0x118 */ f32 unknown_0x118;
/* 0x11C */ f32 unknown_0x11c;
/* 0x120 */ f32 unknown_0x120;
/* 0x124 */ f32 unknown_0x124;
/* 0x128 */ f32 unknown_0x128;
/* 0x12C */ f32 unknown_0x12c;
/* 0x130 */ f32 unknown_0x130;
/* 0x134 */ u32 unknown_0x134[9];
/* 0x158 */ GXProjectionType projectionType;
/* 0x15C */ Vec3 pos;
/* 0x168 */ Vec3 target;
/* 0x174 */ Vec3 up;
/* 0x180 */ f32 targetAngle;
/* 0x184 */ f32 targetDistance;
/* 0x188 */ f32 fovY;
/* 0x18C */ f32 aspect;
/* 0x190 */ f32 near;
/* 0x194 */ f32 far;
/* 0x198 */ s32 isOrthoToggle; // Reported to override the projection mode each frame
/* 0x19C */ Vec3 unknown_0x19c;
/* 0x1A8 */ Vec3 unknown_0x1a8;
/* 0x1B4 */ u32 unknown_0x1b4[3];
/* 0x1C0 */ f32 unknown_0x1c0;
/* 0x1C4 */ f32 unknown_0x1c4;
/* 0x1C8 */ f32 unknown_0x1c8;
/* 0x1CC */ f32 unknown_0x1cc;
/* 0x1D0 */ GXProjectionType unknown_0x1d0;
/* 0x1D4 */ Vec3 unknown_0x1d4;
/* 0x1E0 */ Vec3 unknown_0x1e0;
/* 0x1EC */ u32 unknown_0x1ec[3];
/* 0x1F8 */ f32 unknown_0x1f8;
/* 0x1FC */ f32 unknown_0x1fc;
/* 0x200 */ f32 unknown_0x200;
/* 0x204 */ f32 unknown_0x204;
/* 0x208 */ GXProjectionType zoomProjection;
/* 0x20C */ Vec3 zoomStartPos;
/* 0x218 */ Vec3 zoomStartTarget;
/* 0x224 */ Vec3 zoomDestPos;
/* 0x230 */ Vec3 zoomDestTarget;
/* 0x240 */ OSTime zoomStartTime;
/* 0x248 */ s32 zoomDuration;
/* 0x24C */ s32 zoomDestCamId;
/* 0x250 */ s32 unknown_0x250;
/* 0x254 */ void * cameraRoad;
/* 0x258 */ CamDispFunc * dispFunc;
/* 0x25C */ Unk unknown_0x25c;
/* 0x260 */ Mtx34 unknown_0x260;
/* 0x290 */ u64 unknown_0x290;
/* 0x298 */ s32 shakeDuration;
/* 0x29C */ f32 shakeIntensityX;
/* 0x2A0 */ f32 shakeIntensityY;
/* 0x2A4 */ f32 shakeIntensityZ;
/* 0x2A8 */ u32 unknown_0x2a8;
/* 0x2B0 */ u64 unknown_0x2b0;
/* 0x2B8 */ s32 barAlpha;
/* 0x2BC */ s32 topBarHeight;
/* 0x2C0 */ s32 bottomBarHeight;
/* 0x2C4 */ f32 unknown_0x2c4;
/* 0x2C8 */ f32 unknown_0x2c8;
/* 0x2CC */ Vec3 unknown_0x2cc;
/* 0x2D8 */ f32 unknown_0x2d8;
/* 0x2DC */ f32 unknown_0x2dc;
/* 0x2E0 */ f32 unknown_0x2e0;
/* 0x2E4 */ f32 unknown_0x2e4;
/* 0x2E8 */ u32 unknown_0x2e8;
} CamEntry;
SIZE_ASSERT(CamEntry, 0x2f0)
OFFSET_ASSERT(CamEntry, unknown_0x10, 0x10)
OFFSET_ASSERT(CamEntry, scissor, 0x18)
OFFSET_ASSERT(CamEntry, unknown_0xd8, 0xd8)
OFFSET_ASSERT(CamEntry, unknown_0x1a8, 0x1a8)
OFFSET_ASSERT(CamEntry, unknown_0x290, 0x290)
OFFSET_ASSERT(CamEntry, unknown_0x2b0, 0x2b0)
OFFSET_ASSERT(CamEntry, unknown_0x2e8, 0x2e8)

/*
    Cameras:
        0-4 unknown
        5 3d
        6-10 unknown
        11 2d
        12 fade
        13 dbg
        14 dbg3d
*/
extern CamEntry * camPtrTbl[15];

/*
    Creates all camera entries and initialises other data used by camdrv
*/
void camInit();

/*
    Creates a perspective camera
*/
CamEntry * camEntryPersp(f32 fovY, f32 aspect, f32 near, f32 far, f32 param_5,
                         f32 param_6, s32 cam_no, CamDispFunc * callback);

/*
    Creates an orthographic camera
*/
CamEntry * camEntryOrtho(f32 top, f32 bottom, f32 left, f32 right, f32 near,
                         f32 far, s32 cam_no, CamDispFunc * callback);

UNKNOWN_FUNCTION(func_800550f8)

/*
    Updates all cameras
*/
void camMain();

/*
    Calls dispDraw for each camera
*/
void camDraw();

/*
    Loads a camera road file from disc asynchronously, returns whether it's done
*/
bool camLoadRoadAsync(const char * mapName);

/*
    Loads a camera road file that's already been read from disc
*/
void camLoadRoadNoRead(void * file);

/*
    Unloads a camera road file
*/
void camUnloadRoad();

/*
    Returns a camera by cam_no
*/
f32 fn_80053BB0(Vec3 * position);
CamEntry * camGetPtr(s32 id);

/*
    Returns the current camera
*/
CamEntry * camGetCurPtr();

/*
    Returns the current cam_no
*/
int camGetCurNo();

UNKNOWN_FUNCTION(func_80055b58)
UNKNOWN_FUNCTION(func_80055bb4)
UNKNOWN_FUNCTION(func_80055c10)
UNKNOWN_FUNCTION(func_80055ce0)
UNKNOWN_FUNCTION(func_80056948)

/*
    CamDispFunc for the 3d camera
*/
void cam3dMain(CamEntry * cp);

UNKNOWN_FUNCTION(func_80057cb0)
UNKNOWN_FUNCTION(func_80057cc8)
UNKNOWN_FUNCTION(func_80057ce0)
UNKNOWN_FUNCTION(func_80057da0)
UNKNOWN_FUNCTION(func_80057e4c)
UNKNOWN_FUNCTION(func_80057ec4)
UNKNOWN_FUNCTION(func_80057ee8)
UNKNOWN_FUNCTION(func_80058128)

/*
    Converts coordinates in the world to where they appear on screen
*/
void getScreenPoint(Vec3 * worldPos, Vec3 * screenPosOut);

/*
    Checks the 3d flag of a camera
*/
bool camCheck3d(s32 camId);
bool fn_800532B4(s32 id, Vec3 * point, Vec3 * pos, Vec3 * target);
void fn_80057C88(s32 id, Vec3 pos, Vec3 target, s32 duration, s32 destCamId);

UNKNOWN_FUNCTION(func_80058388)
UNKNOWN_FUNCTION(func_800583b4)
void func_80058404(s32 camId, s32 isFlipped);
UNKNOWN_FUNCTION(func_8005869c)
void func_800586c8(f32, f32, f32, s32 camId, Vec3 * position);
void camShakeInit(f32 x, f32 y, f32 z, CameraId camId, u32 duration);
void camShakeInit_Frm(f32 x, f32 y, f32 z, s32 camId, u32 duration);
UNKNOWN_FUNCTION(func_80058800)
UNKNOWN_FUNCTION(func_8005881c)
UNKNOWN_FUNCTION(func_80058840)

/*
    Always returns false. Its purpose is unknown.
*/
bool camUnusedCheck();

UNKNOWN_FUNCTION(func_8005885c)
UNKNOWN_FUNCTION(func_80058b14)
s32 func_80058c80();

CPP_WRAPPER_END()
