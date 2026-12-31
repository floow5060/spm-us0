#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/item_data.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>
#include <spm/mario_hit.h>
#include <spm/mario_sbr.h>
#include <spm/guide.h>
#include <spm/mot_walk.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/mario.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/fairy.h>

extern "C" {

f32 fn_801132A0();
s32 fn_8016BAC0();
HitObj * fn_8013293C(Vec3 * pos, f32 * hitY);
s32 fn_80127500(Vec3 * pos, Vec3 * scale, f32 hitY, f32 height, u32 attributes);
void fn_800374C8(s32 id, u8 value);
f32 fn_8014F884();
void fn_8011B1AC(FairyEntry * fairy, FairyEntry * prev);
void fn_8011BA7C(FairyEntry * fairy);
void fn_8011BEC4(FairyEntry * fairy);
void fn_8011D9BC(FairyEntry * fairy);

extern const char * lbl_803E6B68[2];
extern f32 lbl_803E6B70[4];
extern f32 lbl_803E6B80[4];
void fn_8011C458(FairyEntry * fairy, FairyEntry * previous);
void fn_8011CB30();
void fn_8011DB4C();
void fn_8011EC44(s32 extraNo);
void fn_8012CE38();
f32 fn_8011C960();
f32 fn_8011C9E4();
void fn_8011CE98();
void fn_8011CF3C();
f32 fn_8011E878(FairyEntry * fairy);
f32 fn_8011E8C4(FairyEntry * fairy);
void fn_8011E940();
void fn_8011EA00(FairyEntry * fairy, f32 frames, Vec3 * target);
bool fn_8011EAD8(FairyEntry * fairy);
void fn_8011EEFC();
void fn_8011EFA8();
void fn_8011EFBC();

static FairyWork work;

static inline f32 fairySpacing(bool first)
{
    MarioWork * mp = marioGetPtr();
    f32 spacing;
    if (first)
        spacing = 15.0f + (40.0f + lbl_803E6B70[mp->character]);
    else
        spacing = 40.0f;
    spacing += fn_801214E4();
    mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_BG_MODE)
        spacing = 0.4f * spacing;
    if (mp->motionId == MOT_SHRINK || (mp->miscFlags & 0x4000))
        spacing *= mp->scale.x;
    return spacing;
}

static inline f32 scaleFairyHeight(f32 amount)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_BG_MODE)
        amount = 0.4f * amount;
    if (mp->motionId == MOT_SHRINK || (mp->miscFlags & 0x4000))
        amount *= mp->scale.y;
    return amount;
}

static inline f32 spacingToFairy(s32 index)
{
    f32 spacing = fairySpacing(true);
    if (index > 0)
        spacing += index * fairySpacing(false);
    return spacing;
}

static inline f32 fairyWidth(s32 index)
{
    FairyEntry * fairy = fairyIdToPtr(index);
    if (fairy == NULL)
        return 0.0f;
    return fn_8011E878(fairy);
}

void fn_8011B1AC(FairyEntry * fairy, FairyEntry * prev)
{
    MarioWork * mp = marioGetPtr();
    GuideWork * guide = guideGetWork();
    f32 speed, verticalSpeed, maxVerticalSpeed, maxSpeed;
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
    if (fairy->flag2 & 1)
    {
        fairy->flag2 &= ~1;
        fairy->moveSpeed = 0.0f;
        fairy->verticalStep = 0.0f;
        fairy->flag0 &= ~8;
        fairy->flag0 |= 0x20;
    }

    Vec3 delta, pos, target, player, guidePos, prevPos;
    if (PSVECDistance(&fairy->position, &fairy->unknown_0x60) > 500.0f)
    {
        Vec3 offset;
        PSVECSubtract(&fairy->position, &fairy->unknown_0x60, &offset);
        PSVECNormalize(&offset, &offset);
        PSVECScale(&offset, &offset, 500.0f);
        PSVECAdd(&fairy->unknown_0x60, &offset, &fairy->position);
    }
    marioGravityDotProduct(&fairy->position, &pos);
    marioGravityDotProduct(&fairy->unknown_0x60, &target);
    marioGravityDotProduct(&mp->position, &player);

    marioGravityDotProduct(&guide->pos, &guidePos);
    if (prev != NULL)
        marioGravityDotProduct(&prev->position, &prevPos);

    f32 distance = distABf(pos.x, pos.z, target.x, target.z);
    f32 step;
    if (mp->xzSpeed > 0.0f)
    {
        if (distance < speed)
            step = distance;
        else if (distance < 250.0f)
            step = speed;
        else if (distance < 350.0f)
        {
            f32 speedRange = maxSpeed - speed;
            step = speed + speedRange * (distance - 250.0f) / 100.0f;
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
        else if (distance < 250.0f)
            step = speed;
        else if (distance < 350.0f)
        {
            f32 speedRange = maxSpeed - speed;
            step = speed + speedRange * (distance - 250.0f) / 100.0f;
        }
        else
            step = maxSpeed;
    }
    if (step > 0.0f)
    {
        if (distance <= step)
        {
            fairy->moveSpeed = distance;
            fairy->moveAngle = angleABf(pos.x, pos.z, player.x, player.z);
            pos.x = target.x;
            pos.z = target.z;
        }
        else
        {
            fairy->moveSpeed = step;
            fairy->moveAngle = angleABf(pos.x, pos.z, target.x, target.z);
            delta.x = (f32) sin(DEG_TO_RAD(fairy->moveAngle));
            delta.y = 0.0f;
            delta.z = -(f32) cos(DEG_TO_RAD(fairy->moveAngle));
            PSVECScale(&delta, &delta, fairy->moveSpeed);
            PSVECAdd(&pos, &delta, &pos);
        }
        if (fairy->itemId == ITEM_ID_FAIRY_SPIN_DASH && fn_8016BAC0() && mp->unknown_0x164 > 1.0f)
            fairySetAnim(fairy, "A_1");
        else if (fairy->moveSpeed > 0.5f + marioGetWalkSpd())
            fairySetAnim(fairy, "R_1");
        else
            fairySetAnim(fairy, "W_1");
    }
    else
    {
        fairy->moveSpeed = 0.0f;
        pos.x = target.x;
        pos.z = target.z;
        if (mp->curPoseName != NULL && strcmp(mp->curPoseName, "E_2") == 0)
        {
            if ((fairy->flag0 & 0x200) && (mp->miscFlags & MARIO_MISC_FLAG_LUVBI))
                fairySetAnim(fairy, "S_7");
            else
                fairySetAnim(fairy, "N_1");
        }
        else
            fairySetAnim(fairy, "S_1");
    }

    bool settle;
    if (prev != NULL)
        settle = prev->runMode == 2 ? (prev->flag0 & 8) != 0 : true;
    else if (guideCanSearch())
        settle = guide->runMode == 2 ? (guide->flag0 & 2) != 0 : true;
    else
        settle = mp->hitObjRide != NULL;

    f32 amount, gap, dy;
    if (settle)
        dy = target.y - pos.y;
    else if (prev != NULL)
        dy = prevPos.y - pos.y;
    else if (guideCanSearch())
        dy = guidePos.y - pos.y;
    else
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
        if (fabsf(dy) > fabsf(fairy->verticalStep))
        {
            if (dy > 0.0f)
                fairy->verticalStep = amount;
            else if (dy < 0.0f)
                fairy->verticalStep = -amount;
            else
                fairy->verticalStep = 0.0f;
        }
        else
        {
            fairy->verticalStep = dy;
            fairy->flag0 |= 8;
        }
        pos.y += fairy->verticalStep;
    }
    else
    {
        if (dy > 0.0f)
            fairy->verticalStep = amount;
        else if (dy < 0.0f)
            fairy->verticalStep = -amount;
        else
            fairy->verticalStep = 0.0f;
        pos.y += fairy->verticalStep;
    }
    marioApplyGravity(&pos, &fairy->position);
}

void fn_8011BA7C(FairyEntry * fairy)
{
    MarioWork * mp = marioGetPtr();
    if (fairy->flag2 & 1)
    {
        fairy->flag2 &= ~1;
        fairy->moveState = 0;
        fairy->moveTimer = 0.0f;
        fairy->moveStart = fairy->position;
        Vec3 delta;
        PSVECScale(&mp->gravUnitUp, &delta, fn_80130E40());
        PSVECAdd(&mp->position, &delta, &fairy->moveDest);
        fairySetAnim(fairy, "R_1");
    }

    switch (fairy->moveState)
    {
        case 0:
            fairy->moveTimer += fn_801213F4();
            if (fairy->moveTimer >= 45.0f)
            {
                fairy->position = fairy->moveDest;
                fairySetAnim(fairy, "A_1");
                fairy->moveState = 10;
            }
            else
            {
                f32 t = 0.001f * intplGetValue(11, 0.0f, 1000.0f,
                                               (s32) (100.0f * fairy->moveTimer), 4500);
                fairy->position.x = fairy->moveStart.x +
                                    t * (fairy->moveDest.x - fairy->moveStart.x);
                fairy->position.y = fairy->moveStart.y +
                                    t * (fairy->moveDest.y - fairy->moveStart.y);
                fairy->position.z = fairy->moveStart.z +
                                    t * (fairy->moveDest.z - fairy->moveStart.z);
            }
            break;
        case 10:
            // Wait until something else sets state 20.
            break;
        case 20:
            fairy->moveDest = fairy->moveStart;
            fairy->moveStart = fairy->position;
            fairy->moveTimer = 0.0f;
            fairy->moveState++;
            fairySetAnim(fairy, "R_1");
            break;
        case 21:
            fairy->moveTimer += fn_801213F4();
            if (fairy->moveTimer >= 45.0f)
            {
                fairy->position = fairy->unknown_0x60;
                fairyEnterRunMode(fairy, fairy->prevRunMode);
            }
            else
            {
                // Return to the current follow target.
                f32 t = 0.001f * intplGetValue(11, 0.0f, 1000.0f,
                                               (s32) (100.0f * fairy->moveTimer), 4500);
                fairy->position.x = fairy->moveStart.x +
                                    t * (fairy->unknown_0x60.x - fairy->moveStart.x);
                fairy->position.y = fairy->moveStart.y +
                                    t * (fairy->unknown_0x60.y - fairy->moveStart.y);
                fairy->position.z = fairy->moveStart.z +
                                    t * (fairy->unknown_0x60.z - fairy->moveStart.z);
            }
            break;
    }
}

void fn_8011BEC4(FairyEntry * fairy)
{
    if (fairy->flag2 & 1)
    {
        fairy->flag2 &= ~1;
        fairy->moveState = 0;
        fairy->moveTimer = 0.0f;
        fairy->moveStart = fairy->position;
        fairySetAnim(fairy, "R_1");
    }

    switch (fairy->moveState)
    {
        case 0:
            fairy->moveTimer += fn_801213F4();
            if (fairy->moveTimer >= 30.0f)
            {
                fairy->moveSpeed = 0.0f;
                fairy->position = fairy->moveDest;
                MarioWork * mp = marioGetPtr();
                Vec3 fairyPos, marioPos;
                marioGravityDotProduct(&fairy->position, &fairyPos);
                marioGravityDotProduct(&mp->position, &marioPos);
                f32 angle = angleABf(marioPos.x, marioPos.z, fairyPos.x, fairyPos.z);
                if (reviseAngle(angle - camGetPtr(CAM_ID_3D)->targetAngle) >= 180.0f)
                {
                    fairy->angle = 0.0f;
                    fairy->targetAngle = 0.0f;
                }
                else
                {
                    fairy->angle = 180.0f;
                    fairy->targetAngle = 180.0f;
                }
                fairySetAnim(fairy, "O_1");
                fairy->moveState = 10;
            }
            else
            {
                f32 t = 0.001f * intplGetValue(11, 0.0f, 1000.0f,
                                               (s32) (100.0f * fairy->moveTimer), 3000);
                fairy->position.x = fairy->moveStart.x +
                                    t * (fairy->moveDest.x - fairy->moveStart.x);
                fairy->position.y = fairy->moveStart.y +
                                    t * (fairy->moveDest.y - fairy->moveStart.y);
                fairy->position.z = fairy->moveStart.z +
                                    t * (fairy->moveDest.z - fairy->moveStart.z);
                fairy->moveSpeed = PSVECDistance(&fairy->position, &fairy->previousPosition);
            }
            break;
        case 10:
            if (fn_8011DFEC(fairy))
            {
                fairySetAnim(fairy, "O_2");
                fairy->moveState = 20;
            }
            break;
        case 20:
            // Wait until something else sets state 30.
            break;
        case 30:
            fairy->moveDest = fairy->moveStart;
            fairy->moveStart = fairy->position;
            fairy->moveTimer = 0.0f;
            fairy->moveState++;
            fairySetAnim(fairy, "R_1");
            break;
        case 31:
            fairy->moveTimer += fn_801213F4();
            if (fairy->moveTimer >= 30.0f)
            {
                fairy->moveSpeed = 0.0f;
                fairy->position = fairy->moveDest;
                fairyEnterRunMode(fairy, fairy->prevRunMode);
            }
            else
            {
                f32 t = 0.001f * intplGetValue(11, 0.0f, 1000.0f,
                                               (s32) (100.0f * fairy->moveTimer), 3000);
                fairy->position.x = fairy->moveStart.x +
                                    t * (fairy->moveDest.x - fairy->moveStart.x);
                fairy->position.y = fairy->moveStart.y +
                                    t * (fairy->moveDest.y - fairy->moveStart.y);
                fairy->position.z = fairy->moveStart.z +
                                    t * (fairy->moveDest.z - fairy->moveStart.z);
                fairy->moveSpeed = PSVECDistance(&fairy->position, &fairy->previousPosition);
            }
            break;
    }
}

void fn_8011C458(FairyEntry * fairy, FairyEntry * prev)
{
    MarioWork * mp = marioGetPtr();
    f32 spacing = fairySpacing(prev == NULL);
    f32 height = fn_8011C960();
    f32 sine, cosine;
    sincosf(fn_8014F884(), &sine, &cosine);

    Vec3 result;
    if (prev != NULL)
    {
        Vec3 base;
        marioGravityDotProduct(&prev->unknown_0x60, &base);
        f32 distance = spacingToFairy(1);
        f32 offset;
        if (distance + 0.5f * fairyWidth(1) > mp->unknown_0x22c)
        {
            offset = 40.0f;
            spacing = 0.0f;
            offset = scaleFairyHeight(offset);
        }
        else
            offset = 0.0f;
        result.x = base.x + sine * spacing;
        result.y = base.y + offset;
        result.z = base.z + cosine * spacing;
    }
    else if (spacing + 0.5f * fn_8011E878(fairy) > mp->unknown_0x22c)
    {
        Vec3 base;
        f32 radius, rise;
        if (guideCanSearch())
        {
            marioGravityDotProduct(&guideGetWork()->pos, &base);
            radius = 0.0f;
            rise = 25.0f;
        }
        else
        {
            marioGravityDotProduct(&mp->position, &base);
            radius = 5.0f;
            rise = 40.0f + mp->baseHitboxHeight * mp->scale.y;
        }
        rise = scaleFairyHeight(rise);
        result.x = base.x + sine * radius;
        result.y = base.y + rise;
        result.z = base.z + cosine * radius;
    }
    else
    {
        Vec3 base;
        marioGravityDotProduct(&mp->position, &base);
        result.x = base.x + sine * spacing;
        result.y = base.y + height;
        result.z = base.z + cosine * spacing;
    }
    marioApplyGravity(&result, &fairy->unknown_0x60);
}

FairyEntry * fairyIdToPtr(s32 id)
{
    FairyWork * frp = &work;
    if (frp->flags & 1)
        return NULL;
    if (id < 0 || id >= frp->num + frp->numExtra)
        return NULL;
    return &frp->entries[id];
}

void fn_8011C8A4(s32 id)
{
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        if (id == 0)
            fn_8011C458(fairy, NULL);
        else
            fn_8011C458(fairy, fairyIdToPtr(id - 1));
    }
}

f32 fn_8011C960()
{
    f32 height = lbl_803E6B80[marioGetPtr()->character];
    MarioWork * mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_BG_MODE)
        height = 0.4f * height;
    if (mp->motionId == MOT_SHRINK || (mp->miscFlags & 0x4000))
        height *= mp->scale.y;
    return height;
}

f32 fn_8011C9E4()
{
    FairyWork * frp = &work;
    s32 count = frp->num + frp->numExtra;
    if (count == 0)
        return 0.0f;
    return spacingToFairy(count - 1);
}

// Rebuild the selected Pixls after releasing their poses.
void fn_8011CB30()
{
    MarioWork * mp = marioGetPtr();
    FairyWork * frp = &work;
    FairyEntry * fairy = frp->entries;
    s32 i;
    for (i = 0; i < frp->num; i++, fairy++)
    {
        if (fairy->animPoseId >= 0)
        {
            animPoseRelease(fairy->animPoseId);
            fairy->animPoseId = -1;
        }
        if (fairy->paperPoseId >= 0)
        {
            animPaperPoseRelease(fairy->paperPoseId);
            fairy->paperPoseId = -1;
        }
    }

    u32 flags = mp->animPoseIds[fn_80125BBC()] != -1
                    ? animPoseGetMaterialFlag(mp->animPoseIds[fn_80125BBC()])
                    : 0;
    Vec3 scale;
    if (mp->miscFlags & 0x4000)
        scale = (Vec3) {0.1f, 0.1f, 0.1f};
    else
        scale = (Vec3) {1.0f, 1.0f, 1.0f};

    s32 count = pouchCountPixlsNotSelected(); // Counts entries with the selected flag.
    frp->num = 0;
    fairy = frp->entries;
    for (i = 0; i < count; i++)
    {
        fairy->flag0 = 0;
        fairyEnterRunMode(fairy, 2);
        fairy->unknown_0xcc = NULL;

        s32 itemId = pouchGetCurPixl();
        if (itemId != 0)
        {
            fairy->itemId = itemId;
            fairy->unknown_0x8 = 5;
            const char * poseName = itemDataTable[itemId].animPoseName;
            fairy->unknown_0x80 = scale;
            fairy->unknown_0x8c = (Vec3) {0.0f, 0.0f, 0.0f};
            fairy->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
            fairy->unknown_0xa4 = (Vec3) {0.0f, 0.0f, 0.0f};
            fairy->materialEvtColor = (GXColor) {255, 255, 255, 255};
            if (poseName != NULL)
            {
                fairy->animPoseId = animPoseEntry(poseName, 2);
                fairy->curAnimName = NULL;
                fairySetAnim(fairy, "S_1");
                animPoseSetMaterialFlagOn(fairy->animPoseId, flags);
            }
            fairy->animChangeHandler = NULL;
            frp->num++;
            SPM_ASSERT_(968, frp->num <= frp->max, "妖精のバッファが足りない")
            fairy++;
        }
    }
}

void fn_8011CE98()
{
    fn_8011DB4C();
}

void fairyInit()
{
    FairyWork * frp = &work;
    memset(frp, 0, sizeof(*frp));
    frp->max = 4;
    for (s32 i = 0; i < frp->max; i++)
    {
        frp->entries[i].animPoseId = -1;
        frp->entries[i].materialEvtColor = (GXColor) {255, 255, 255, 255};
        frp->entries[i].paperPoseId = -1;
    }
}

void fn_8011CF3C()
{
    fn_8011DB4C();
}

void fairyUpdate(FairyEntry * fairy, FairyEntry * prev)
{
    if (spmarioGetSystemLevel() != 0 && fairy->runMode != 4)
    {
        // At nonzero system levels only mode 4 continues to move.
        if (fairy->animPoseId >= 0 && !(fairy->flag0 & 1))
            animPoseMain(fairy->animPoseId);
        fn_8011D9BC(fairy);
        fairy->previousPosition = fairy->position;
        return;
    }

    fn_8011C458(fairy, prev);
    switch (fairy->runMode)
    {
        case 0:
            if (fairy->flag2 & 1)
            {
                fairy->flag2 &= ~1;
                fairy->moveSpeed = 0.0f;
                fairySetAnim(fairy, "Z_1");
            }
            break;
        case 1:
            if (fairy->flag2 & 1)
            {
                fairy->flag2 &= ~1;
                fairy->moveSpeed = 0.0f;
                fairySetAnim(fairy, "S_1");
            }
            break;
        case 2:
            fn_8011B1AC(fairy, prev);
            break;
        case 3:
            fn_8011BA7C(fairy);
            break;
        case 4:
        {
            if (fairy->flag2 & 1)
            {
                fairy->flag2 &= ~1;
                fairySetAnim(fairy, "R_1");
            }
            Vec3 direction, delta;
            PSVECScale(&fairy->moveDirection, &delta, fairy->moveSpeed * fn_801213F4());
            PSVECAdd(&fairy->position, &delta, &fairy->position);
            marioGravityDotProduct(&fairy->moveDirection, &direction);
            fairy->moveAngle = angleABf(0.0f, 0.0f, direction.x, direction.z);
            fairy->moveFrames -= fn_801213F4();
            if (fairy->moveFrames <= 0.0f)
            {
                fairy->moveFrames = 0.0f;
                fairyEnterRunMode(fairy, fairy->prevRunMode);
            }
            break;
        }
        case 5:
            fn_8011BEC4(fairy);
            break;
        case 6:
            if (fairy->unknown_0xcc != NULL)
                fairy->unknown_0xcc(fairy);
            break;
    }

    if (fairy->flag2 & 2)
    {
        fairy->flag2 &= ~2;
        if (fairy->animPoseId >= 0)
            animPoseSetAnim(fairy->animPoseId, fairy->curAnimName, true);
    }
    if (fairy->animPoseId >= 0 && !(fairy->flag0 & 1))
        animPoseMain(fairy->animPoseId);

    // Turn to the left or right side as seen from the 3D camera.
    if (fairy->moveSpeed)
    {
        f32 angle = reviseAngle(fairy->moveAngle - camGetPtr(CAM_ID_3D)->targetAngle);
        if (angle >= 190.0f && angle <= 350.0f)
            fairy->targetAngle = 0.0f;
        else if (angle >= 10.0f && angle <= 170.0f)
            fairy->targetAngle = 180.0f;
    }
    if (fabsf(fairy->targetAngle - fairy->angle) < 1.0f)
        fairy->angle = fairy->targetAngle;
    else
        fairy->angle += 0.125f * (fairy->targetAngle - fairy->angle) * fn_801213F4();

    fn_8011D9BC(fairy);
    fairy->previousPosition = fairy->position;
}

// NOT_DECOMPILED fairyMain

void fairyDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    FairyEntry * fairy = (FairyEntry *) param;
    MarioWork * mp = marioGetPtr();
    if (fairy->animPoseId == -1)
        return;

    // Start with the player's axes, which depend on the gravity.
    Mtx34 model, translation, scale, rotation;
    Vec3 pos, delta;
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
    PSMTXScale(scale, size * fairy->unknown_0x80.x, size * fairy->unknown_0x80.y,
               size * fairy->unknown_0x80.z);
    PSMTXConcat(model, scale, model);

    // Mirror depth for changes in facing and gravity.
    f32 facing = fn_8014F9F4(fairy->angle);
    bool reverse = facing >= 90.0f && facing <= 270.0f;
    PSMTXScale(scale, 1.0f, 1.0f, reverse ? -1.0f : 1.0f);
    PSMTXConcat(scale, model, model);
    if (marioCheck3d() == 1 &&
        (mp->gravityType == MARIO_GRAVITY_LEFT || mp->gravityType == MARIO_GRAVITY_RIGHT))
    {
        PSMTXScale(scale, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(scale, model, model);
    }
    if (fabsf(compAngle(0.0f, fn_8014F9F4(fairy->unknown_0x8c.y))) >= 90.0f)
    {
        PSMTXScale(scale, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(scale, model, model);
    }
    if (fabsf(compAngle(0.0f, reviseAngle(fairy->unknown_0x8c.x))) >= 90.0f)
    {
        PSMTXScale(scale, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(scale, model, model);
    }

    // Turn around the pivot point.
    PSMTXTrans(translation, -fairy->unknown_0x98.x, -fairy->unknown_0x98.y,
               -fairy->unknown_0x98.z);
    PSMTXConcat(translation, model, model);
    if (mp->gravityType == MARIO_GRAVITY_UP || mp->gravityType == MARIO_GRAVITY_LEFT)
        PSMTXRotAxisRad(rotation, &mp->gravUnitForward, DEG_TO_RAD(-fairy->unknown_0x8c.z));
    else
        PSMTXRotAxisRad(rotation, &mp->gravUnitForward, DEG_TO_RAD(fairy->unknown_0x8c.z));
    PSMTXConcat(rotation, model, model);
    PSMTXRotAxisRad(rotation, &mp->gravUnitRight, DEG_TO_RAD(fairy->unknown_0x8c.x));
    PSMTXConcat(rotation, model, model);

    f32 angle = fn_8014F9F4(fairy->angle - mp->unknown_0x170);
    if (marioCheck3d() == 1)
    {
        if (mp->gravityType == MARIO_GRAVITY_UP)
            PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
        else if (mp->gravityType == MARIO_GRAVITY_LEFT)
        {
            Vec3 axis = {-1.0f, 0.0f, 0.0f};
            PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(angle));
        }
        else
            PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
    }
    else
        PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(angle));
    PSMTXConcat(rotation, model, model);
    PSMTXRotAxisRad(rotation, &mp->gravUnitUp,
                    DEG_TO_RAD(fn_8014F9F4(fairy->unknown_0x8c.y)));
    PSMTXConcat(rotation, model, model);
    PSMTXTrans(translation, fairy->unknown_0x98.x, fairy->unknown_0x98.y,
               fairy->unknown_0x98.z);
    PSMTXConcat(translation, model, model);

    PSVECScale(&mp->gravUnitRight, &delta, fairy->unknown_0xa4.x);
    PSVECAdd(&fairy->position, &delta, &pos);
    PSVECScale(&mp->gravUnitUp, &delta, fairy->unknown_0xa4.y);
    PSVECAdd(&pos, &delta, &pos);
    PSVECScale(&mp->gravUnitForward, &delta, fairy->unknown_0xa4.z);
    PSVECAdd(&pos, &delta, &pos);
    PSMTXTrans(translation, pos.x, pos.y, pos.z);
    PSMTXConcat(translation, model, model);

    if ((fairy->flag0 & 4) && marioCheck3d() == 0)
        GXSetZScaleOffset(0.1f, 0.0f);
    animPoseDrawMtx(fairy->animPoseId, model, 1, 0.0f, 1.0f);
    animPoseDrawMtx(fairy->animPoseId, model, 2, 0.0f, 1.0f);
    animPoseDrawMtx(fairy->animPoseId, model, 3, 0.0f, 1.0f);
    if ((fairy->flag0 & 4) && marioCheck3d() == 0)
        GXSetZScaleOffset(1.0f, 0.0f);
}

void fn_8011D9BC(FairyEntry * fairy)
{
    MarioWork * mp = marioGetPtr();
    if (fairy->flag0 & 2)
        return;
    if (fairy->animPoseId == -1)
        return;

    Vec3 pos;
    pos.x = fairy->position.x;
    pos.y = fairy->position.y;
    pos.z = fairy->position.z;
    PSMTX44MultVec(camGetPtr(CAM_ID_3D)->projMtx, &pos, &pos);
    f32 depth = 5000.0f * pos.z + 5000.0f;
    if (depth < 0.0f)
        depth = 0.0f;
    else if (depth > 10000.0f)
        depth = 10000.0f;
    depth *= -1.0f;
    if (fairy->materialEvtColor.a < 255)
        dispEntry((s32) fairy->unknown_0x8, 10, depth, fairyDisp, fairy);
    else
        dispEntry((s32) fairy->unknown_0x8, 7, depth, fairyDisp, fairy);

    fairy->hit = fn_8013293C(&fairy->position, &fairy->hitY);
    if (!(fairy->flag0 & 0x400) && fairy->hit != NULL && !(mp->flags & MARIO_FLAG_BG_MODE) &&
        fairy->materialEvtColor.a != 0)
    {
        f32 height = fn_8011E8C4(fairy);
        s32 shadow = fn_80127500(&fairy->position, &fairy->unknown_0x80, fairy->hitY, height,
                                 hitGetAttr(fairy->hit));
        fn_800374C8(shadow, fairy->materialEvtColor.a);
    }
}

// Preserve the extra follower across the Pixl refresh.
void fn_8011DB4C()
{
    MarioWork * mp = marioGetPtr();
    FairyWork * frp = &work;
    if (fairyItemIdToPtr(ITEM_ID_FAIRY_SLIT) != NULL &&
        !pouchCheckPixlSelected(ITEM_ID_FAIRY_SLIT) && mp->animPoseIds[7] != -1)
    {
        animPoseRelease(mp->animPoseIds[7]);
        mp->animPoseIds[7] = -1;
    }

    // A valid extra index also indicates that the saved state is available.
    s32 extraNo;
    FairyRunFunc * runFunc;
    s32 runMode;
    Vec3 position;
    f32 angle;
    if (frp->numExtra > 0)
    {
        // US0 assumes followers are enabled when restoring an extra entry.
        FairyEntry * extra = fairyGetExtra();
        extraNo = frp->extraNo;
        position = extra->position;
        runMode = extra->runMode;
        runFunc = extra->unknown_0xcc;
        angle = extra->targetAngle;
        fn_8011EEFC();
    }
    else
        extraNo = -1;

    fn_8011CB30();

    if (extraNo != -1)
    {
        fn_8011EC44(extraNo);
        FairyEntry * extra = fairyGetExtra();
        fairyEnterRunMode(extra, runMode);
        extra->unknown_0xcc = runFunc;
        extra->position = position;
        extra->angle = angle;
        extra->targetAngle = angle;
        extra->moveAngle = fn_8014FB94(angle);
    }

    if (pouchCheckPixlSelected(ITEM_ID_FAIRY_SLIT) && mp->animPoseIds[7] <= -1)
        mp->animPoseIds[7] = animPoseEntry("p_slit", 2);
}

FairyEntry * fairyItemIdToPtr(s32 itemId)
{
    FairyWork * frp = &work;
    FairyEntry * entries = frp->entries;
    if (frp->flags & 1)
        return NULL;
    for (s32 i = 0; i < frp->num; i++)
    {
        if (entries[i].itemId == itemId)
            return &entries[i];
    }
    return NULL;
}

FairyEntry * fairyGetExtra()
{
    FairyWork * frp = &work;
    if (frp->flags & 1)
        return NULL;
    if (frp->numExtra <= 0)
        return NULL;
    return &frp->entries[frp->num];
}

void fairySetAnim(FairyEntry * fairy, const char * animName)
{
    if (fairy->flag0 & 0x10)
        return;
    if (fairy->animPoseId == -1)
        return;
    if (fairy->curAnimName != NULL && strcmp(fairy->curAnimName, animName) == 0)
        return;
    if (fairy->animChangeHandler != NULL)
        animName = fairy->animChangeHandler(fairy, animName);
    fairy->curAnimName = animName;
    fairy->flag2 |= 2;
}

s32 fn_8011DFEC(FairyEntry * fairy)
{
    if (fairy->animPoseId == -1)
        return true;
    return animPoseGetLoopTimes(fairy->animPoseId) >= 1.0f;
}

void fairyEnterRunMode(FairyEntry * fairy, s32 runMode)
{
    SPM_ASSERT_NM_(1527, 0 <= runMode && runMode < FAIRYRunEnd)
    if (fairy->runMode != runMode)
    {
        if (fairy->runMode != 4 && fairy->runMode != 3)
            fairy->prevRunMode = fairy->runMode;
        if (fairy->itemId == 221 && fairy->runMode == 6)
        {
            fairy->unknown_0xcc = NULL;
            fairy->prevRunMode = 2;
        }
        fairy->runMode = runMode;
        fairy->flag2 |= 1;
    }
}

void fairyIdEnterRunMode(s32 id, s32 runMode)
{
    FairyWork * frp = &work;
    if (id < 0 || id >= frp->num + frp->numExtra)
        return;
    fairyEnterRunMode(&frp->entries[id], runMode);
}

void fairyEnterRunModeAlt(FairyEntry * fairy, s32 runMode)
{
    SPM_ASSERT_NM_(1576, 0 <= runMode && runMode < FAIRYRunEnd)
    s32 old = fairy->runMode;
    if (old != runMode)
    {
        if (old != 4 && old != 3)
            fairy->prevRunMode = old;
        fairy->runMode = runMode;
        fairy->flag2 &= ~1;
    }
}

void fairyIdEnterRunMode0(s32 id)
{
    fairyIdEnterRunMode(id, 0);
}

void fairyIdEnterRunMode1(s32 id)
{
    fairyIdEnterRunMode(id, 1);
}

void fairyAllEnterRunMode0()
{
    s32 i;
    FairyEntry * fairy;
    FairyWork * frp = &work;
    fairy = frp->entries;
    for (i = 0; i < frp->num + frp->numExtra; i++, fairy++)
        fairyEnterRunMode(fairy, 0);
}

void fairyAllEnterRunMode1()
{
    s32 i;
    FairyEntry * fairy;
    FairyWork * frp = &work;
    fairy = frp->entries;
    for (i = 0; i < frp->num + frp->numExtra; i++, fairy++)
        fairyEnterRunMode(fairy, 1);
}

void fairyIdEnterRunMode2(s32 id)
{
    FairyEntry * fairy = fairyIdToPtr(id);
    MarioWork * mp = marioGetPtr();
    if (fairy != NULL && (u32) fairy->runMode <= 1)
    {
        if ((mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS) && (fairy->flag0 & 0x200))
        {
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                fn_8012CE38();
            else
            {
                fairy->unknown_0xcc = NULL;
                fairyEnterRunMode(fairy, 2);
            }
        }
        else
            fairyEnterRunMode(fairy, 2);
    }
}

void fairyAllEnterRunMode2()
{
    s32 i;
    FairyWork * frp = &work;
    FairyEntry * fairy = frp->entries;
    MarioWork * mp = marioGetPtr();
    for (i = 0; i < frp->num; i++, fairy++)
    {
        if (fairy->runMode == 0 || fairy->runMode == 1)
            fairyEnterRunMode(fairy, 2);
    }
    for (i = 0; i < frp->numExtra; i++, fairy++)
    {
        if (fairy->runMode == 0 || fairy->runMode == 1)
        {
            if ((mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS) && (fairy->flag0 & 0x200))
            {
                if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                    fn_8012CE38();
                else
                {
                    fairy->unknown_0xcc = NULL;
                    fairyEnterRunMode(fairy, 2);
                }
            }
            else
                fairyEnterRunMode(fairy, 2);
        }
    }
}

void fairySetAllPositions(Vec3 * position)
{
    FairyWork * frp = &work;
    FairyEntry * fairy = frp->entries;
    for (s32 i = 0; i < frp->num + frp->numExtra; i++, fairy++)
    {
        fairy->position.x = position->x;
        fairy->position.y = position->y;
        fairy->position.z = position->z;
        fairy->previousPosition.x = position->x;
        fairy->previousPosition.y = position->y;
        fairy->previousPosition.z = position->z;
        fairy->unknown_0x60.x = position->x;
        fairy->unknown_0x60.y = position->y;
        fairy->unknown_0x60.z = position->z;
    }
}

f32 fn_8011E878(FairyEntry * fairy)
{
    MarioWork * mp = marioGetPtr();
    f32 size = 30.0f * fairy->unknown_0x80.x;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        size = 0.4f * size;
    return size;
}

f32 fn_8011E8C4(FairyEntry * fairy)
{
    MarioWork * mp = marioGetPtr();
    f32 size = 30.0f * fairy->unknown_0x80.y;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        size = 0.4f * size;
    return size;
}

FairyEntry * fairyGetEntries()
{
    FairyWork * frp = &work;
    return frp->entries;
}

s32 fairyGetNum()
{
    FairyWork * frp = &work;
    return frp->num;
}

s32 fairyGetNumExtra()
{
    FairyWork * frp = &work;
    return frp->numExtra;
}

void fn_8011E940()
{
    work.flags |= 0x80000000;
}

void fn_8011E954(FairyEntry * fairy, f32 frames, f32 speed, Vec3 * direction)
{
    PSVECNormalize(direction, &fairy->moveDirection);
    fairy->moveFrames = frames;
    fairy->moveSpeed = speed;
    fairyEnterRunMode(fairy, 4);
}

void fn_8011EA00(FairyEntry * fairy, f32 frames, Vec3 * target)
{
    Vec3 delta;
    PSVECSubtract(target, &fairy->position, &delta);
    f32 distance = PSVecMag(&delta);
    fn_8011E954(fairy, frames, distance / frames, &delta);
}

bool fn_8011EAD8(FairyEntry * fairy)
{
    if (fairy->moveFrames <= 0.0f || fairy->runMode != 4)
        return true;
    return false;
}

void fairyUpdateAnimPose(FairyEntry * fairy)
{
    if (fairy->animPoseId == -1)
        return;
    if (fairy->paperPoseId >= 0)
    {
        animPoseSetPaperAnimGroup(fairy->animPoseId, NULL, false);
        animPoseRelease(fairy->paperPoseId);
        fairy->paperPoseId = -1;
    }
    fairy->paperPoseId = animPaperPoseEntry("p_b_st", 2);
    animPoseSetPaperAnimGroup(fairy->animPoseId, "p_b_st", true);
    animPoseSetPaperAnim(fairy->animPoseId, "PM_Y_1A", 1);
    animPoseSetMaterialLightFlagOn(fairy->animPoseId, 1);
    animPoseSetMaterialEvtColor(fairy->animPoseId, fairy->materialEvtColor);
    animPoseSetMaterialFlagOn(fairy->animPoseId, 0x2000);
}

void fairySetMaterialEvtAlpha(FairyEntry * fairy, u8 alpha)
{
    if (fairy->animPoseId != -1)
    {
        fairy->materialEvtColor.a = alpha;
        animPoseSetMaterialEvtColor(fairy->animPoseId, fairy->materialEvtColor);
    }
}

// Adds Squirps or Luvbi behind the normal fairies, at the player's position.
void fn_8011EC44(s32 extraNo)
{
    MarioWork * mp = marioGetPtr();
    FairyWork * frp = &work;
    SPM_ASSERT_NM_(2026, extraNo >= 0 && extraNo < FAIRYExtraMax)
    if (frp->numExtra > 0)
        return;
    // The original check allows equality. The caller must leave a free slot.
    SPM_ASSERT_(2032, frp->num + frp->numExtra <= frp->max,
                "fairyExtraEntry:妖精のバッファが足りない")

    FairyEntry * fairy = &frp->entries[frp->num];
    memset(fairy, 0, sizeof(FairyEntry));
    fairy->flag0 = 0x200;
    fairy->flag2 = 0;
    fairy->runMode = 2;
    fairy->position = mp->position;
    fairy->previousPosition = mp->position;
    fairy->unknown_0x60 = mp->position;
    fairy->moveSpeed = 0.0f;
    fairy->moveAngle = 270.0f;
    fairy->angle = 0.0f;
    fairy->targetAngle = 0.0f;
    if (mp->miscFlags & 0x4000)
        fairy->unknown_0x80 = (Vec3) {0.1f, 0.1f, 0.1f};
    else
        fairy->unknown_0x80 = (Vec3) {1.0f, 1.0f, 1.0f};
    fairy->materialEvtColor = (GXColor) {255, 255, 255, 255};
    fairy->unknown_0x8 = 5;
    fairy->animPoseId = animPoseEntry(lbl_803E6B68[extraNo], 2);
    fairy->curAnimName = NULL;
    fairySetAnim(fairy, "S_1");
    fairy->paperPoseId = -1;
    frp->numExtra = 1;
    frp->extraNo = extraNo;
}

void fn_8011EEFC()
{
    FairyWork * frp = &work;
    FairyEntry * fairy = fairyGetExtra();
    if (fairy != NULL)
    {
        if (fairy->animPoseId >= 0)
            animPoseRelease(fairy->animPoseId);
        fairy->animPoseId = -1;
        if (fairy->paperPoseId >= 0)
            animPaperPoseRelease(fairy->paperPoseId);
        fairy->paperPoseId = -1;
        frp->numExtra = 0;
    }
}

void fn_8011EFA8()
{
    work.flags |= 1;
}

void fn_8011EFBC()
{
    work.flags &= ~1;
}

}
