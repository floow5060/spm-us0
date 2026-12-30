/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/evt_frame.h>
#include <spm/framedrv.h>
#include <spm/animdrv.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

s32 fn_800E9260(EvtEntry * script, bool isFirstCall);

s32 evt_frame_offscreen_draw_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (on)
        frameNameToPtr(name)->flags |= FRAME_OFFSCREEN_DRAW;
    else
        frameNameToPtr(name)->flags &= ~FRAME_OFFSCREEN_DRAW;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_offscreen_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * poseName = (const char *) evtGetValue(script, args[1]);
    const char * anim = (const char *) evtGetValue(script, args[2]);
    s32 x = evtGetValue(script, args[3]);
    s32 y = evtGetValue(script, args[4]);
    s32 width = evtGetValue(script, args[5]);
    s32 height = evtGetValue(script, args[6]);
    frameOffscreenEntry(name, poseName, anim, x, y, width, height);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_bind_offscreen(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * offscreen = (const char *) evtGetValue(script, args[1]);
    void * callback = (void *) evtGetValue(script, args[2]);
    frameBindOffscreenEntry(name, offscreen);
    frameOffscreenSetCallback(name, callback);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_img_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * anim = (const char *) evtGetValue(script, args[1]);
    frameOffscreenSetImgAnim(name, anim);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    FrameEntry * entry = frameNameToPtr(name);
    entry->color.r = (u8) r;
    entry->color.g = (u8) g;
    entry->color.b = (u8) b;
    entry->color.a = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    FrameEntry * entry = frameNameToPtr(name);
    if (on)
        entry->flags = (u16) (entry->flags | mask);
    else
        entry->flags = (u16) (entry->flags & ~mask);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_wire_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * poseName = (const char *) evtGetValue(script, args[1]);
    const char * anim = (const char *) evtGetValue(script, args[2]);
    f32 x = evtGetFloat(script, args[3]);
    f32 y = evtGetFloat(script, args[4]);
    f32 z = evtGetFloat(script, args[5]);
    f32 scale = evtGetFloat(script, args[6]);
    Vec3 pos = (Vec3) {x, y, z};
    frameWireEntry(name, poseName, anim, &pos, scale);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_wire_wait_draw_finished(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (!frameWireCheckDrawFinished(name))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_draw_speed(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 speed = (f32) evtGetValue(script, args[1]);
    frameNameToPtr(name)->drawSpeed = speed;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_wire_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    FrameEntry * entry = frameNameToPtr(name);
    entry->wireColor.r = (u8) r;
    entry->wireColor.g = (u8) g;
    entry->wireColor.b = (u8) b;
    entry->wireColor.a = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_wire_line_width(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 width = evtGetValue(script, args[1]);
    frameNameToPtr(name)->wireLineWidth = width;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_wire_draw_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    frameNameToPtr(name)->wireDrawRotation.x = x;
    frameNameToPtr(name)->wireDrawRotation.y = y;
    frameNameToPtr(name)->wireDrawRotation.z = z;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_evt_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 width = evtGetFloat(script, args[4]);
    f32 height = evtGetFloat(script, args[5]);
    Vec3 pos = (Vec3) {x, y, z};
    frameEvtEntry(name, &pos, width, height);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    frameNameToPtr(name)->rotation.x = x;
    frameNameToPtr(name)->rotation.y = y;
    frameNameToPtr(name)->rotation.z = z;
    return EVT_RET_CONTINUE;
}

s32 fn_800E9260(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    FrameEntry * entry = frameNameToPtr(name);
    entry->color.r = (u8) r;
    entry->color.g = (u8) g;
    entry->color.b = (u8) b;
    entry->color.a = (u8) a;
    return EVT_RET_CONTINUE;
}

void fn_80128F9C();
void fn_801261C0();
void fn_80151DE0();
void fn_80151E0C(s32 value);

typedef struct
{
/* 0x00 */ s32 index; // frame the player is currently at
/* 0x04 */ s32 state;
/* 0x08 */ s32 wide; // use the Y axis for wide frames
/* 0x0C */ s32 reversed;
/* 0x10 */ f32 startAngle;
/* 0x14 */ f32 dx;
/* 0x18 */ f32 dy;
/* 0x1C */ s32 turnsX;
/* 0x20 */ s32 turnsY;
/* 0x24 */ f32 savedZ;
/* 0x28 */ s32 delay;
/* 0x2C */ s32 poseId;
} FrameLiftWork;
SIZE_ASSERT(FrameLiftWork, 0x30)

s32 fn_800E92F4(EvtEntry * script, bool isFirstCall);

static inline void checkLiftAngle(FrameLiftWork * work, f32 rotation)
{
    f32 angle = fabsf(fmodf(rotation, 360.0));
    if (angle < 5.0f || angle > 355.0f)
    {
        work->state = 2;
        work->reversed = 0;
    }
    else if (angle > 175.0f && angle < 185.0f)
    {
        work->state = 2;
        work->reversed = 1;
    }
}

// Carries the player on a turning frame, then passes them along a NULL-terminated list of frames.
s32 fn_800E92F4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 gate = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    const char ** names = (const char **) evtGetValue(script, args[2]);
    FrameLiftWork * work;
    if (isFirstCall)
    {
        work = (FrameLiftWork *) __memAlloc(HEAP_MAP, sizeof(FrameLiftWork));
        script->tempS[0] = (s32) work;
        memset(work, 0, sizeof(*work));
        work->poseId = animPoseEntry("p_b_st", 0);
    }

    work = (FrameLiftWork *) script->tempS[0];
    MarioWork * mp = marioGetPtr();
    FrameEntry * initial = frameNameToPtr(name);
    FrameEntry * current = frameNameToPtr(names[work->index]);
    switch (work->state)
    {
        case 0:
            work->index = 0;
            work->turnsX = 0;
            work->turnsY = 0;
            work->wide = current->size.x > current->size.y;
            work->state = 1;
            break;
        case 1:
        {
            if (mp->dispFlags & 0x40)
                work->delay = 5;
            if (camCheck3d(mp->camId))
                break;
            if (!fn_80146528())
                break;
            if (mp->miscFlags & 0x800000)
                break;
            if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH)
                break;
            if (work->delay != 0)
            {
                work->delay--;
                break;
            }
            if (gate != 0 && evtGetValue(script, GSW(0)) < 32)
                break;
            if (!(fabsf(mp->position.x - initial->evtWorldPos.x) < initial->size.x / 2.0f))
                break;
            if (!(fabsf(mp->position.y + mp->hitboxHeight / 2.0f - initial->evtWorldPos.y)
                  < initial->size.y / 2.0f))
                break;

            if (!work->wide)
                checkLiftAngle(work, current->rotation.x);
            else
                checkLiftAngle(work, current->rotation.y);
            if (work->state == 2 && marioCtrlOnChk())
            {
                marioDropCatch();
                marioCtrlOff();
                marioChgMot(MOT_STAY);
                fn_80128F9C();
                marioPaperOn("p_b_st");
                marioChgPaper("PM_Y_1A");
                fn_801261C0();
                marioAdjustMoveDir();
                mp->dispFlags |= 1;
                fn_80151E0C(10);
                mp->dispFlags |= 0x2000;
                camGetPtr(CAM_ID_2D)->flag |= 0x4000;
                work->savedZ = mp->position.z;
                mp->position.z = initial->evtWorldPos.z;
            }
            break;
        }
        case 2:
            work->dx = mp->position.x - current->evtWorldPos.x;
            work->dy = mp->position.y - current->evtWorldPos.y;
            work->startAngle = !work->wide ? current->rotation.x : current->rotation.y;
            work->state = 3;
            spsndSFXOn_3D("SFX_EVT_LIFT1", &mp->position);
            // fall through
        case 3:
        {
            Mtx34 transform, rotation, scale;
            PSMTXTrans(transform, current->evtWorldPos.x, current->evtWorldPos.y,
                       current->evtWorldPos.z);
            PSMTXRotRad(DEG_TO_RAD((current->rotation.x
                                    + (!work->wide && work->reversed == 1 ? 180.0f : 0.0f))),
                        rotation, 'x');
            PSMTXConcat(transform, rotation, transform);
            PSMTXRotRad(DEG_TO_RAD((current->rotation.y
                                    + (work->wide && work->reversed == 1 ? 180.0f : 0.0f))),
                        rotation, 'y');
            PSMTXConcat(transform, rotation, transform);
            PSMTXTrans(rotation, work->dx, work->dy, 0.0f);
            PSMTXConcat(transform, rotation, transform);
            PSMTXRotRad(DEG_TO_RAD((180.0f * work->turnsX)), rotation, 'x');
            PSMTXConcat(transform, rotation, transform);
            PSMTXRotRad(DEG_TO_RAD((180.0f * work->turnsY)), rotation, 'y');
            PSMTXConcat(transform, rotation, transform);
            PSMTXRotRad(DEG_TO_RAD(mp->dispDirectionTarget), rotation, 'y');
            PSMTXConcat(transform, rotation, transform);
            f32 marioScale = marioGetScale();
            PSMTXScale(scale, mp->scale.x * marioScale, mp->scale.y * marioScale,
                       mp->scale.z * marioScale);
            PSMTXConcat(transform, scale, transform);
            mp->dispFlags |= 0x40;
            PSMTXCopy(transform, mp->unknown_0x130c);
            mp->position.x = transform[0][3];
            mp->position.y = transform[1][3];
            mp->position.z = transform[2][3];

            f32 angle = fabsf(!work->wide ? current->rotation.x : current->rotation.y);
            f32 start = fabsf(work->startAngle);
            while (angle < start)
                angle += 360.0f;
            if (fabsf(angle - start) > 180.0f)
            {
                if (!work->wide)
                    work->turnsX++;
                else
                    work->turnsY++;
                if (names[++work->index] == NULL)
                {
                    if (!marioCtrlOnChk())
                    {
                        marioCtrlOn();
                        marioPaperOff();
                        mp->dispFlags &= ~1;
                        fn_80151DE0();
                        mp->dispFlags &= ~0x2000;
                        camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
                        mp->position.z = work->savedZ;
                    }
                    if (work->turnsY & 1)
                    {
                        mp->dispDirectionCurrent = reviseAngle(180.0f + mp->dispDirectionCurrent);
                        marioAdjustMoveDir();
                    }
                    mp->dispFlags &= ~0x40;
                    work->state = 0;
                    work->index = 0;
                }
                else
                {
                    FrameEntry * next = frameNameToPtr(names[work->index]);
                    work->wide = next->size.x > next->size.y;
                    work->reversed = 1 - work->reversed;
                    work->state = 2;
                }
            }
            break;
        }
    }
    return EVT_RET_BLOCK_WEAK;
}

}
