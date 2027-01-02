/*
    guide controls Tippi & Tiptron
*/

#pragma once

#include <common.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::hitdrv)

struct _HitObj;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::guide)

USING(spm::hitdrv::_HitObj)

USING(wii::mtx::Vec3)

#define GUIDERunEnd 6

// Hide and disable tippi
#define GUIDE_FLAG0_DISABLE 0x80

// Returns an override for the name
typedef const char * (GuideAnimChangeHandler)(const char * newAnimName);

typedef struct
{
    /*
        See defines above
    */
/* 0x00 */ u16 flag0;
    /*
        All unknown
    */
/* 0x02 */ u8 flag2;
    /*
        0x2 is anim changed
        0x1 is run mode changed
        Others unknown
    */
/* 0x03 */ u8 flag3;
/* 0x04 */ u8 unknown_0x4[0x8 - 0x4];
/* 0x08 */ s32 animPoseId;
/* 0x0C */ const char * curAnimName;
/* 0x10 */ s32 cameraId;
/* 0x14 */ struct _HitObj * hit;
/* 0x18 */ f32 hitY;
/* 0x1C */ GuideAnimChangeHandler * animChangeHandler;
    /*
        Run modes are from 0-5
        Currently unknown what each one is
    */
/* 0x20 */ s32 runMode;
/* 0x24 */ s32 prevRunMode;
/* 0x28 */ s32 moveState;
/* 0x2C */ f32 moveTimer;
/* 0x30 */ f32 moveFrames;
/* 0x34 */ Vec3 moveDirection;
/* 0x40 */ Vec3 pos;
/* 0x4C */ Vec3 prevPos;
/* 0x58 */ Vec3 followTarget;
/* 0x64 */ Vec3 scale;
/* 0x70 */ f32 moveSpeed;
/* 0x74 */ f32 verticalStep;
/* 0x78 */ f32 moveAngle;
/* 0x7C */ f32 angle;
/* 0x80 */ f32 targetAngle;
/* 0x84 */ u8 unknown_0x84[0x98 - 0x84];
    // Orbit motion uses the first float. Stage scripts save all three coordinates here.
/* 0x98 */ union
    {
        f32 orbitAngle;
        Vec3 moveStart;
    };
/* 0xA4 */ u8 unknown_0xa4[0xb4 - 0xa4];
} GuideWork;
SIZE_ASSERT(GuideWork, 0xb4)
OFFSET_ASSERT(GuideWork, moveStart, 0x98)

DECOMP_STATIC(GuideWork guide_work)

typedef void (GuideRunModeFunc)(GuideWork * work);

DECOMP_STATIC(GuideRunModeFunc * guide_runModeMainFuncs[6])

/*
    Returns a pointer to guideWork
*/
GuideWork * guideGetWork();

/*
    Clears guideWork and sets animPoseId to -1
*/  
void guideInit();

/*
    Loads the model and does other unknown tasks
*/
void guideReInit();

/*
    Updates and calls the main func for this runMode
*/
void guideMain();

/*
    Does unknown calculations and schedules guideDisp to run this frame
*/
void guideDispMain();

/*
    Renders Tippi/Tiptron
*/
void guideDisp(s32 cameraId, void * param);

/*
    Functions ran every frame based on the current runMode
*/
void runMode0Main(GuideWork * work);
void runMode1Main(GuideWork * work);
void runMode2Main(GuideWork * work);
void runMode3Main(GuideWork * work);
void runMode4Main(GuideWork * work);
void runMode5Main(GuideWork * work);

UNKNOWN_FUNCTION(func_801215f0)
UNKNOWN_FUNCTION(func_8012167c)
UNKNOWN_FUNCTION(func_80121900)
UNKNOWN_FUNCTION(func_80121948)

/*
    Sets curAnimName to an new name, and allows animChangeHandler to override it
*/
void guideSetAnim(const char * name);

/*
    Functions to change the current run mode
*/
void guideEnterRunMode(s32 runMode);
void guideEnterRunMode1();
void guideEnterRunMode2();
void guideEnterRunMode5(f32 frames, f32 speed, Vec3 * direction);
void fn_80121148(Vec3 * out);
void fn_8012116C();
void fn_80121170(Vec3 * out);
void fn_80120C20();
bool fn_80121328();

UNKNOWN_FUNCTION(func_80121ba4)
UNKNOWN_FUNCTION(func_80121bc8)
UNKNOWN_FUNCTION(func_80121bcc)
bool guideCanSearch();
UNKNOWN_FUNCTION(func_80121d84)
UNKNOWN_FUNCTION(func_80121db4)
UNKNOWN_FUNCTION(func_80121e18)

void fn_80121358();
f32 fn_80120EA4();
f32 fn_80120EEC();
f32 fn_80120B94();

CPP_WRAPPER_END()
