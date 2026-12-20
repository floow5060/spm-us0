/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/evt_mario.h>
#include <spm/evt_npc.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/npcdrv.h>
#include <spm/system.h>

#include <wii/mtx.h>
#include <wii/wpad.h>

extern "C" {

s32 fn_800EF66C(EvtEntry * script, bool isFirstCall);
s32 fn_800EF91C(EvtEntry * script, bool isFirstCall);
s32 fn_800F00B4(EvtEntry * script, bool isFirstCall);
s32 fn_800F0138(EvtEntry * script, bool isFirstCall);
s32 fn_800F0408(EvtEntry * script, bool isFirstCall);
s32 fn_800F05A4(EvtEntry * script, bool isFirstCall);
void fn_80112AC8();
s32 fn_800F0A80(f32 speedY);

s32 evt_mario_flag0_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    u32 mask = (u32) evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (on)
        mp->flags |= mask;
    else
        mp->flags &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_flag4_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    u32 mask = (u32) evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (on)
        mp->miscFlags |= mask;
    else
        mp->miscFlags &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_disp_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    u32 mask = (u32) evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (on)
        mp->dispFlags |= mask;
    else
        mp->dispFlags &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_flags(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    MarioWork * mp = marioGetPtr();
    switch (type)
    {
        case 0:
            evtSetValue(script, args[1], (s32) mp->flags);
            break;
        case 1:
            evtSetValue(script, args[1], (s32) mp->miscFlags);
            break;
        case 2:
            evtSetValue(script, args[1], (s32) mp->dispFlags);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_ctrl_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]))
        marioCtrlOn();
    else
        marioCtrlOff();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_key_on(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    marioKeyOn();
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_mario_key_off

s32 evt_mario_key_off_immediate(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    marioKeyOff();
    return EVT_RET_CONTINUE;
}

s32 fn_800EF66C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    u32 flags = (u32) evtGetValue(script, script->pCurData[0]);
    MarioWork * mp = marioGetPtr();
    // The input update tests these four bits separately from the WPAD button mask.
    mp->trigFlags &= ~0x0f000000;
    mp->buttonMask = 0;
    if (!(flags & 0x80000000))
        mp->trigFlags |= 0x08000000;
    if (!(flags & 0x40000000))
        mp->trigFlags |= 0x04000000;
    const s32 allButtons = WPAD_BTN_LEFT | WPAD_BTN_RIGHT | WPAD_BTN_UP | WPAD_BTN_DOWN |
                           WPAD_BTN_PLUS | WPAD_BTN_MINUS | WPAD_BTN_HOME | WPAD_BTN_A |
                           WPAD_BTN_B | WPAD_BTN_1 | WPAD_BTN_2;
    s32 buttons = (s32) (flags & allButtons);
    if (buttons != allButtons)
    {
        mp->buttonMask = (u32) buttons;
        if (!buttons)
            mp->buttonMask |= 0x80000000;
        if (!(flags & (WPAD_BTN_A | WPAD_BTN_B)))
            mp->trigFlags |= 0x01000000;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_bg_mode_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]))
        marioBgModeOn();
    else
        marioBgModeOff();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_character(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    s32 character = mp->character;
    evtSetValue(script, args[0], character);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_character(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    marioChangeCharacter(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    MarioWork * mp = marioGetPtr();
    if (mp != NULL)
    {
        Vec3 pos = {x, y, z};
        mp->position = pos;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    evtSetFloat(script, args[0], mp->position.x);
    evtSetFloat(script, args[1], mp->position.y);
    evtSetFloat(script, args[2], mp->position.z);
    return EVT_RET_CONTINUE;
}

s32 fn_800EF91C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    MarioWork * mp = marioGetPtr();
    mp->unknown_0x134.x = x;
    mp->unknown_0x134.y = y;
    mp->unknown_0x134.z = z;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_scale(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    MarioWork * mp = marioGetPtr();
    mp->scale.x = x;
    mp->scale.y = y;
    mp->scale.z = z;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_scale(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    evtSetFloat(script, args[0], mp->scale.x);
    evtSetFloat(script, args[1], mp->scale.y);
    evtSetFloat(script, args[2], mp->scale.z);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_axis_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    MarioWork * mp = marioGetPtr();
    mp->axisRotation.x = x;
    mp->axisRotation.y = y;
    mp->axisRotation.z = z;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_height(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetFloat(script, args[0], marioGetHeight());
    return EVT_RET_CONTINUE;
}

s32 evt_mario_direction_reset(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (marioGetPtr() != NULL)
        marioFaceLeft();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face_right(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (marioGetPtr() != NULL)
        marioFaceRight();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_direction_face(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 degrees = evtGetFloat(script, args[0]);
    s32 msec = evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    f32 frames = 60.0f * msec / 1000.0f;
    if (isFirstCall)
    {
        script->tempF[0] = reviseAngle(mp->dispDirectionCurrent);
        script->tempF[1] = 0.0f;
        if (frames <= 0.0f)
        {
            mp->dispDirectionCurrent = fn_8014F9F4(270.0f - degrees);
            mp->dispDirectionTarget = mp->dispDirectionCurrent;
            mp->directionView = fn_8014FB94(mp->dispDirectionCurrent);
            mp->directionWorld = mp->directionView;
            return EVT_RET_CONTINUE;
        }
    }

    s32 result = EVT_RET_BLOCK_WEAK;
    f32 target = fn_8014F9F4(270.0f - degrees);
    f32 step = (target - script->tempF[0]) / frames * fn_801213F4();
    mp->dispDirectionCurrent = fn_8014F9F4(mp->dispDirectionCurrent + step);
    script->tempF[1] += fn_801213F4();
    if (script->tempF[1] >= frames)
    {
        mp->dispDirectionCurrent = target;
        result = EVT_RET_CONTINUE;
    }
    else if (step == 0.0f || (step > 0.0f && mp->dispDirectionCurrent >= target) ||
             (step < 0.0f && mp->dispDirectionCurrent <= target))
    {
        mp->dispDirectionCurrent = target;
    }
    mp->dispDirectionTarget = mp->dispDirectionCurrent;
    mp->directionView = fn_8014FB94(mp->dispDirectionCurrent);
    mp->directionWorld = mp->directionView;
    return result;
}

s32 evt_mario_get_direction_view(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    evtSetFloat(script, args[0], mp->directionView);
    return EVT_RET_CONTINUE;
}

static inline void faceAngle(MarioWork * mp, f32 angle, bool checkTarget)
{
    angle = fn_8014F9F4(angle - mp->unknown_0x170);
    if (!checkTarget || __fabsf(mp->dispDirectionTarget - (angle < 180.0f ? 180.0f : 0.0f)) > 1.0f)
    {
        mp->dispDirectionTarget = angle < 180.0f ? 180.0f : 0.0f;
        mp->directionWorld = fn_8014FB94(mp->dispDirectionTarget);
        mp->directionView = mp->directionWorld;
    }
}

s32 evt_mario_face_npc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    MarioWork * mp = marioGetPtr();
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (!npc)
        return EVT_RET_CONTINUE;
    f32 angle = angleABf(mp->position.x, mp->position.z, npc->position.x, npc->position.z);
    faceAngle(mp, angle, false);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face_coords(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    MarioWork * mp = marioGetPtr();
    f32 angle = angleABf(mp->position.x, mp->position.z, x, z);
    faceAngle(mp, angle, false);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_adjust_move_dir(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    marioAdjustMoveDir();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_face_away(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mp = marioGetPtr();
    if (marioCheck3d() == 1)
    {
        marioAdjustMoveDir();
        mp->directionView = 90.0f;
        mp->directionWorld = 90.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_disp_direction(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    f32 direction = evtGetFloat(script, script->pCurData[0]);
    MarioWork * mp = marioGetPtr();
    mp->dispDirectionTarget = reviseAngle(direction);
    mp->dispDirectionCurrent = mp->dispDirectionTarget;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_disp_direction(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    evtSetFloat(script, args[0], mp->dispDirectionCurrent);
    return EVT_RET_CONTINUE;
}

s32 fn_800F00B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    Vec3 target = {x, y, z};
    fn_8012C76C(&target);
    return EVT_RET_CONTINUE;
}

s32 fn_800F0138(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_8012C79C();
    return EVT_RET_CONTINUE;
}

s32 evt_mario_walk_to(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    s32 msec = evtGetValue(script, args[2]);
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        f32 frames = 60.0f * msec / 1000.0f;
        f32 distance = distABf(mp->position.x, mp->position.z, x, z);
        f32 angle = angleABf(mp->position.x, mp->position.z, x, z);
        if (!(msec > 0))
            __assert2(__FILE__, 689, "msec > 0",
                      "MARIO_MOVE_POS() の時間がおかしい");
        fn_80150050(frames, angle, distance / frames);
    }
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_pos_change(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    f32 speed = evtGetFloat(script, args[2]);
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        f32 distance = distABf(mp->position.x, mp->position.z, x, z);
        f32 angle = angleABf(mp->position.x, mp->position.z, x, z);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f))
            __assert2(__FILE__, 714, "v > 0.0f",
                      "MARIO_MOVE_POS2() の速度がおかしい");
        fn_80150050(distance / v, angle, v);
    }
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_800F0408(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 speed = evtGetFloat(script, args[3]);
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        Vec3 target = {x, y, z};
        f32 distance = distABf(mp->position.x, mp->position.z, x, z);
        f32 angle = angleABf(mp->position.x, mp->position.z, x, z);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f))
            __assert2(__FILE__, 776, "v > 0.0f",
                      "MARIO_MOVE_POS2() の速度がおかしい");
        // US0 also performs the planar calls above before projecting both positions.
        Vec3 from, to;
        marioGravityDotProduct(&mp->position, &from);
        marioGravityDotProduct(&target, &to);
        distance = distABf(from.x, from.z, to.x, to.z);
        angle = angleABf(from.x, from.z, to.x, to.z);
        fn_80150050(distance / v, angle, v);
    }
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_800F05A4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    s32 msec = evtGetValue(script, args[2]);
    s32 mode = evtGetValue(script, args[3]);
    MarioWork * mp = marioGetPtr();
    f32 lookX, lookZ;
    if (mode == 0)
    {
        lookX = evtGetFloat(script, args[4]);
        lookZ = evtGetFloat(script, args[5]);
    }
    else
    {
        const char * name = (const char *) evtGetValue(script, args[4]);
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        lookX = npc->position.x;
        lookZ = npc->position.z;
    }
    if (isFirstCall)
    {
        f32 frames = 60.0f * msec / 1000.0f;
        f32 distance = distABf(mp->position.x, mp->position.z, x, z);
        f32 angle = angleABf(mp->position.x, mp->position.z, x, z);
        if (!(msec > 0))
            __assert2(__FILE__, 824, "msec > 0",
                      "MARIO_MOVE_POS_LOOK() の時間がおかしい");
        fn_80150050(frames, angle, distance / frames);
        mp->flags |= MARIO_FLAG_MOVE_LOOK;
    }
    mp->directionWorld = angleABf(mp->position.x, mp->position.z, lookX, lookZ);
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return EVT_RET_BLOCK_WEAK;
    f32 angle = angleABf(mp->position.x, mp->position.z, lookX, lookZ);
    faceAngle(mp, angle, true);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_walk_back_from_pos(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    f32 speed = evtGetFloat(script, args[2]);
    s32 mode = evtGetValue(script, args[3]);
    MarioWork * mp = marioGetPtr();
    f32 lookX, lookZ;
    if (mode == 0)
    {
        lookX = evtGetFloat(script, args[4]);
        lookZ = evtGetFloat(script, args[5]);
    }
    else
    {
        const char * name = (const char *) evtGetValue(script, args[4]);
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        lookX = npc->position.x;
        lookZ = npc->position.z;
    }
    if (isFirstCall)
    {
        f32 distance = distABf(mp->position.x, mp->position.z, x, z);
        f32 angle = angleABf(mp->position.x, mp->position.z, x, z);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f))
            __assert2(__FILE__, 884, "v > 0.0f",
                      "MARIO_MOVE_POS_LOOK2() の速度がおかしい");
        fn_80150050(distance / v, angle, v);
        mp->flags |= MARIO_FLAG_MOVE_LOOK;
    }
    mp->directionWorld = angleABf(mp->position.x, mp->position.z, lookX, lookZ);
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return EVT_RET_BLOCK_WEAK;
    f32 angle = angleABf(mp->position.x, mp->position.z, lookX, lookZ);
    faceAngle(mp, angle, true);
    return EVT_RET_CONTINUE;
}

static inline void advanceJumpXZ(MarioWork * mp, Vec3 * delta, f32 * sine, f32 * cosine)
{
    f32 speed = mp->xzSpeed * fn_801213F4();
    sincosf(mp->directionView, sine, cosine);
    PSVECScale(&mp->gravUnitRight, delta, speed * *sine);
    PSVECAdd(&mp->position, delta, &mp->position);
    PSVECScale(&mp->gravUnitForward, delta, speed * *cosine);
    PSVECAdd(&mp->position, delta, &mp->position);
}

static inline void clearEventJump(MarioWork * mp)
{
    marioClearJumpPara(&mp->jumpFallPara);
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->xzSpeed = 0.0f;
    mp->xzSpeedFactor = 0.0f;
}

s32 fn_800F0A80(f32 speedY)
{
    MarioWork * mp = marioGetPtr();
    Vec3 pos, floor, start;
    Vec3 contact, delta;
    f32 out1, out2;
    HitObj * hit = fn_8013435C(&contact, &out1, &out2, speedY, speedY);
    if (hit != NULL)
    {
        marioGravityDotProduct(&mp->position, &pos);
        marioGravityDotProduct(&contact, &floor);
        if (pos.y + speedY <= floor.y)
        {
            marioClearJumpPara(&mp->jumpFallPara);
            mp->hitObjRide = hit;
            pos.y = floor.y;
            marioApplyGravity(&pos, &mp->position);
            mp->flags &= ~0xf0000;
            marioGravityDotProduct(&mp->lastJumpStartEndPos, &start);
            mp->jumpDistanceXZ = distABf(pos.x, pos.z, start.x, start.z);
            mp->airTimer = 0.0f;
            mp->jumpPeakAirTime = 0.0f;
            mp->flags &= ~0x80;
            return 1;
        }
    }
    else
    {
        PSVECScale(&mp->gravUnitUp, &delta, speedY);
        PSVECAdd(&mp->position, &delta, &mp->position);
    }
    return 0;
}

s32 evt_mario_jump_to(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 height = evtGetFloat(script, args[3]);
    s32 msec = evtGetValue(script, args[4]);
    MarioWork * mp = marioGetPtr();
    f32 frames = 60.0f * msec / 1000.0f;
    if (isFirstCall)
        script->tempS[0] = 0;
    if (height <= -1000.0f)
        height = 20.0f;
    if (script->tempS[0] > 0 && mp->motionId != MOT_JUMP_EVT)
        return EVT_RET_CONTINUE;

    Vec3 target = { x, y, z };
    Vec3 pos, dest, delta;
    f32 sine, cosine;
    switch (script->tempS[0])
    {
        case 0:
        {
            marioChgMot(MOT_JUMP_EVT);
            marioGravityDotProduct(&mp->position, &pos);
            marioGravityDotProduct(&target, &dest);
            f32 distance = distABf(pos.x, pos.z, dest.x, dest.z);
            if (distance < 0.01f)
                mp->xzSpeed = 0.0f;
            else
            {
                mp->xzSpeed = distance / frames;
                mp->directionView = angleABf(pos.x, pos.z, dest.x, dest.z);
                mp->directionWorld = mp->directionView;
            }
            f32 halfTime = 0.5f * frames;
            f32 dy = dest.y - pos.y;
            if (dy > 1.0f)
                height = dy + mp->hitboxHeight;
            f32 accel = (height + height) / (halfTime * halfTime - halfTime);
            marioSetJumpParaDirect(accel * halfTime, -accel, 0.0f, 0.0f);
            script->tempS[0]++;
            break;
        }
        case 1:
            advanceJumpXZ(mp, &delta, &sine, &cosine);
            fn_80143A04(&mp->jumpFallPara);
            if (mp->jumpFallPara.jumpFallPhase >= mp->jumpFallPara.maxJumpFallPhase ||
                mp->jumpFallPara.speedY <= 0.0f)
            {
                marioGravityDotProduct(&mp->position, &pos);
                marioGravityDotProduct(&target, &dest);
                f32 halfTime = 0.5f * frames;
                f32 dy = dest.y - pos.y;
                f32 accel = (dy + dy) / (halfTime * halfTime - halfTime);
                if (accel >= 0.0f)
                    accel = -0.1f;
                marioSetJumpParaDirect(0.0f, accel, 0.0f, 0.0f);
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                script->tempS[0]++;
            }
            else
            {
                PSVECScale(&mp->gravUnitUp, &delta, mp->jumpFallPara.speedY);
                PSVECAdd(&mp->position, &delta, &mp->position);
            }
            break;
        case 2:
            advanceJumpXZ(mp, &delta, &sine, &cosine);
            fn_801437E8(&mp->jumpFallPara);
            if (fn_800F0A80(mp->jumpFallPara.speedY))
            {
                clearEventJump(mp);
                marioChgMot(MOT_STAY);
                return EVT_RET_CONTINUE;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_mario_jump_to2(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 height = evtGetFloat(script, args[3]);
    s32 msec = evtGetValue(script, args[4]);
    MarioWork * mp = marioGetPtr();
    f32 frames = 60.0f * msec / 1000.0f;
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        script->tempF[1] = 0.0f;
    }
    if (height <= -1000.0f)
        height = 20.0f;
    if (script->tempS[0] > 0 && mp->motionId != MOT_JUMP_EVT)
        return EVT_RET_CONTINUE;

    Vec3 target = { x, y, z };
    Vec3 pos, dest, delta;
    f32 sine, cosine;
    switch (script->tempS[0])
    {
        case 0:
        {
            marioChgMot(MOT_JUMP_EVT);
            marioGravityDotProduct(&mp->position, &pos);
            marioGravityDotProduct(&target, &dest);
            f32 distance = distABf(pos.x, pos.z, dest.x, dest.z);
            if (distance < 0.01f)
                mp->xzSpeed = 0.0f;
            else
            {
                mp->xzSpeed = distance / frames;
                mp->directionView = angleABf(pos.x, pos.z, dest.x, dest.z);
                mp->directionWorld = mp->directionView;
            }
            f32 halfTime = 0.5f * frames;
            f32 dy = dest.y - pos.y;
            if (dy > 1.0f)
                height = dy + mp->hitboxHeight;
            f32 accel = (height + height) / (halfTime * halfTime - halfTime);
            marioSetJumpParaDirect(accel * halfTime, -accel, 0.0f, 0.0f);
            script->tempS[0]++;
            break;
        }
        case 1:
            advanceJumpXZ(mp, &delta, &sine, &cosine);
            fn_80143A04(&mp->jumpFallPara);
            if (mp->jumpFallPara.jumpFallPhase >= mp->jumpFallPara.maxJumpFallPhase ||
                mp->jumpFallPara.speedY <= 0.0f)
            {
                marioGravityDotProduct(&mp->position, &pos);
                marioGravityDotProduct(&target, &dest);
                f32 halfTime = 0.5f * frames;
                f32 dy = dest.y - pos.y;
                f32 accel = (dy + dy) / (halfTime * halfTime - halfTime);
                if (accel >= 0.0f)
                    accel = -0.1f;
                marioSetJumpParaDirect(0.0f, accel, 0.0f, 0.0f);
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                script->tempS[0]++;
            }
            else
            {
                PSVECScale(&mp->gravUnitUp, &delta, mp->jumpFallPara.speedY);
                PSVECAdd(&mp->position, &delta, &mp->position);
                script->tempF[1] += mp->jumpFallPara.speedY;
            }
            break;
        case 2:
            advanceJumpXZ(mp, &delta, &sine, &cosine);
            fn_801437E8(&mp->jumpFallPara);
            if (fn_800F0A80(mp->jumpFallPara.speedY))
            {
                clearEventJump(mp);
                marioChgMot(MOT_STAY);
                return EVT_RET_CONTINUE;
            }
            f32 offset = script->tempF[1] + mp->jumpFallPara.speedY;
            if (offset <= 0.0f)
            {
                PSVECScale(&mp->gravUnitUp, &delta, -offset);
                PSVECAdd(&mp->position, &delta, &mp->position);
                clearEventJump(mp);
                if (mp->miscFlags & 0x100)
                    fn_80112AC8();
                else
                    marioChgMot(MOT_STAY);
                return EVT_RET_CONTINUE;
            }
            script->tempF[1] = offset;
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_800F14DC
// NOT_DECOMPILED fn_800F15D0

s32 func_800f1810(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (marioKeyOffChk())
        return EVT_RET_BLOCK_WEAK;
    if (marioCtrlOffChk())
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F16B0

s32 evt_mario_set_pose(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 time = evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    mp->curPoseName = name;
    mp->poseTime = (s16) time;
    mp->trigFlags |= MARIO_TRIG_FLAG_POSE_CHANGED;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_wait_anim(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mp = marioGetPtr();
    if (mp->trigFlags & MARIO_TRIG_FLAG_POSE_CHANGED)
        return EVT_RET_BLOCK_WEAK;
    if (!marioIsAnimFinished())
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F1860
// NOT_DECOMPILED fn_800F18A4
// NOT_DECOMPILED fn_800F1914
// NOT_DECOMPILED fn_800F1960
// NOT_DECOMPILED fn_800F1A00
// NOT_DECOMPILED fn_800F1A74
// NOT_DECOMPILED fn_800F1AE0
// NOT_DECOMPILED fn_800F1B64
// NOT_DECOMPILED fn_800F1BD8
// NOT_DECOMPILED fn_800F1C88
// NOT_DECOMPILED fn_800F1D08
// NOT_DECOMPILED fn_800F1D88
// NOT_DECOMPILED fn_800F1DF4
// NOT_DECOMPILED fn_800F1EA4
// NOT_DECOMPILED fn_800F1EAC
// NOT_DECOMPILED fn_800F1EC4
// NOT_DECOMPILED fn_800F2060
// NOT_DECOMPILED fn_800F2134
// NOT_DECOMPILED fn_800F215C
// NOT_DECOMPILED evt_mario_fairy_reset

s32 evt_mario_swim_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 on = evtGetValue(script, script->pCurData[0]);
    MarioWork * mp = marioGetPtr();
    if (on)
        mp->miscFlags |= MARIO_MISC_FLAG_WATER;
    else
        mp->miscFlags &= ~MARIO_MISC_FLAG_WATER;
    return EVT_RET_CONTINUE;
}

s32 func_800f24d8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = NULL;
    MarioWork * mp = marioGetPtr();
    if (mp->hitObjRide != NULL)
        name = hitGetName(mp->hitObjRide);
    evtSetValue(script, args[0], (s32) name);
    return EVT_RET_CONTINUE;
}

s32 func_800f2544(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = NULL;
    MarioWork * mp = marioGetPtr();
    if (mp->hitObjUnder != NULL)
        name = hitGetName(mp->hitObjUnder);
    evtSetValue(script, args[0], (s32) name);
    return EVT_RET_CONTINUE;
}

s32 evt_set_gravity(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    marioSetGravity(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_get_gravity(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], marioGetGravity());
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F237C
// NOT_DECOMPILED fn_800F23CC
// NOT_DECOMPILED fn_800F2410
// NOT_DECOMPILED fn_800F2544
// NOT_DECOMPILED fn_800F26C4

s32 evt_mario_take_damage(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    u32 flags = (u32) evtGetValue(script, args[4]);
    s32 damage = evtGetValue(script, args[5]);
    // US0 calls the getter before dispatching even though it ignores the result.
    marioGetPtr();
    switch (type)
    {
        case 1:
            marioTakeDamage(NULL, 0, 1);
            break;
        case 2:
            marioTakeDamage(NULL, flags, damage);
            break;
        case 3:
        {
            Vec3 pos = {x, y, z};
            marioTakeDamage(&pos, flags, damage);
            break;
        }
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F2838
// NOT_DECOMPILED fn_800F2878
// NOT_DECOMPILED fn_800F2950
// NOT_DECOMPILED fn_800F29E8
// NOT_DECOMPILED fn_800F2A0C
// NOT_DECOMPILED fn_800F2A4C
// NOT_DECOMPILED fn_800F2AC4
// NOT_DECOMPILED fn_800F2B44
// NOT_DECOMPILED fn_800F2B80
// NOT_DECOMPILED fn_800F2BA4

s32 evt_mario_set_bottomless_cb(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioBottomlessCallback * cb = (MarioBottomlessCallback *) evtGetValue(script, args[0]);
    s32 arg = evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    mp->bottomlessCallback = cb;
    mp->bottomlessArg = arg;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_bottomless_cb(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    evtSetValue(script, args[0], (s32) mp->bottomlessCallback);
    evtSetValue(script, args[1], mp->bottomlessArg);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_anim_change_handler(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioAnimChangeHandler * animChangeHandler =
        (MarioAnimChangeHandler *) evtGetValue(script, script->pCurData[0]);
    marioGetPtr()->animChangeHandler = animChangeHandler;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F2CF8
// NOT_DECOMPILED fn_800F2D3C
// NOT_DECOMPILED fn_800F2DC4

s32 func_800f30bc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    u32 arg = (u32) evtGetValue(script, args[3]);
    Vec3 pos = {x, y, z};
    marioLockRespawnPos(&pos, arg);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F2EAC

s32 evt_mario_set_pane_boundaries(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioPaneBoundary * bounds = (MarioPaneBoundary *) evtGetValue(script, script->pCurData[0]);
    marioSetPaneBoundaries(bounds);
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_pane_for_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    Vec3 pos = {x, y, z};
    evtSetValue(script, args[3], marioGetPaneForPos(&pos));
    return EVT_RET_CONTINUE;
}

s32 evt_mario_set_pane(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 pane = evtGetValue(script, script->pCurData[0]);
    marioGetPtr()->pane = pane;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_pane_change_func(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioPaneChangeFunc * paneChangeFunc =
        (MarioPaneChangeFunc *) evtGetValue(script, script->pCurData[0]);
    marioGetPtr()->paneChangeFunc = paneChangeFunc;
    return EVT_RET_CONTINUE;
}

s32 evt_mario_get_pane_change_func(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    evtSetValue(script, args[0], (s32) mp->paneChangeFunc);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F3060
// NOT_DECOMPILED fn_800F3084

s32 evt_mario_check_3d(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], marioCheck3d());
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800F3100

s32 evt_mario_calc_damage_to_enemy(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 damageType = evtGetValue(script, args[0]);
    s32 tribeId = evtGetValue(script, args[1]);
    EvtVar result = args[2];
    evtSetValue(script, result, marioCalcDamageToEnemy(damageType, tribeId));
    return EVT_RET_CONTINUE;
}
}
