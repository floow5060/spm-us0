/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <evt_cmd.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/guide.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_sbr.h>
#include <spm/mot_walk.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

f32 fn_801132A0();
f32 fn_8014F884();
HitObj * fn_8013293C(Vec3 * pos, f32 * hitY);
void fn_80127500(Vec3 * pos, Vec3 * scale, f32 hitY, f32 height, u32 attributes);
extern f32 lbl_803E6BC8[4];
extern f32 lbl_803E6BD8[4];
extern f32 lbl_803E6BE8[4];
extern f32 lbl_803E6BF8[4];

static GuideWork work;

static inline f32 scaleFollowOffset(f32 amount, bool vertical)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_BG_MODE)
        amount = 0.4f * amount;
    if (mp->motionId == MOT_SHRINK || (mp->miscFlags & 0x4000))
        amount *= vertical ? mp->scale.y : mp->scale.x;
    return amount;
}
static GuideRunModeFunc * runModeMainFuncs[GUIDERunEnd] = {
    runMode0Main, runMode1Main, runMode2Main, runMode3Main, runMode4Main, runMode5Main
};

GuideWork * guideGetWork()
{
    return &work;
}

void guideInit()
{
    memset(&work, 0, sizeof(work));
    work.animPoseId = -1;
}

void guideReInit()
{
    GuideWork * wp = &work;
    MarioWork * mp = marioGetPtr();
    s32 flags = wp->flag0 & GUIDE_FLAG0_DISABLE;
    s32 poseId = wp->animPoseId;
    memset(wp, 0, sizeof(work));
    wp->flag0 = (u16) (flags | 1);
    if (poseId < 0)
    {
        if (evtGetValue(NULL, GSW(0)) <= 421)
            poseId = animPoseEntry("FRY_infom", 2);
        else
            poseId = animPoseEntry("FRY_info2", 2);
    }
    else
    {
        AnimPoseData * data = animPoseGetAnimBaseDataPtr(poseId);
        if (evtGetValue(NULL, GSW(0)) <= 421)
        {
            if (strcmp(data->modelName, "FRY_info2") == 0)
            {
                animPoseRelease(poseId);
                poseId = animPoseEntry("FRY_infom", 2);
            }
        }
        else if (strcmp(data->modelName, "FRY_infom") == 0)
        {
            animPoseRelease(poseId);
            poseId = animPoseEntry("FRY_info2", 2);
        }
    }
    wp->animPoseId = poseId;
    wp->cameraId = CAM_ID_3D;
    if (mp->miscFlags & 0x4000)
    {
        Vec3 scale = {0.1f, 0.1f, 0.1f};
        wp->scale = scale;
    }
    else
    {
        Vec3 scale = {1.0f, 1.0f, 1.0f};
        wp->scale = scale;
    }
    guideEnterRunMode(2);
    guideSetAnim("S_2");
}

void guideMain()
{
    GuideWork * wp = &work;
    MarioWork * mp = marioGetPtr();
    if (!(mp->flags & 1))
        return;
    if (!fn_80121328())
        return;
    if (spmarioGetSystemLevel() != 0)
    {
        bool paused = false;
        if (wp->runMode != 5)
            paused = true;
        else if (wp->flag0 & 0x8000)
            paused = true;
        if (paused)
        {
            guideDispMain();
            work.prevPos = work.pos;
            return;
        }
    }

    fn_80120C20();
    runModeMainFuncs[wp->runMode](wp);
    if (wp->moveSpeed)
    {
        f32 angle = reviseAngle(wp->moveAngle - camGetPtr(CAM_ID_3D)->targetAngle);
        if (angle >= 190.0f && angle <= 350.0f)
            wp->targetAngle = 0.0f;
        else if (angle >= 10.0f && angle <= 170.0f)
            wp->targetAngle = 180.0f;
    }
    if (fabsf(wp->targetAngle - wp->angle) < 1.0f)
        wp->angle = wp->targetAngle;
    else
        wp->angle += 0.125f * (wp->targetAngle - wp->angle) * fn_801213F4();

    guideDispMain();
    work.prevPos = work.pos;
}

void guideDispMain()
{
    GuideWork * wp = &work;
    MarioWork * mp = marioGetPtr();
    if (wp->flag3 & 2)
    {
        wp->flag3 &= ~2;
        animPoseSetAnim(wp->animPoseId, wp->curAnimName, true);
    }
    animPoseMain(wp->animPoseId);
    if (!(wp->flag2 & 1))
    {
        Vec3 pos = wp->pos;
        PSMTX44MultVec(camGetPtr(mp->camId)->projMtx, &pos, &pos);
        f32 depth = 5000.0f * pos.z + 5000.0f;
        if (depth < 0.0f)
            depth = 0.0f;
        else if (depth > 10000.0f)
            depth = 10000.0f;
        depth *= -1.0f;
        dispEntry(wp->cameraId, 7, depth, guideDisp, wp);
    }

    wp->hit = fn_8013293C(&wp->pos, &wp->hitY);
    if (!(wp->flag2 & 1) && !(wp->flag0 & 0x200) && wp->hit != NULL &&
        !(mp->flags & MARIO_FLAG_BG_MODE))
    {
        f32 height = fn_80120EEC();
        fn_80127500(&wp->pos, &wp->scale, wp->hitY, height, hitGetAttr(wp->hit));
    }
}

static inline void rotateGuide(MarioWork * mp, Mtx34 rotation, f32 angle)
{
    if (mp->gravityType == MARIO_GRAVITY_UP)
    {
        PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
    }
    else if (mp->gravityType == MARIO_GRAVITY_LEFT)
    {
        Vec3 axis = {-1.0f, 0.0f, 0.0f};
        PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(angle));
    }
    else
    {
        PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
    }
}

void guideDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    GuideWork * wp = (GuideWork *) param;
    MarioWork * mp = marioGetPtr();
    Mtx34 scale, rotation, translation, model;
    model[0][0] = mp->gravUnitRight.x;
    model[1][0] = mp->gravUnitRight.y;
    model[2][0] = mp->gravUnitRight.z;
    model[0][1] = mp->gravUnitUp.x;
    model[1][1] = mp->gravUnitUp.y;
    model[2][1] = mp->gravUnitUp.z;
    model[0][2] = mp->gravUnitForward.x;
    model[1][2] = mp->gravUnitForward.y;
    model[2][2] = mp->gravUnitForward.z;
    model[0][3] = 0.0f;
    model[1][3] = 0.0f;
    model[2][3] = 0.0f;
    f32 size = marioGetScale();
    PSMTXScale(scale, size * wp->scale.x, size * wp->scale.y, size * wp->scale.z);
    PSMTXConcat(model, scale, model);

    f32 angle = fn_8014F9F4(wp->angle - mp->unknown_0x170 - 90.0f);
    if (wp->targetAngle == 0.0f)
        angle += 30.0f;
    else
        angle -= 30.0f;

    // US0 selects separate rotation paths in 2D and 3D, even though the axes agree.
    if (marioCheck3d() == 1)
    {
        if (mp->gravityType == MARIO_GRAVITY_UP)
        {
            PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
        }
        else if (mp->gravityType == MARIO_GRAVITY_LEFT)
        {
            Vec3 axis = {-1.0f, 0.0f, 0.0f};
            PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(angle));
        }
        else
        {
            PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
        }
    }
    else
    {
        if (mp->gravityType == MARIO_GRAVITY_UP)
        {
            PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
        }
        else if (mp->gravityType == MARIO_GRAVITY_LEFT)
        {
            Vec3 axis = {-1.0f, 0.0f, 0.0f};
            PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(angle));
        }
        else
        {
            PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
        }
    }
    PSMTXConcat(rotation, model, model);
    PSMTXTrans(translation, wp->pos.x, wp->pos.y, wp->pos.z);
    PSMTXConcat(translation, model, model);
    animPoseDrawMtx(wp->animPoseId, model, 1, 0.0f, 1.0f);
    animPoseDrawMtx(wp->animPoseId, model, 2, 0.0f, 1.0f);
    animPoseDrawMtx(wp->animPoseId, model, 3, 0.0f, 1.0f);
}

void runMode0Main(GuideWork * work)
{
    if (work->flag3 & 1)
    {
        work->flag3 &= ~1;
        guideSetAnim("Z_1");
    }
}

void runMode1Main(GuideWork * work)
{
    marioGetPtr();
    if (work->flag3 & 1)
    {
        work->flag3 &= ~1;
        work->moveSpeed = 0.0f;
        guideSetAnim("S_2");
    }
}

// Nonmatching. Horizontal and vertical pursuit use separate distance thresholds.
void runMode2Main(GuideWork * work)
{
    MarioWork * mp = marioGetPtr();
    f32 verticalSpeed, maxVerticalSpeed;
    f32 speed, maxSpeed;
    if (mp->motionId == MOT_SWIM)
    {
        f32 swim = fn_801132A0();
        f32 dash = marioGetDashSpd();
        if (dash > swim)
            swim = dash;
        speed = (0.1f + swim) * fn_801213F4();
    }
    else
    {
        speed = (0.1f + marioGetDashSpd()) * fn_801213F4();
    }
    maxSpeed = 15.0f * fn_801213F4();
    verticalSpeed = 4.0f * fn_801213F4();
    maxVerticalSpeed = 15.0f * fn_801213F4();
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        maxSpeed *= 0.4f;
        verticalSpeed *= 0.4f;
        maxVerticalSpeed *= 0.4f;
    }
    if (work->flag3 & 1)
    {
        work->flag3 &= ~1;
        work->flag0 &= ~4;
        work->moveSpeed = 0.0f;
        work->verticalStep = 0.0f;
    }

    Vec3 delta, pos, target, player;
    if (PSVECDistance(&work->pos, &work->followTarget) > 500.0f)
    {
        Vec3 offset;
        PSVECSubtract(&work->pos, &work->followTarget, &offset);
        PSVECNormalize(&offset, &offset);
        PSVECScale(&offset, &offset, 500.0f);
        PSVECAdd(&work->followTarget, &offset, &work->pos);
    }
    marioGravityDotProduct(&work->pos, &pos);
    marioGravityDotProduct(&work->followTarget, &target);
    marioGravityDotProduct(&mp->position, &player);

    if (work->flag0 & 4)
    {
        Vec3 goal;
        fn_80121170(&goal);
        f32 distance = PSVECDistance(&goal, &work->pos);
        if (distance < 0.5f)
            speed = 0.0f;
        else if (distance < 150.0f)
            speed = 0.5f + (0.5f * speed - 0.5f) * (distance - 0.5f) / 149.5f;
        if (speed)
        {
            if (distance <= speed)
            {
                work->moveSpeed = distance;
                work->moveAngle = angleABf(pos.x, pos.z, player.x, player.z);
                work->pos = goal;
            }
            else
            {
                work->moveSpeed = speed;
                work->moveAngle = angleABf(pos.x, pos.z, player.x, player.z);
                PSVECSubtract(&goal, &work->pos, &delta);
                PSVECNormalize(&delta, &delta);
                PSVECScale(&delta, &delta, work->moveSpeed);
                PSVECAdd(&work->pos, &delta, &work->pos);
            }
            if (work->moveSpeed > 0.5f + marioGetWalkSpd())
                guideSetAnim("R_1");
            else
                guideSetAnim("W_1");
        }
        else
        {
            work->moveSpeed = 0.0f;
            work->pos = goal;
            guideSetAnim("N_1");
        }
        if (strcmp(mp->curPoseName, "E_2") != 0)
            work->flag0 &= ~4;
        return;
    }

    f32 distance = distABf(pos.x, pos.z, target.x, target.z);
    f32 step;
    if (mp->xzSpeed > 0.0f)
    {
        if (distance < speed)
            step = distance;
        else if (distance < 150.0f)
            step = speed;
        else if (distance < 250.0f)
        {
            f32 speedRange = maxSpeed - speed;
            step = speed + speedRange * (distance - 150.0f) / 100.0f;
        }
        else
            step = maxSpeed;
    }
    else
    {
        if (distance <= 0.0f)
            step = 0.0f;
        else if (distance < 0.5f)
            step = 0.5f;
        else if (distance < 50.0f)
            step = 0.5f + (speed - 0.5f) * (distance - 0.5f) / 49.5f;
        else if (distance < 150.0f)
            step = speed;
        else if (distance < 250.0f)
        {
            f32 speedRange = maxSpeed - speed;
            step = speed + speedRange * (distance - 150.0f) / 100.0f;
        }
        else
            step = maxSpeed;
    }
    if (step > 0.0f)
    {
        if (distance <= step)
        {
            work->moveSpeed = distance;
            work->moveAngle = angleABf(pos.x, pos.z, player.x, player.z);
            pos.x = target.x;
            pos.z = target.z;
        }
        else
        {
            work->moveSpeed = step;
            work->moveAngle = angleABf(pos.x, pos.z, target.x, target.z);
            delta.x = (f32) sin(DEG_TO_RAD(work->moveAngle));
            delta.y = 0.0f;
            delta.z = -(f32) cos(DEG_TO_RAD(work->moveAngle));
            PSVECScale(&delta, &delta, work->moveSpeed);
            PSVECAdd(&pos, &delta, &pos);
        }
        if (work->moveSpeed > 0.5f + marioGetWalkSpd())
            guideSetAnim("R_1");
        else
            guideSetAnim("W_1");
    }
    else
    {
        work->moveSpeed = 0.0f;
        pos.x = target.x;
        pos.z = target.z;
        if (mp->curPoseName != NULL && strcmp(mp->curPoseName, "E_2") == 0)
            work->flag0 |= 4;
        else
            guideSetAnim("S_2");
    }

    bool settle = (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM) ?
        mp->unknown_0x1358 == 0.0f : mp->hitObjRide != NULL;
    f32 amount, gap, dy;
    dy = target.y - pos.y;
    gap = fabsf(dy);
    if (gap == 0.0f)
        amount = 0.0f;
    else if (gap < 1.0f)
        amount = 0.5f;
    else if (gap < 50.0f)
        amount = 0.5f + (verticalSpeed - 0.5f) * (gap - 1.0f) / 49.0f;
    else if (gap < 100.0f)
        amount = verticalSpeed;
    else if (gap < 250.0f)
    {
        f32 speedRange = maxVerticalSpeed - verticalSpeed;
        amount = verticalSpeed + speedRange * (gap - 100.0f) / 150.0f;
    }
    else
        amount = maxVerticalSpeed;

    if (settle)
    {
        if (fabsf(dy) > fabsf(work->verticalStep))
        {
            if (dy > 0.0f)
                work->verticalStep = amount;
            else if (dy < 0.0f)
                work->verticalStep = -amount;
            else
                work->verticalStep = 0.0f;
        }
        else
        {
            work->verticalStep = dy;
            work->flag0 |= 2;
        }
        pos.y += work->verticalStep;
    }
    else
    {
        if (dy > 0.0f)
            work->verticalStep = amount;
        else if (dy < 0.0f)
            work->verticalStep = -amount;
        else
            work->verticalStep = 0.0f;
        pos.y += work->verticalStep;
    }
    marioApplyGravity(&pos, &work->pos);
}

void runMode3Main(GuideWork * work)
{
    MarioWork * mp = marioGetPtr();
    if (work->flag3 & 1)
    {
        work->flag3 &= ~1;
        work->moveState = 0;
        work->moveSpeed = mp->dashSpeed;
        guideSetAnim("W_1");
    }

    f32 radius = 3.0f;
    f32 height = (5.0f + mp->baseHitboxHeight) * mp->scale.y;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        height = 0.4f * height;
    f32 sine, cosine;
    sincosf(180.0f + fn_8014FA28(mp->dispDirectionCurrent), &sine, &cosine);
    Vec3 target, offset, delta;
    PSVECScale(&mp->gravUnitRight, &offset, sine * radius);
    PSVECAdd(&mp->position, &offset, &target);
    PSVECScale(&mp->gravUnitUp, &offset, height);
    PSVECAdd(&target, &offset, &target);
    PSVECScale(&mp->gravUnitForward, &offset, cosine * radius);
    PSVECAdd(&target, &offset, &target);

    switch (work->moveState)
    {
        case 0:
        {
            f32 distance = PSVECDistance(&work->pos, &target);
            if (distance <= 2.0f)
            {
                work->pos = target;
                work->angle = reviseAngle(mp->dispDirectionCurrent);
                guideSetAnim("S_1");
                work->moveTimer = 0.0f;
                work->moveState++;
            }
            else
            {
                work->moveSpeed = 0.1f * distance;
                PSVECSubtract(&target, &work->pos, &delta);
                PSVECNormalize(&delta, &delta);
                PSVECScale(&delta, &delta, work->moveSpeed);
                PSVECAdd(&delta, &work->pos, &work->pos);
                work->moveAngle = angleABf(0.0f, 0.0f, PSVECDotProduct(&mp->gravUnitRight, &delta),
                                           PSVECDotProduct(&mp->gravUnitForward, &delta));
                work->angle = reviseAngle(270.0f - work->moveAngle);
            }
            break;
        }
        case 1:
            work->pos = target;
            work->angle = reviseAngle(mp->dispDirectionCurrent);
            work->moveTimer += fn_801213F4();
            if (work->moveTimer >= 600.0f)
                guideEnterRunMode(4);
            break;
    }
}

// Nonmatching. The original allocates the player and companion pointers differently.
void runMode4Main(GuideWork * work)
{
    MarioWork * mp = marioGetPtr();
    if (work->flag3 & 1)
    {
        work->flag3 &= ~1;
        guideSetAnim("W_1");
        work->orbitAngle = 0.0f;
        work->moveSpeed = 1.5f;
        work->moveState = 0;
    }

    work->orbitAngle += 1.5f * fn_801213F4();
    if (work->orbitAngle >= 360.0f)
        work->orbitAngle -= 360.0f;
    f32 radius = fn_80130D24();
    f32 height = (5.0f + mp->baseHitboxHeight) * mp->scale.y;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        height = 0.4f * height;
    if (radius > 20.0f)
        radius = 20.0f;
    f32 sine, cosine;
    sincosf(work->orbitAngle, &sine, &cosine);
    Vec3 target, delta, offset;
    PSVECScale(&mp->gravUnitRight, &offset, sine * radius);
    PSVECAdd(&mp->position, &offset, &target);
    PSVECScale(&mp->gravUnitUp, &offset, height);
    PSVECAdd(&target, &offset, &target);
    PSVECScale(&mp->gravUnitForward, &offset, cosine * radius);
    PSVECAdd(&target, &offset, &target);

    switch (work->moveState)
    {
        case 0:
        {
            f32 distance = PSVECDistance(&work->pos, &target);
            if (distance <= 5.0f)
            {
                work->pos = target;
                work->moveSpeed = 1.5f;
                work->moveAngle = reviseAngle(90.0f + work->orbitAngle);
                work->moveTimer = 0.0f;
                work->moveState++;
            }
            else
            {
                work->moveSpeed = 0.1f * distance;
                PSVECSubtract(&target, &work->pos, &delta);
                PSVECNormalize(&delta, &delta);
                PSVECScale(&delta, &delta, work->moveSpeed);
                PSVECAdd(&delta, &work->pos, &work->pos);
                work->moveAngle = angleABf(0.0f, 0.0f, PSVECDotProduct(&mp->gravUnitRight, &delta),
                                           PSVECDotProduct(&mp->gravUnitForward, &delta));
            }
            break;
        }
        case 1:
            work->pos = target;
            work->moveAngle = reviseAngle(90.0f + work->orbitAngle);
            work->moveTimer += fn_801213F4();
            if (work->moveTimer >= 600.0f)
                guideEnterRunMode(3);
            break;
    }
    work->angle = reviseAngle(270.0f - work->moveAngle + mp->unknown_0x170);
}

void runMode5Main(GuideWork * work)
{
    if (work->flag3 & 1)
    {
        work->flag3 &= ~1;
        if (work->moveSpeed > 0.5f + marioGetWalkSpd())
            guideSetAnim("R_1");
        else
            guideSetAnim("W_1");
    }
    Vec3 delta;
    PSVECScale(&work->moveDirection, &delta, work->moveSpeed * fn_801213F4());
    PSVECAdd(&work->pos, &delta, &work->pos);
    Vec3 direction;
    marioGravityDotProduct(&work->moveDirection, &direction);
    work->moveAngle = angleABf(0.0f, 0.0f, direction.x, direction.z);
    work->moveFrames -= fn_801213F4();
    if (work->moveFrames <= 0.0f)
    {
        work->moveFrames = 0.0f;
        work->moveSpeed = 0.0f;
        guideEnterRunMode(work->prevRunMode);
    }
}

f32 fn_80120B94()
{
    s32 character = marioGetPtr()->character;
    f32 height = lbl_803E6BD8[character] + 10.0f;
    return scaleFollowOffset(height, true);
}

void fn_80120C20()
{
    MarioWork * mp = marioGetPtr();
    GuideWork * wp = &work;
    s32 character = marioGetPtr()->character;
    f32 radius = 12.5f + (10.0f + lbl_803E6BC8[character]);
    radius += fn_801214E4();
    radius = scaleFollowOffset(radius, false);
    f32 height = fn_80120B94();
    if (radius + 0.5f * fn_80120EA4() > mp->unknown_0x22c)
    {
        if (mp->unknown_0x22c > 10.0f + fn_80120EA4())
            radius = mp->unknown_0x22c - 12.5f;
        else
        {
            radius = 5.0f;
            height = 10.0f + mp->baseHitboxHeight * mp->scale.y;
        }
        radius = scaleFollowOffset(radius, false);
        height = scaleFollowOffset(height, true);
    }
    f32 sine, cosine;
    sincosf(fn_8014F884(), &sine, &cosine);
    Vec3 target, pos;
    marioGravityDotProduct(&mp->position, &pos);
    target.x = pos.x + sine * radius;
    target.y = pos.y + height;
    target.z = pos.z + cosine * radius;
    marioApplyGravity(&target, &wp->followTarget);
}

f32 fn_80120EA4()
{
    MarioWork * mp = marioGetPtr();
    f32 size = 25.0f * work.scale.x;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        size = 0.4f * size;
    return size;
}

f32 fn_80120EEC()
{
    MarioWork * mp = marioGetPtr();
    f32 size = 25.0f * work.scale.y;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        size = 0.4f * size;
    return size;
}

void guideSetAnim(const char * name)
{
    GuideWork * wp = &work;
    if (wp->animChangeHandler != NULL)
        name = wp->animChangeHandler(name);
    if (wp->curAnimName == NULL || strcmp(wp->curAnimName, name) != 0)
    {
        wp->curAnimName = name;
        wp->flag3 |= 2;
    }
}

void guideEnterRunMode(s32 runMode)
{
    GuideWork * wp = &work;
    bool valid = 0 <= runMode && runMode < GUIDERunEnd;
    if (!valid)
        __assert(__FILE__, 1061, "0 <= runMode && runMode < GUIDERunEnd");
    if (wp->runMode != runMode)
    {
        if (wp->runMode != 5)
            wp->prevRunMode = wp->runMode;
        wp->runMode = runMode;
        wp->flag3 |= 1;
    }
}

void guideEnterRunMode1()
{
    guideEnterRunMode(1);
}

void guideEnterRunMode2()
{
    GuideWork * wp = &work;
    if (!(wp->flag0 & 0x100) && wp->runMode == 1)
        guideEnterRunMode(2);
}

void guideEnterRunMode5(f32 frames, f32 speed, Vec3 * direction)
{
    GuideWork * wp = &work;
    PSVECNormalize(direction, &wp->moveDirection);
    wp->moveSpeed = speed;
    wp->moveFrames = frames;
    guideEnterRunMode(5);
}

void fn_80121148(Vec3 * out)
{
    *out = work.followTarget;
}

void fn_8012116C()
{
    fn_80120C20();
}

void fn_80121170(Vec3 * out)
{
    MarioWork * mp = marioGetPtr();
    f32 radius = (mp->flags & 0x100000) ? 0.0f : lbl_803E6BE8[mp->character];
    f32 height = lbl_803E6BF8[mp->character];
    if (mp->miscFlags & 0x4000)
    {
        radius *= 0.1f;
        height *= 0.1f;
    }
    if (mp->miscFlags & 0x800000)
        height += PSVECDotProduct(&mp->gravUnitUp, &mp->modelTranslation);
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        radius = 0.4f * radius;
        height = 0.4f * height;
    }
    f32 sine, cosine;
    sincosf(180.0f + fn_8014FA28(mp->dispDirectionCurrent), &sine, &cosine);
    Vec3 offset;
    PSVECScale(&mp->gravUnitRight, &offset, sine * radius);
    PSVECAdd(&mp->position, &offset, out);
    PSVECScale(&mp->gravUnitUp, &offset, height);
    PSVECAdd(out, &offset, out);
    PSVECScale(&mp->gravUnitForward, &offset, cosine * radius);
    PSVECAdd(out, &offset, out);
}

bool guideCanSearch()
{
    GuideWork * wp = &work;
    if (!fn_80121328())
        return false;
    if (!(wp->flag0 & 0x100))
        return true;
    return false;
}

bool fn_80121328()
{
    GuideWork * wp = &work;
    if (!(wp->flag0 & 1))
        return false;
    if (!(wp->flag0 & GUIDE_FLAG0_DISABLE))
        return true;
    return false;
}

void fn_80121358()
{
    GuideWork * wp = &work;
    if (guideCanSearch())
        wp->flag3 |= 4;
}

}
