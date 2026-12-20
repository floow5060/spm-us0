/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/mobjdrv.h>
#include <spm/mot_walk.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

s32 fn_801711F0();
s32 fn_8016AFD0();
s32 fn_80175E3C();
s32 fn_8017123C();
BOOL fn_80132300(HitCheckQuery * query, HitObj * hit);
BOOL fn_80132438(HitCheckQuery * query, HitObj * hit);
BOOL fn_80132488(HitCheckQuery * query, HitObj * hit);
BOOL fn_8013250C(HitCheckQuery * query, HitObj * hit);
BOOL fn_801331DC(HitCheckQuery * query, HitObj * hit);
BOOL fn_8013C4D0(HitCheckQuery * query, HitObj * hit);
BOOL fn_8013C5B8(HitCheckQuery * query, HitObj * hit);
BOOL fn_801403A4(HitCheckQuery * query, HitObj * hit);
BOOL fn_80140474(HitCheckQuery * query, HitObj * hit);
BOOL fn_80141030(HitCheckQuery * query, HitObj * hit);
BOOL fn_801410CC(HitCheckQuery * query, HitObj * hit);
BOOL fn_801412A8(HitCheckQuery * query, HitObj * hit);
HitObj * fn_801404DC(Vec3 * pos, s32 mode, BOOL background, f32 width, f32 depth, f32 step);
HitObj * fn_8014082C(Vec3 * pos, s32 mode, BOOL background, f32 width, f32 height, f32 step);
HitObj * fn_80140BDC(Vec3 * pos, BOOL is3d, BOOL background, BOOL checkSlope, f32 width,
                     f32 height, f32 distance, f32 angle);
BOOL fn_8013C608(HitCheckQuery * query, HitObj * hit);

static inline f32 hitPartHeight(s32 index)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_(914, index < marioGetNumHitParts(), "未使用の当たりパーツを使おうとしています");
    f32 height;
    switch (index)
    {
        case 0:
            height = fn_80130E40();
            break;
        case 1:
            if (mp->flags & 0x40000000)
                height = 220.0f;
            else
                height = 35.0f * mp->scale.y;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                height = 0.4f * height;
            break;
        default:
            height = 160.0f;
            break;
    }
    return height;
}

void clear_hitobj_ride()
{
    MarioWork * mp = marioGetPtr();
    if (mp->trigFlags & 0x40000000)
        return;
    mp->hitObjRide = NULL;
    for (s32 i = 0; i < 24; i++)
        mp->hitObjRideArray[i] = NULL;
    mp->numHitObjRideArray = 0;
}

void fn_80130AA4()
{
    MarioWork * mp = marioGetPtr();
    mp->hitObjInteract = NULL;
    for (s32 i = 0; i < 50; i++)
        mp->hitObjInteractArray[i] = NULL;
    mp->numHitObjInteractArray = 0;
}

void fn_80130B98()
{
    MarioWork * mp = marioGetPtr();
    mp->hitObjHead = NULL;
    for (s32 i = 0; i < 20; i++)
        mp->hitObjHeadArray[i] = NULL;
    mp->numHitObjHeadArray = 0;
}

void fn_80130C14()
{
    MarioWork * mp = marioGetPtr();
    mp->hitObjHammeredWall = NULL;
    for (s32 i = 0; i < 16; i++)
        mp->hitObjHammerWallArray[i] = NULL;
    mp->numHitObjHammerWallArray = 0;
    mp->hitObjHammeredFloor = NULL;
}

// NOT_DECOMPILED fn_80130C84

f32 fn_80130D24()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & 0x4000)
        return mp->hitboxWidth;
    return mp->hitboxWidth * mp->scale.x;
}

f32 fn_80130D64()
{
    MarioWork * mp = marioGetPtr();
    f32 width = fn_80130D24();
    if (mp->character == PLAYER_MARIO || mp->character == PLAYER_LUIGI)
    {
        switch (mp->motionId)
        {
            case MOT_JUMP:
            case MOT_JUMP_EVT:
            case MOT_SPRING:
            case MOT_HIT_SUI:
            case MOT_BOUNCE:
            case MOT_FALL:
            case MOT_11:
                width += 10.0f;
                break;
            case MOT_THUDLEY_AIR:
                if (fn_801711F0())
                    width += 10.0f;
                break;
        }
    }
    if (fn_8016AFD0())
        width *= 1.5f;
    return width;
}

f32 fn_80130E40()
{
    MarioWork * mp = marioGetPtr();
    f32 height = mp->hitboxHeight;
    if (mp->miscFlags & 0x4000)
        return height;
    return height * mp->scale.y;
}

f32 marioGetHeight()
{
    MarioWork * mp = marioGetPtr();
    if (marioGetNumHitParts() > 1)
    {
        fn_8013146C();
        f32 offset = PSVECDotProduct(&mp->gravUnitUp, &mp->hitPartOffsets[1]);
        return offset + hitPartHeight(1);
    }
    return fn_80130E40();
}

f32 marioGetHitboxWidth()
{
    MarioWork * mp = marioGetPtr();
    f32 width = mp->baseHitboxWidth;
    if (mp->flags & 0x2000000)
        width = 0.4f * width;
    return width;
}

f32 fn_80131090()
{
    marioGetPtr();
    if (marioGetNumHitParts() > 1)
    {
        f32 extent = 16.0f + __fabsf(-18.0f);
        f32 width = fn_80130D24();
        width = 0.5f * width;
        return extent + width;
    }
    return marioGetHitboxWidth();
}

f32 fn_801311A8()
{
    MarioWork * mp = marioGetPtr();
    f32 height = mp->baseHitboxHeight;
    if (mp->flags & 0x2000000)
        height = 0.4f * height;
    return height;
}

f32 fn_801311E0()
{
    marioGetPtr();
    if (marioGetNumHitParts() > 1)
        return 63.0f;
    return fn_801311A8();
}

s32 fn_801312AC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x40000000)
        return 1;
    if (mp->miscFlags & 0x4000)
        return 1;
    if (mp->motionId == MOT_SHRINK)
        return 1;
    return (mp->flags & 0x100000) != 0;
}

void fn_8013130C()
{
    MarioWork * mp = marioGetPtr();
    s32 changing = 0;
    if (mp->motionId == MOT_CHAR_CHANGE || mp->motionId == MOT_FAIRY_CHANGE)
        changing = 1;
    f32 width;
    f32 step = 1.0f;
    if (mp->flags & 0x40000000)
        step = 10.0f;
    if (mp->miscFlags & 0x4000)
        mp->unknown_0x1a4 = mp->hitboxWidth;
    else if (mp->miscFlags & 0x800000)
    {
        if (mp->character == PLAYER_BOWSER)
            width = mp->hitboxWidth;
        else
        {
            width = 36.0f;
            if (mp->scale.x < 1.0f)
                width = mp->hitboxWidth;
            if (mp->flags & 0x2000000)
                width = 0.4f * width;
        }
        width *= mp->scale.x;
        if (!changing)
            mp->unknown_0x1a4 += step;
        if (mp->unknown_0x1a4 > width)
            mp->unknown_0x1a4 = width;
    }
    else if (!(mp->flags & 0x100000))
    {
        width = mp->hitboxWidth * mp->scale.x;
        if (!changing)
            mp->unknown_0x1a4 += step;
        if (mp->unknown_0x1a4 > width)
            mp->unknown_0x1a4 = width;
    }
    else
    {
        width = 6.0f;
        if (mp->unknown_0x1a4 > width)
        {
            mp->unknown_0x1a4 -= step;
            if (mp->unknown_0x1a4 < width)
                mp->unknown_0x1a4 = width;
        }
        if (mp->unknown_0x1a4 < width)
        {
            mp->unknown_0x1a4 += step;
            if (mp->unknown_0x1a4 > width)
                mp->unknown_0x1a4 = width;
        }
    }
}

f32 fn_8016BA74();
void fn_8013146C();

void fn_8013146C()
{
    MarioWork * mp = marioGetPtr();
    Vec3 offset;
    Vec3 first = {0.0f, 0.0f, 0.0f};
    mp->hitPartOffsets[0] = first;
    Vec3 second = {0.0f, 0.0f, 0.0f};
    mp->hitPartOffsets[1] = second;
    Vec3 third = {0.0f, 0.0f, 0.0f};
    mp->hitPartOffsets[2] = third;
    f32 x, y, x2, y2;
    f32 x3, y3;
    x3 = y3 = 0.0f;
    if ((mp->flags & 0x100000) || (mp->miscFlags & 0x4000))
        return;

    switch (mp->character)
    {
        case PLAYER_MARIO:
            x = 0.0f;
            y = 0.0f;
            x2 = 0.0f;
            y2 = 0.0f;
            if (mp->motionId == MOT_SWIM)
            {
                x = -2.0f;
                y = 3.0f;
            }
            else if (mp->motionId == MOT_SPACE_SWIM && !mp->caught.npc &&
                     !(mp->miscFlags & 0x800000))
            {
                x = mp->miscFlags & 0x200000 ? -4.0f : -2.0f;
                y = 3.0f;
            }
            if (mp->flags & MARIO_FLAG_BG_MODE)
            {
                x = 0.4f * x;
                y = 0.4f * y;
                x2 = 0.4f * x2;
                y2 = 0.4f * y2;
            }
            break;

        case PLAYER_LUIGI:
            x = 0.0f;
            y = 0.0f;
            x2 = 0.0f;
            y2 = 0.0f;
            if (mp->motionId == MOT_SWIM)
                y = 5.0f;
            else if (mp->motionId == MOT_SPACE_SWIM && !mp->caught.npc &&
                     !(mp->miscFlags & 0x800000))
            {
                x = mp->miscFlags & 0x200000 ? -5.0f : -1.0f;
                y = 5.0f;
            }
            if (mp->flags & MARIO_FLAG_BG_MODE)
            {
                x = 0.4f * x;
                y = 0.4f * y;
                x2 = 0.4f * x2;
                y2 = 0.4f * y2;
            }
            break;

        case PLAYER_PEACH:
            if (mp->flags & 0x40000000)
            {
                x = -12.5f;
                y = 0.0f;
                x2 = 0.0f;
                y2 = 0.0f;
                break;
            }
            x = 1.0f;
            y = 0.0f;
            x2 = 0.0f;
            y2 = 0.0f;
            if (mp->motionId == MOT_SWIM)
                y = 2.0f;
            else if (mp->motionId == MOT_SPACE_SWIM && !mp->caught.npc &&
                     !(mp->miscFlags & 0x800000))
            {
                y = 2.0f;
                if (mp->miscFlags & 0x200000)
                    x = -2.0f;
            }
            if (mp->flags & MARIO_FLAG_BG_MODE)
            {
                x = 0.4f * x;
                y = 0.4f * y;
                x2 = 0.4f * x2;
                y2 = 0.4f * y2;
            }
            break;

        case PLAYER_BOWSER:
            if (mp->flags & 0x40000000)
            {
                x = 110.0f;
                y = 0.0f;
                x2 = -140.0f;
                y2 = 202.0f;
                x3 = -80.0f;
                y3 = 95.0f;
                break;
            }
            x = 3.5f;
            y = 0.0f;
            if (mp->motionId == MOT_FIRE)
            {
                const char * pose = mp->curPoseName;
                bool extended = false;
                if (strcmp(pose, "A_1_b") == 0 || strcmp(pose, "A_4_b") == 0)
                {
                    if (animPoseGetLoopTimes(mp->animPoseIds[fn_80125BBC()]) > 0.5f)
                        extended = true;
                }
                else if (strcmp(pose, "A_1_c") == 0 || strcmp(pose, "A_4_c") == 0)
                    extended = true;

                if (extended)
                {
                    x2 = -27.0f;
                    y2 = 2.0f;
                    if (strncmp(mp->curPoseName, "A_4", 3) == 0)
                    {
                        x2 = -21.0f;
                        y += 5.0f;
                        y2 = 15.0f;
                    }
                }
                else
                {
                    x2 = -18.0f;
                    y2 = 28.0f;
                    if (strncmp(mp->curPoseName, "A_4", 3) == 0)
                    {
                        y += 5.0f;
                        y2 += 5.0f;
                    }
                }
            }
            else if (mp->motionId == MOT_CROUCH)
            {
                x2 = -22.0f;
                y2 = 12.0f;
            }
            else if (mp->motionId == MOT_SLIDE)
            {
                x2 = -18.0f;
                y2 = 24.0f;
            }
            else if (mp->motionId == MOT_SHRINK)
            {
                x2 = 0.0f;
                y2 = 0.0f;
            }
            else
            {
                x2 = -18.0f;
                y2 = 28.0f;
                if (mp->motionId == MOT_SWIM)
                {
                    y += 5.0f;
                    y2 += 5.0f;
                }
                else if (mp->motionId == MOT_SPACE_SWIM && !mp->caught.npc &&
                         !(mp->miscFlags & 0x800000))
                {
                    y += 5.0f;
                    y2 += 5.0f;
                }
            }
            if (mp->flags & MARIO_FLAG_BG_MODE)
            {
                x = 0.4f * x;
                y = 0.4f * y;
                x2 = 0.4f * x2;
                y2 = 0.4f * y2;
            }
            break;
    }

    f32 angle;
    if (mp->motionId == MOT_SPINDASH)
        angle = fn_8016BA74();
    else
        angle = reviseAngle(mp->dispDirectionCurrent);
    if (angle >= 90.0f && angle <= 270.0f)
    {
        x = -x * (1.0f - fabsf(angle - 180.0f) / 90.0f);
        x2 = -x2 * (1.0f - fabsf(angle - 180.0f) / 90.0f);
        x3 = -x3 * (1.0f - fabsf(angle - 180.0f) / 90.0f);
    }
    else if (angle < 90.0f)
    {
        f32 factor = 1.0f - angle / 90.0f;
        x *= factor;
        x2 *= factor;
        x3 *= factor;
    }
    else
    {
        x = x * (angle - 270.0f) / 90.0f;
        x2 = x2 * (angle - 270.0f) / 90.0f;
        x3 = x3 * (angle - 270.0f) / 90.0f;
    }
    f32 scale = mp->unknown_0x1a4 > mp->hitboxWidth ? 1.0f :
                mp->unknown_0x1a4 / mp->hitboxWidth;
    x *= scale;
    x2 *= scale;
    x3 *= scale;
    y *= mp->scale.y;
    y2 *= mp->scale.y;
    y3 *= mp->scale.y;

    f32 sine, cosine;
    sincosf(reviseAngle(90.0f + mp->unknown_0x170), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &offset, x * sine);
    PSVECAdd(&mp->hitPartOffsets[0], &offset, &mp->hitPartOffsets[0]);
    PSVECScale(&mp->gravUnitUp, &offset, y);
    PSVECAdd(&mp->hitPartOffsets[0], &offset, &mp->hitPartOffsets[0]);
    PSVECScale(&mp->gravUnitForward, &offset, x * cosine);
    PSVECAdd(&mp->hitPartOffsets[0], &offset, &mp->hitPartOffsets[0]);
    PSVECScale(&mp->gravUnitRight, &offset, x2 * sine);
    PSVECAdd(&mp->hitPartOffsets[1], &offset, &mp->hitPartOffsets[1]);
    PSVECScale(&mp->gravUnitUp, &offset, y2);
    PSVECAdd(&mp->hitPartOffsets[1], &offset, &mp->hitPartOffsets[1]);
    PSVECScale(&mp->gravUnitForward, &offset, x2 * cosine);
    PSVECAdd(&mp->hitPartOffsets[1], &offset, &mp->hitPartOffsets[1]);
    if (mp->character == PLAYER_BOWSER && (mp->flags & 0x40000000))
    {
        PSVECScale(&mp->gravUnitRight, &offset, x3 * sine);
        PSVECAdd(&mp->hitPartOffsets[2], &offset, &mp->hitPartOffsets[2]);
        PSVECScale(&mp->gravUnitUp, &offset, y3);
        PSVECAdd(&mp->hitPartOffsets[2], &offset, &mp->hitPartOffsets[2]);
        PSVECScale(&mp->gravUnitForward, &offset, x3 * cosine);
        PSVECAdd(&mp->hitPartOffsets[2], &offset, &mp->hitPartOffsets[2]);
    }
}

// NOT_DECOMPILED fn_80131B94

s32 marioGetNumHitParts()
{
    MarioWork * mp = marioGetPtr();
    if (mp->character != PLAYER_BOWSER)
        return 1;
    if (mp->flags & 0x40000000)
        return 3;
    return fn_801312AC() ? 1 : 2;
}

void fn_80131C4C(s32 index, Vec3 * center)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_(849, index < marioGetNumHitParts(), "未使用の当たりパーツを使おうとしています");
    Vec3 pos;
    switch (index)
    {
        case 0:
            PSVECAdd(&mp->position, &mp->hitPartOffsets[0], &pos);
            break;
        case 1:
            PSVECAdd(&mp->position, &mp->hitPartOffsets[1], &pos);
            break;
        default:
            PSVECAdd(&mp->position, &mp->hitPartOffsets[2], &pos);
            break;
    }
    Vec3 offset;
    PSVECScale(&mp->gravUnitUp, &offset, 0.5f * hitPartHeight(index));
    PSVECAdd(&pos, &offset, center);
}

f32 fn_80131ED0(s32 index)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_(879, index < marioGetNumHitParts(), "未使用の当たりパーツを使おうとしています");
    f32 width;
    switch (index)
    {
        case 0:
            width = fn_80130D64();
            break;
        case 1:
            if (mp->flags & 0x40000000)
                width = 250.0f;
            else
                width = 32.0f * mp->scale.x;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                width = 0.4f * width;
            if (fn_8016AFD0())
                width *= 1.5f;
            break;
        default:
            width = 130.0f;
            break;
    }
    return width;
}

f32 fn_801320CC(s32 index)
{
    return hitPartHeight(index);
}

// NOT_DECOMPILED fn_8013221C

BOOL fn_80132300(HitCheckQuery * query, HitObj * hit)
{
    MarioWork * mp = marioGetPtr();
    if (hit->attr & 0x60000000 & query->user0)
        return false;
    if (hit->attr & 0x80000)
        return false;
    if (hit->attr & 0x200)
        return false;
    if (hit->attr & 1)
        return false;
    if (!(hit->attr & 0x80000000))
        return true;

    if (mp->flags & 0x40000000)
    {
        if (fabsf(mp->position.x - hit->processedPosition.x) > 300.0f)
            return false;
    }
    else if (fabsf(mp->position.x - hit->processedPosition.x) > 150.0f)
        return false;
    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    if (mobj->flag0 & 0x60100)
        return false;
    if ((mp->flags & MARIO_FLAG_BG_MODE) && !(mobj->flag0 & 0x800))
        return false;
    return true;
}

// NOT_DECOMPILED fn_80132434

BOOL fn_80132438(HitCheckQuery * query, HitObj * hit)
{
    if (!fn_80132300(query, hit))
        return false;
    if (hitGetAttr(hit) & 4)
        return false;
    return true;
}

BOOL fn_80132488(HitCheckQuery * query, HitObj * hit)
{
    if (!(query->user0 & 0x60000000 & hitGetAttr(hit)) && (hitGetAttr(hit) & 0x200))
        return true;
    if (!fn_80132300(query, hit))
        return false;
    return true;
}

BOOL fn_8013250C(HitCheckQuery * query, HitObj * hit)
{
    CaseEntry * entry = caseCheckHitObj(hit);
    if (entry != NULL && entry->type == 14)
        return false;
    if (!fn_80132300(query, hit))
        return false;
    return true;
}

static inline f32 roundCollisionCoord(const f32 * value)
{
    return (s32) (1000.0f * *value + (*value >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
}

HitObj * fn_80132584(Vec3 * pos, Vec3 * dir, Vec3 * point, Vec3 * normal, f32 * distance)
{
    MarioWork * mp = marioGetPtr();
    HitCheckQuery query;
    query.targetPos = *pos;
    query.targetDir = *dir;
    query.targetDistance = *distance;
    if (camCheck3d(mp->camId))
        query.user0 = 0x40000000;
    else
        query.user0 = 0x20000000;

    HitObj * hit;
    if (fn_80175E3C())
        hit = hitCheckVecFilter(&query, fn_80132438);
    else
        hit = hitCheckVecFilter(&query, fn_80132300);
    if (hit == NULL)
        return NULL;

    *distance = roundCollisionCoord(&query.targetDistance);
    if (point != NULL)
    {
        *point = query.hitPos;
        point->x = roundCollisionCoord(&point->x);
        point->y = roundCollisionCoord(&point->y);
        point->z = roundCollisionCoord(&point->z);
    }
    if (normal != NULL)
        *normal = query.hitNormal;
    return hit;
}

void fn_8013280C();

void fn_8013280C()
{
    MarioWork * mp = marioGetPtr();

    if (mp->gravityType == 0 && mp->hitObjRideArray[0])
    {
        mp->shadowY = (s32) (100.0f * mp->position.y + 0.5f) / 100.0f;
        mp->hitObjShadow = mp->hitObjRide;
    }
    else
    {
        f32 height = 20.0f;
        Vec3 origin;
        Vec3 direction = {0.0f, -1.0f, 0.0f};
        Vec3 point, down, start;
        f32 distance = 1000.0f;
        origin.x = mp->position.x;
        origin.y = mp->position.y + height;
        origin.z = mp->position.z;
        start = origin;
        down = direction;
        HitObj * hit = fn_80132584(&start, &down, &point, NULL, &distance);
        mp->shadowY = hit ? point.y : -3000.0f;
        mp->hitObjShadow = hit;
    }
}

// NOT_DECOMPILED fn_8013293C

HitObj * fn_801329FC()
{
    MarioWork * mp = marioGetPtr();
    f32 height = fn_80130E40();
    Vec3 start;
    Vec3 dir;
    Vec3 point;
    Vec3 normal;
    f32 distance = 2000.0f;
    PSVECScale(&mp->gravUnitUp, &start, height);
    PSVECAdd(&start, &mp->position, &start);
    PSVECAdd(&start, &mp->hitPartOffsets[0], &start);
    PSVECScale(&mp->gravUnitUp, &dir, -1.0f);
    HitObj * hit = fn_80132584(&start, &dir, &point, &normal, &distance);
    if (hit != NULL && ((mp->flags & 0x10000) || fn_8017123C() == 1))
    {
        if (distance < height)
        {
            if (mp->unknown_0x214 == NULL)
                mp->unknown_0x214 = hit;
        }
        else if (mp->unknown_0x214 == hit)
        {
            mp->unknown_0x208 = hit;
            mp->unknown_0x214 = NULL;
        }
        else
        {
            mp->unknown_0x208 = NULL;
            mp->unknown_0x214 = NULL;
        }
    }
    else
    {
        mp->unknown_0x208 = NULL;
        mp->unknown_0x214 = NULL;
    }
    return hit;
}

// NOT_DECOMPILED fn_80132B40
// NOT_DECOMPILED fn_80132FB8
// NOT_DECOMPILED fn_801330CC

BOOL fn_801331DC(HitCheckQuery * query, HitObj * hit)
{
    (void) query;
    if (hit->attr & 0x20000000)
        return false;
    if (hit->attr & 0x80000)
        return false;
    if (hit->attr & 0x80000000)
        return false;
    return !(hit->flags & 0x20);
}

// NOT_DECOMPILED fn_80133224
// NOT_DECOMPILED fn_80133340

f32 fn_80133750(MarioWork * mp, bool * adjusted);

f32 fn_80133750(MarioWork * mp, bool * adjusted)
{
    f32 radius;
    *adjusted = false;
    if (mp->flags & 0x100000)
        radius = 0.425f * (mp->hitboxWidth * mp->scale.x);
    else if (mp->miscFlags & 0x800000)
    {
        if (mp->character == PLAYER_BOWSER)
            radius = 0.375f * (mp->hitboxWidth * mp->scale.x);
        else
            radius = 0.375f * (36.0f * mp->scale.x);
        *adjusted = true;
    }
    else if (mp->flags & 0x40000000)
        radius = mp->character == PLAYER_BOWSER ? 100.0f : 75.0f;
    else if (fn_8012AA30() && !(mp->miscFlags & 0x4000))
    {
        switch (mp->character)
        {
            case PLAYER_MARIO:
                radius = 5.0f;
                break;
            case PLAYER_PEACH:
                radius = 4.5f;
                break;
            case PLAYER_BOWSER:
                radius = 9.5f;
                break;
            case PLAYER_LUIGI:
                radius = 4.0f;
                break;
        }
        if (mp->flags & MARIO_FLAG_BG_MODE)
            radius = 0.4f * radius;
    }
    else
    {
        radius = 0.375f * (mp->hitboxWidth * mp->scale.x);
        if (radius < 12.5f && !(mp->miscFlags & 0x4000) && !mp->airTimer &&
            !(mp->flags & MARIO_FLAG_BG_MODE))
        {
            f32 frameScale = 60.0f / gp->fps;
            f32 speed;
            if (mp->dispFlags & 0x1000000)
                speed = 0.5f * (1.0f + mp->walkSpeed);
            else
                speed = 1.0f + marioGetWalkSpd();
            if (mp->unknown_0x11c > speed * frameScale)
            {
                radius = 12.5f;
                *adjusted = true;
            }
        }
    }
    return radius;
}

// NOT_DECOMPILED fn_80133988
// NOT_DECOMPILED fn_8013412C

HitObj * fn_801341E8(Vec3 * pos, f32 * distance, f32 * direction, f32 step);

HitObj * fn_801341E8(Vec3 * pos, f32 * distance, f32 * direction, f32 step)
{
    MarioWork * mp = marioGetPtr();
    Vec3 start, down, point, normal, origin, local, offset;
    f32 reach = 1.0f + (fn_80130E40() + fabsf(step));
    PSVECScale(&mp->gravUnitUp, &offset, fn_80130E40() + fabsf(step));
    PSVECAdd(&mp->position, &offset, &start);
    PSVECAdd(&start, &mp->hitPartOffsets[0], &start);
    PSVECScale(&mp->gravUnitUp, &down, -1.0f);
    HitObj * hit = fn_80132584(&start, &down, &point, &normal, &reach);
    if (hit && (hitGetAttr(hit) & 4))
    {
        marioGravityDotProduct(&mp->position, &origin);
        marioGravityDotProduct(&point, &local);
        *direction = angleABf(origin.x, origin.z, local.x, local.z);
        origin.y = local.y;
        marioApplyGravity(&origin, pos);
        *distance = reach;
        return hit;
    }
    return NULL;
}

// NOT_DECOMPILED fn_8013435C
// NOT_DECOMPILED fn_80134C8C
// NOT_DECOMPILED fn_801351D4
// NOT_DECOMPILED fn_8013563C
// NOT_DECOMPILED fn_80135730
// NOT_DECOMPILED fn_80135780
// NOT_DECOMPILED fn_80135CB0

s32 fn_80172C60();
HitObj * fn_80136EEC(Vec3 * pos, f32 * distance, f32 * height, f32 speed);
f32 fn_80136524(s32 * result, f32 * distance);

f32 fn_80136524(s32 * result, f32 * distance)
{
    MarioWork * mp = marioGetPtr();
    Vec3 pos, origin, local, offset;
    f32 reach, height;
    *result = 0;
    *distance = -1.0f;
    pos = mp->position;
    reach = fn_80130E40();
    marioGravityDotProduct(&mp->position, &origin);
    if (!fn_80172C60())
    {
        f32 headroom = 5.0f;
        reach = headroom + fn_80130E40();
        f32 speed = fn_8017123C() == 1 ? mp->jumpFallPara.speedY : 0.0f;
        mp->hitObjHead = fn_80136EEC(&pos, &reach, &height, speed);
    }
    marioGravityDotProduct(&pos, &local);
    PSVECScale(&mp->gravUnitRight, &offset, local.x - origin.x);
    PSVECAdd(&mp->position, &offset, &mp->position);
    if (mp->hitObjHead)
    {
        mp->flags |= 0x8000000;
        local.y = local.y - fn_80130E40() - 0.1f;
        if (mp->motionId == MOT_JUMP)
            marioChgMot(MOT_STAY);
    }
    else if (reach > 0.0f)
    {
        *distance = reach;
        mp->flags |= 0x8000000;
    }
    else
        mp->flags &= ~0x8000000;
    return local.y;
}

// NOT_DECOMPILED fn_801366F8
// NOT_DECOMPILED fn_80136EEC
// NOT_DECOMPILED fn_80137684
// NOT_DECOMPILED fn_8013772C
// NOT_DECOMPILED fn_801377D8
// NOT_DECOMPILED fn_80137A70
// NOT_DECOMPILED fn_80137C4C
// NOT_DECOMPILED fn_80137E0C
// NOT_DECOMPILED fn_801380B0
// NOT_DECOMPILED fn_8013934C

HitObj * fn_801396C8(Vec3 * pos, f32 * distance, f32 * direction, f32 * slope);

HitObj * fn_801396C8(Vec3 * pos, f32 * distance, f32 * direction, f32 * slope)
{
    MarioWork * mp = marioGetPtr();
    Vec3 start, down, point, normal, local, origin, offset, localNormal;
    f32 height = 0.5f * mp->hitboxHeight;
    f32 threshold = 2.0f;
    *pos = mp->position;
    *distance = -1.0f;
    f32 angle = mp->xzSpeed ? mp->directionView : fn_8014FA28(mp->dispDirectionCurrent);
    angle = fn_8014F9F4((s32) (0.5f + angle));
    f32 radius = 0.4f * mp->hitboxWidth;
    f32 x = radius * sinf(PI * angle / 180.0f);
    f32 z = radius * -cosf(PI * angle / 180.0f);
    f32 reach = 0.1f + (11.0f + height);
    PSVECScale(&mp->gravUnitUp, &offset, height);
    PSVECAdd(&mp->position, &offset, &start);
    PSVECScale(&mp->gravUnitRight, &offset, x);
    PSVECAdd(&start, &offset, &start);
    PSVECScale(&mp->gravUnitForward, &offset, z);
    PSVECAdd(&start, &offset, &start);
    PSVECAdd(&start, &mp->hitPartOffsets[0], &start);
    PSVECScale(&mp->gravUnitUp, &down, -1.0f);
    marioGravityDotProduct(&mp->position, &origin);
    *slope = 0.0f;
    HitObj * hit = fn_80132584(&start, &down, &point, &normal, &reach);
    if (hit)
    {
        marioGravityDotProduct(&normal, &localNormal);
        f32 length = sqrtf(localNormal.x * localNormal.x + localNormal.z * localNormal.z);
        *slope = angleABf(0.0f, 0.0f, length, -localNormal.y);
        marioGravityDotProduct(&point, &local);
        if (local.y < origin.y && fabsf(local.y - origin.y) >= threshold)
        {
            *distance = origin.y - local.y;
            *direction = angleABf(origin.x, origin.z, local.x, local.z);
        }
        else
        {
            offset.x = origin.x;
            offset.z = origin.z;
            offset.y = local.y;
            marioApplyGravity(&offset, pos);
            PSVECSubtract(pos, &mp->hitPartOffsets[0], pos);
            *distance = 0.0f;
            *direction = angleABf(origin.x, origin.z, local.x, local.z);
            return hit;
        }
    }
    return NULL;
}

// NOT_DECOMPILED fn_801399DC
// NOT_DECOMPILED fn_80139F24

f32 fn_8013A790();

f32 fn_8013A790()
{
    MarioWork * mp = marioGetPtr();
    HitCheckQuery queries[16];
    f32 angles[] = {0.0f, 180.0f, 90.0f, 270.0f};
    Vec3 lower, upper, dir, offset;
    f32 sine, cosine;
    f32 reach = 1000.0f;
    f32 height = marioGetHitboxHeightRaw();
    PSVECScale(&mp->gravUnitUp, &offset, (mp->flags & 0x30000) ? 0.1f : 11.0f);
    PSVECAdd(&mp->position, &offset, &lower);
    PSVECAdd(&lower, &mp->hitPartOffsets[0], &lower);
    PSVECScale(&mp->gravUnitUp, &offset, height - 1.0f);
    PSVECAdd(&mp->position, &offset, &upper);
    PSVECAdd(&upper, &mp->hitPartOffsets[0], &upper);

    u32 mask;
    s32 count, i, directions;
    if (!marioCheck3d())
    {
        directions = 4;
        mask = 0x20000000;
    }
    else
    {
        directions = 4;
        mask = 0x40000000;
    }
    f32 angle;
    if (mp->motionId == MOT_SPINDASH)
        angle = fn_8014FB94(fn_8016BA74());
    else
        angle = fn_8014FB94(mp->dispDirectionTarget);

    for (i = 0, count = 0; i < directions; i++)
    {
        sincosf(angle + angles[i], &sine, &cosine);
        PSVECScale(&mp->gravUnitRight, &dir, sine);
        PSVECScale(&mp->gravUnitForward, &offset, cosine);
        PSVECAdd(&dir, &offset, &dir);
        dir.x = roundCollisionCoord(&dir.x);
        dir.y = roundCollisionCoord(&dir.y);
        dir.z = roundCollisionCoord(&dir.z);
        queries[count].targetPos = lower;
        queries[count].targetDir = dir;
        queries[count].targetDistance = reach;
        queries[count].user0 = mask;
        count++;
        queries[count].targetPos = upper;
        queries[count].targetDir = dir;
        queries[count].targetDistance = reach;
        queries[count].user0 = mask;
        count++;
    }

    fn_80070F9C(queries, count, fn_80132300, height);
    f32 clearance = 10000.0f;
    HitCheckQuery * pair = queries;
    for (i = 0; i < directions / 2; i++)
    {
        f32 forward = 10000.0f;
        if (pair[0].unkHitObj && pair[0].targetDistance < forward)
            forward = pair[0].targetDistance;
        if (pair[1].unkHitObj && pair[1].targetDistance < forward)
            forward = pair[1].targetDistance;
        f32 back = 10000.0f;
        if (pair[2].unkHitObj && pair[2].targetDistance < back)
            back = pair[2].targetDistance;
        if (pair[3].unkHitObj && pair[3].targetDistance < back)
            back = pair[3].targetDistance;
        pair += 4;
        if (clearance > forward + back)
            clearance = forward + back;
    }
    return clearance;
}

// NOT_DECOMPILED fn_8013ABB8
// NOT_DECOMPILED fn_8013B46C
// NOT_DECOMPILED fn_8013B56C
// NOT_DECOMPILED fn_8013B5D4
// NOT_DECOMPILED fn_8013BC24
// NOT_DECOMPILED fn_8013C4D0

BOOL fn_8013C5B8(HitCheckQuery * query, HitObj * hit)
{
    if (!fn_8013C4D0(query, hit))
        return false;
    if (hitGetAttr(hit) & 4)
        return false;
    return true;
}

BOOL fn_8013C608(HitCheckQuery * query, HitObj * hit)
{
    (void) query;
    u32 attr = hitGetAttr(hit);
    if (attr & 0x20000000)
        return false;
    return (attr & 0x400) != 0;
}

f32 fn_80150738();
void fn_8013C640();

static inline f32 wallQueryWidth(MarioWork * mp, Vec3 * pos)
{
    if (mp->character != PLAYER_BOWSER)
    {
        *pos = mp->position;
        return fn_80130D24();
    }
    else if (fn_801312AC())
    {
        *pos = mp->position;
        return fn_80130D24();
    }
    else
    {
        f32 width = 30.0f;
        Vec3 offset;
        f32 cosine, sine;
        sincosf(fn_8014FA28(mp->dispDirectionTarget), &sine, &cosine);
        PSVECScale(&mp->gravUnitRight, &offset, 0.5f * width * sine);
        PSVECAdd(&mp->position, &offset, pos);
        return width;
    }
}

void fn_8013C640()
{
    MarioWork * mp = marioGetPtr();
    mp->hitObjWallBack2D = NULL;
    if (mp->motionId == MOT_13)
        return;
    if (marioCheck3d() == 1)
        return;
    if (!marioChkKey() || !marioCtrlOnChk())
        return;
    if (mp->caught.npc != NULL)
        return;
    if (mp->flags & 0x40000000)
        return;
    if ((mp->dispFlags & 0x1000000) && !(mp->flags & 0x100000))
        return;
    if (fn_80175E3C())
        return;

    s32 multiRow = 0;
    switch (mp->motionId)
    {
        case MOT_JUMP:
        case MOT_FALL:
            if (fn_80150738() > 60.0f)
                multiRow = 1;
            break;
        case MOT_STAY:
        case MOT_WALK:
        case MOT_DASH:
        case MOT_SLIT:
        case MOT_SWIM:
        case MOT_SPACE_SWIM:
            break;
        default:
            return;
    }
    if (mp->motionId != MOT_SPACE_SWIM && fn_80150738() < -60.0f)
        multiRow = 1;

    Vec3 pos;
    f32 y;
    f32 width = wallQueryWidth(mp, &pos);
    mp->hitObjWallBack2D = fn_8013C93C(&pos, &y, &mp->wallBackDistance, multiRow, 0,
                                          fn_80130E40(), width);
    if (mp->hitObjWallBack2D != NULL)
    {
        u32 attr = hitGetAttr(mp->hitObjWallBack2D);
        if (attr & 0x400)
            mp->wallHitY = y;
        if (!(attr & 0x400) && mp->motionId != MOT_STAY && mp->motionId != MOT_WALK &&
            mp->motionId != MOT_DASH && mp->motionId != MOT_SWIM &&
            mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_SLIT)
            mp->hitObjWallBack2D = NULL;
    }
}

// NOT_DECOMPILED fn_8013C93C
// NOT_DECOMPILED fn_8013CE6C
// NOT_DECOMPILED fn_8013D194
// NOT_DECOMPILED fn_8013D648
// NOT_DECOMPILED fn_8013D72C
// NOT_DECOMPILED fn_8013D780

BOOL fn_8013D9CC(HitCheckQuery * query, HitObj * hit);

BOOL fn_8013D9CC(HitCheckQuery * query, HitObj * hit)
{
    u32 mask, attr;
    attr = hit->attr;
    mask = query->user0;
    if (attr & 0x60000000 & mask)
        return false;
    if (attr & 0x80000)
        return false;
    if (attr & 0x80000000)
    {
        MobjEntry * mobj = hit->owner.mobj;
        if (mobj->flag4 & 0x200)
            return false;
        if (mobj->flag0 & 0x40000)
            return false;
        if (mobj->flag0 & 0x800)
            return false;
    }
    return !(attr & 0x9fffffff & mask) || (attr & query->user1);
}

BOOL fn_8013DA64(HitCheckQuery * query, HitObj * hit);

BOOL fn_8013DA64(HitCheckQuery * query, HitObj * hit)
{
    marioGetPtr();
    if (hit->attr & 0x60000000 & query->user0)
        return false;
    if (hit->attr & 0x80000)
        return false;
    if (hit->attr & 1)
        return false;
    if (hit->attr & 0x200)
        return false;
    if (!(hit->attr & 0x80000000))
        return true;

    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    if (mobj->flag0 & 0x40100)
        return false;
    return !(mobj->flag0 & 0x800);
}

void fn_8013DB34(MotionGroup * group);
s32 fn_8013DBC0(MotionEntry * entry);
s32 fn_8013DEC0(MotionEntry * entry, s32 type);
void fn_8013E140(MotionGroup * group);
s32 fn_8013E1C0(MotionEntry * entry);

void fn_8013DB34(MotionGroup * group)
{
    MotionEntry * entry = group->entries;
    for (s32 i = 0; i < group->count; i++, entry++)
    {
        if ((entry->flags & 1) && !(entry->flags & 4) && !entry->unknown_0xb0)
        {
            fn_8013DBC0(entry);
            fn_8013DEC0(entry, group->type);
        }
    }
}

void fn_8015A20C(MotionEntry * entry, s32 state);

s32 fn_8013DBC0(MotionEntry * entry)
{
    HitObj * hit;
    MarioWork * mp;
    MotionEntry * first;
    s32 i, count;
    HitCheckQuery queries[20];
    f32 speeds[20];
    Vec3 down, point;

    mp = marioGetPtr();
    first = entry;
    f32 speed = fn_8014462C() * fn_801213F4();
    f32 step = 11.0f * fn_801213F4();
    // The third speed-scale call in US0 has no consumed return value.
    fn_801213F4();
    f32 height = 5.0f + fabsf(speed);
    down = (Vec3) {0.0f, -1.0f, 0.0f};
    u32 mask = camCheck3d(mp->camId) ? 0x40000000UL : 0x20000000UL;
    HitCheckQuery * query = queries;
    for (count = 0; count < 20 && entry; count++, query++, entry = entry->next)
    {
        if (entry->flags & 0x30)
            speeds[count] = entry->jump.speedY;
        else
            speeds[count] = 10.0f;
        Vec3 start;
        start.x = entry->position.x;
        start.y = entry->position.y + height;
        start.z = entry->position.z;
        query->targetPos = start;
        query->targetDir = down;
        query->targetDistance = 5.01f + height;
        query->userWork = (void *) mp->unknown_0x18;
        query->user0 = mask;
    }
    fn_80070F9C(queries, count, fn_8013DA64, 30.0f);
    entry = first;
    for (i = 0; i < count; i++, entry = entry->next)
    {
        hit = NULL;
        if (queries[i].unkHitObj)
        {
            point = queries[i].hitPos;
            if (point.y < entry->position.y && fabsf(point.y - entry->position.y) >= 2.0f)
            {
                if (fabsf(point.y - entry->position.y) <= fabsf(speeds[i]))
                    hit = queries[i].unkHitObj;
            }
            else if (fabsf(point.y - entry->position.y) <= step)
                hit = queries[i].unkHitObj;
        }
        entry->floor = hit;
        if ((entry->flags & 0x40) && (hitGetAttr(hit) & 0x4000000))
            continue;
        if (entry->flags & 0x30)
        {
            if (entry->flags & 0x10)
                entry->floor = NULL;
            else if (hit)
            {
                entry->position.y = point.y;
                entry->flags &= ~0x30;
                fn_8015A20C(entry, 0);
            }
        }
        else if (hit)
        {
            entry->position.y = point.y;
            entry->flags &= ~0x30;
        }
        else if (!(entry->flags & 0x60))
        {
            entry->flags &= ~0x10;
            entry->flags |= 0x20;
            fn_80144570(entry);
            fn_8015A20C(entry, 3);
        }
    }
    return count;
}

// NOT_DECOMPILED fn_8013DEC0

void fn_8013E140(MotionGroup * group)
{
    MotionEntry * entry = group->entries;
    for (s32 i = 0; i < group->count; i++, entry++)
    {
        if ((entry->flags & 1) && !(entry->flags & 4) && !entry->unknown_0xb0)
            fn_8013E1C0(entry);
    }
}

// NOT_DECOMPILED fn_8013E1C0
// NOT_DECOMPILED fn_8013E554

// Partial view used by the movement callers at 8015C500 and 8015D258.
typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ u8 unknown_0x04[0x10];
/* 0x14 */ Vec3 position;
/* 0x20 */ Vec3 target;
/* 0x2C */ u8 unknown_0x2c[0x24];
/* 0x50 */ f32 speed;
/* 0x54 */ f32 direction;
/* 0x58 */ u8 unknown_0x58[0xc];
/* 0x64 */ Vec3 velocity;
/* 0x70 */ f32 width;
/* 0x74 */ f32 height;
/* 0x78 */ u8 unknown_0x78[4];
/* 0x7C */ Vec3 right;
/* 0x88 */ Vec3 up;
/* 0x94 */ Vec3 forward;
/* 0xA0 */ u8 unknown_0xa0[0x50];
/* 0xF0 */ f32 unknown_0xf0;
} MarioHitMovement;
OFFSET_ASSERT(MarioHitMovement, unknown_0xf0, 0xf0)

BOOL fn_8013E894(HitCheckQuery * query, HitObj * hit);
HitObj * fn_8013FC88(MarioHitMovement * move, Vec3 * pos, Vec3 * normal);
HitObj * fn_8013F9D4(MarioHitMovement * move, Vec3 * pos, f32 maxDrop);
HitObj * fn_8013E954(MarioHitMovement * move, Vec3 * pos);
HitObj * fn_8013ED1C(MarioHitMovement * move, Vec3 * pos, Vec3 * normal);
HitObj * fn_8013F07C(MarioHitMovement * move, Vec3 * pos, f32 * distance, f32 above, f32 below);
HitObj * fn_8013F50C(MarioHitMovement * move, Vec3 * pos);

BOOL fn_8013E894(HitCheckQuery * query, HitObj * hit)
{
    marioGetPtr();
    if (hit->attr & 0x60000000 & query->user0)
        return false;
    if (hit->attr & 0x80000)
        return false;
    if (hit->attr & 0x200)
        return false;
    if (hit->attr & 1)
        return false;
    if (!(hit->attr & 0x80000000))
        return true;

    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    return !(mobj->flag0 & 0x40100);
}

HitObj * fn_8013E954(MarioHitMovement * move, Vec3 * pos)
{
    marioGetPtr();
    if (!(move->flags & 0x40))
        return NULL;

    HitObj * obj;
    HitObj * hit;
    s32 i;
    HitCheckQuery queries[16];
    // The setup at 8015D258 clamps the size index to 0..4 (width at most 75).
    f32 offsets[16];
    Vec3 start, vertical, dir, local, point, offset, normal;
    f32 reach;
    f32 nearest;
    f32 radius = 0.5f * move->width;
    f32 height = move->height;
    f32 step = move->speed * move->velocity.y;
    if (step < 1.0f)
        reach = 1.0f + height;
    else
        reach = height + fabsf(step);
    PSVECScale(&move->up, &offset, 0.5f * height);
    PSVECAdd(&move->position, &offset, &start);
    vertical = move->up;
    u32 mask = !marioCheck3d() ? 0x20000000u : 0x40000000u;
    f32 sine, cosine;
    sincosf(move->direction, &sine, &cosine);
    PSVECScale(&move->right, &dir, sine);
    PSVECScale(&move->forward, &offset, cosine);
    PSVECAdd(&dir, &offset, &dir);

    s32 count = 0;
    offsets[count++] = 0.0f;
    for (f32 d = 25.0f; d < radius; d += 25.0f)
    {
        offsets[count] = d;
        offsets[count + 1] = -d;
        count += 2;
    }
    offsets[count] = radius;
    count++;
    offsets[count] = -radius;
    count++;
    for (i = 0; i < count; i++)
    {
        PSVECScale(&dir, &offset, offsets[i]);
        PSVECAdd(&start, &offset, &queries[i].targetPos);
        queries[i].targetDir = vertical;
        queries[i].targetDistance = reach;
        queries[i].user0 = mask;
    }

    marioGravityDotProduct(pos, &local);
    fn_80070F9C(queries, count, fn_8013E894, radius);
    nearest = -1.0f;
    f32 y = local.y;
    hit = NULL;
    for (i = 0; i < count; i++)
    {
        obj = queries[i].unkHitObj;
        if (!obj)
            continue;
        marioGravityDotProduct(&queries[i].hitPos, &point);
        marioGravityDotProduct(&queries[i].hitNormal, &normal);
        f32 angle = angleABf(0.0f, 0.0f, sqrtf(normal.x * normal.x + normal.z * normal.z),
                             -normal.y);
        if (angle <= 130.0f && angle >= 50.0f)
            continue;

        point.y = (s32) (100.0f * point.y + 0.5f * height) / 100.0f;
        if (local.y + height >= point.y)
        {
            y = point.y;
            nearest = 0.0f;
            hit = obj;
        }
        else
        {
            f32 gap = point.y - local.y - height;
            if (!hit && (nearest < 0.0f || nearest > gap))
                nearest = gap;
        }
    }
    local.y = y;
    marioApplyGravity(&local, pos);
    return hit;
}

HitObj * fn_8013ED1C(MarioHitMovement * move, Vec3 * pos, Vec3 * normal)
{
    marioGetPtr();
    HitObj * hit;
    s32 i;
    HitCheckQuery queries[16];
    // The setup at 8015D258 clamps the size index to 0..4 (width at most 75).
    f32 offsets[16];
    Vec3 start, vertical, dir, hitNormal, offset;
    f32 step;
    f32 reach;
    f32 radius = 0.5f * (0.75f * move->width);
    f32 halfHeight = 0.5f * move->height;
    if (move->flags & 0x40)
    {
        step = move->speed * move->velocity.y;
        if (step > -1.0f)
            reach = 1.0f + halfHeight;
        else
            reach = halfHeight + fabsf(step);
    }
    else
        reach = halfHeight + ((move->flags & 0x10) ? fabsf(move->unknown_0xf0) : 10.0f);

    PSVECScale(&move->up, &offset, halfHeight);
    PSVECAdd(&move->position, &offset, &start);
    PSVECScale(&move->up, &vertical, -1.0f);
    u32 mask = !marioCheck3d() ? 0x20000000u : 0x40000000u;
    f32 sine, cosine;
    sincosf(move->direction, &sine, &cosine);
    PSVECScale(&move->right, &dir, sine);
    PSVECScale(&move->forward, &offset, cosine);
    PSVECAdd(&dir, &offset, &dir);

    s32 count = 0;
    offsets[count++] = 0.0f;
    for (f32 d = 25.0f; d < radius; d += 25.0f)
    {
        offsets[count] = d;
        offsets[count + 1] = -d;
        count += 2;
    }
    offsets[count] = radius;
    count++;
    offsets[count] = -radius;
    count++;
    for (i = 0; i < count; i++)
    {
        PSVECScale(&dir, &offset, offsets[i]);
        PSVECAdd(&start, &offset, &queries[i].targetPos);
        queries[i].targetDir = vertical;
        queries[i].targetDistance = reach;
        queries[i].user0 = mask;
    }

    fn_80070F9C(queries, count, fn_8013E894, radius);
    f32 y = PSVECDotProduct(&move->up, &move->position);
    f32 nearest = 10000.0f;
    f32 hitY;
    hit = NULL;
    for (i = 0; i < count; i++)
    {
        if (!queries[i].unkHitObj)
            continue;
        f32 floorY = PSVECDotProduct(&move->up, &queries[i].hitPos);
        BOOL close = false;
        if (move->flags & 0x10)
        {
            if (fabsf(y - floorY) < fabsf(move->unknown_0xf0))
                close = true;
        }
        else if (fabsf(y - floorY) < 10.0f)
            close = true;
        if (close && nearest > queries[i].targetDistance)
        {
            hitY = floorY;
            nearest = queries[i].targetDistance;
            hitNormal = queries[i].hitNormal;
            hit = queries[i].unkHitObj;
        }
    }
    if (hit)
    {
        PSVECScale(&move->up, &offset, hitY - y);
        PSVECAdd(pos, &offset, pos);
        *normal = hitNormal;
        return hit;
    }
    return NULL;
}

HitObj * fn_8013F07C(MarioHitMovement * move, Vec3 * pos, f32 * distance, f32 above, f32 below)
{
    MarioWork * mp = marioGetPtr();
    HitCheckQuery queries[8];
    Vec3 start, down, dir, from, to, offset;
    f32 depth = above + below;
    PSVECScale(&mp->gravUnitUp, &offset, above);
    PSVECAdd(pos, &offset, &start);
    if (mp->flags & MARIO_FLAG_BG_MODE)
        start.z += 0.5f * move->width;
    PSVECScale(&mp->gravUnitUp, &down, -1.0f);
    u32 mask = !marioCheck3d() ? 0x20000000u : 0x40000000u;

    marioGravityDotProduct(pos, &from);
    marioGravityDotProduct(&mp->position, &to);
    if (!marioCheck3d())
    {
        Vec3 axis;
        sincosf(mp->unknown_0x170, &axis.x, &axis.z);
        axis.y = 0.0f;
        PSVECSubtract(&to, &from, &offset);
        PSVECScale(&axis, &offset, PSVECDotProduct(&axis, &offset));
        PSVECAdd(&from, &offset, &from);
    }
    if (from.x == to.x && from.z == to.z)
        from.z -= 1.0f;

    f32 sine, cosine;
    sincosf(angleABf(from.x, from.z, to.x, to.z), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &dir, sine);
    PSVECScale(&mp->gravUnitForward, &offset, cosine);
    PSVECAdd(&dir, &offset, &dir);
    dir.x = roundCollisionCoord(&dir.x);
    dir.y = roundCollisionCoord(&dir.y);
    dir.z = roundCollisionCoord(&dir.z);

    f32 d;
    f32 length = distABf(from.x, from.z, to.x, to.z);
    s32 count = 0;
    for (d = 0.0f; d < length && count < 8; d += 25.0f)
    {
        PSVECScale(&dir, &offset, d);
        PSVECAdd(&start, &offset, &queries[count].targetPos);
        queries[count].targetDir = down;
        queries[count].targetDistance = depth;
        queries[count].user0 = mask;
        count++;
    }
    fn_80070F9C(queries, count, fn_8013E894, length);

    *distance = 10000.0f;
    HitObj * hit = NULL;
    for (s32 i = 0; i < count; i++)
    {
        if (queries[i].unkHitObj)
        {
            f32 rounded = roundCollisionCoord(&queries[i].targetDistance);
            if (*distance > rounded)
            {
                hit = queries[i].unkHitObj;
                *pos = queries[i].hitPos;
                *distance = rounded;
            }
        }
    }
    if (hit)
        return hit;

    *pos = mp->position;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        pos->z += 0.5f * move->width;
    return NULL;
}

HitObj * fn_8013F50C(MarioHitMovement * move, Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    HitCheckQuery queries[4];
    Vec3 dir, offset, target;
    f32 distance;

    PSVECSubtract(&move->target, &mp->position, &dir);
    if (!marioCheck3d())
        dir.z = 0.0f;
    f32 length = PSVecMag(&dir);
    if (0.0f == length)
    {
        *pos = mp->position;
        return NULL;
    }

    PSVECNormalize(&dir, &dir);
    f32 reach = length + 0.5f * move->width;
    u32 mask = !marioCheck3d() ? 0x20000000u : 0x40000000u;
    s32 count = 0;
    for (f32 y = 5.0f; count < 4 && y < move->height; y += 25.0f)
    {
        PSVECScale(&mp->gravUnitUp, &offset, y);
        PSVECAdd(&mp->position, &offset, &queries[count].targetPos);
        queries[count].targetDir = dir;
        queries[count].targetDistance = reach;
        queries[count].user0 = mask;
        count++;
    }
    if (count < 4)
    {
        PSVECScale(&mp->gravUnitUp, &offset, move->height);
        PSVECAdd(&mp->position, &offset, &queries[count].targetPos);
        queries[count].targetDir = dir;
        queries[count].targetDistance = reach;
        queries[count].user0 = mask;
        count++;
    }
    fn_80070F9C(queries, count, fn_8013E894, move->height);

    f32 nearest = 10000.0f;
    for (s32 i = 0; i < count; i++)
    {
        if (queries[i].unkHitObj && queries[i].targetDistance < nearest)
            nearest = queries[i].targetDistance;
    }
    if (nearest >= 10000.0f)
        target = move->target;
    else
    {
        PSVECScale(&dir, &offset, nearest - 0.5f * move->width);
        PSVECAdd(&mp->position, &offset, &target);
    }

    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        *pos = target;
        if (mp->flags & MARIO_FLAG_BG_MODE)
            pos->z += 0.5f * move->width;
        return NULL;
    }

    HitObj * hit = fn_8013F07C(move, &target, &distance, 10.0f, 10.0f);
    *pos = target;
    return hit;
}

// NOT_DECOMPILED fn_8013F7FC

HitObj * fn_8013F9D4(MarioHitMovement * move, Vec3 * pos, f32 maxDrop)
{
    marioGetPtr();
    f32 reach;
    f32 nearest;
    HitObj * hit;
    s32 i;
    HitCheckQuery queries[16];
    f32 offsets[16];
    Vec3 start, down, dir, point, offset;
    f32 radius = 0.5f * (0.75f * move->width);
    f32 halfHeight = 0.5f * move->height;
    reach = 0.1f + (halfHeight + maxDrop);
    PSVECScale(&move->up, &offset, halfHeight);
    PSVECAdd(&move->position, &offset, &start);
    PSVECScale(&move->up, &down, -1.0f);
    u32 mask = !marioCheck3d() ? 0x20000000u : 0x40000000u;
    f32 sine, cosine;
    sincosf(reviseAngle(180.0f + move->direction), &sine, &cosine);
    PSVECScale(&move->right, &dir, sine);
    PSVECScale(&move->forward, &offset, cosine);
    PSVECAdd(&dir, &offset, &dir);

    s32 count = 0;
    offsets[count++] = 0.0f;
    for (f32 d = 25.0f; d < radius; d += 25.0f)
    {
        offsets[count] = d;
        count++;
    }
    for (i = 0; i < count; i++)
    {
        PSVECScale(&dir, &offset, offsets[i]);
        PSVECAdd(&start, &offset, &queries[i].targetPos);
        queries[i].targetDir = down;
        queries[i].targetDistance = reach;
        queries[i].user0 = mask;
    }
    fn_80070F9C(queries, count, fn_8013E894, radius);

    f32 y = PSVECDotProduct(&move->up, &move->position);
    nearest = 10000.0f;
    hit = NULL;
    for (i = 0; i < count; i++)
    {
        if (!queries[i].unkHitObj)
            continue;
        f32 drop = y - PSVECDotProduct(&move->up, &queries[i].hitPos);
        if (drop > 5.0f && drop < maxDrop && nearest > queries[i].targetDistance)
        {
            nearest = queries[i].targetDistance;
            point = queries[i].hitPos;
            hit = queries[i].unkHitObj;
        }
    }
    if (hit)
    {
        *pos = point;
        return hit;
    }
    *pos = move->position;
    return NULL;
}

HitObj * fn_8013FC88(MarioHitMovement * move, Vec3 * pos, Vec3 * normal)
{
    marioGetPtr();
    HitCheckQuery queries[4];
    Vec3 dir, offset;
    u32 mask = !marioCheck3d() ? 0x20000000u : 0x40000000u;
    f32 sine, cosine;
    sincosf(reviseAngle(180.0f + move->direction), &sine, &cosine);
    PSVECScale(&move->right, &dir, sine);
    PSVECScale(&move->forward, &offset, cosine);
    PSVECAdd(&dir, &offset, &dir);

    for (s32 i = 0; i < 2; i++)
    {
        switch (i)
        {
            case 0:
                PSVECScale(&move->up, &offset, -1.0f);
                PSVECAdd(&move->position, &offset, &queries[i].targetPos);
                break;
            case 1:
                PSVECScale(&move->up, &offset, -5.0f);
                PSVECAdd(&move->position, &offset, &queries[i].targetPos);
                break;
        }
        queries[i].targetDir = dir;
        queries[i].targetDistance = 5.0f + move->width;
        queries[i].user0 = mask;
    }
    fn_80070F9C(queries, 2, fn_8013E894, 10.0f);
    for (s32 i = 0; i < 2; i++)
    {
        if (queries[i].unkHitObj)
        {
            *pos = queries[i].hitPos;
            *normal = queries[i].hitNormal;
            return queries[i].unkHitObj;
        }
    }
    return NULL;
}

// NOT_DECOMPILED fn_8013FE70

BOOL fn_801403A4(HitCheckQuery * query, HitObj * hit)
{
    marioGetPtr();
    if (hit->attr & 0x60000000 & query->user0)
        return false;
    if (hit->attr & 0x80000)
        return false;
    if (hit->attr & 0x200)
        return false;
    if (hit->attr & 1)
        return false;
    if (hit->attr & 0x80)
        return false;
    if (!(hit->attr & 0x80000000))
        return true;

    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    return !(mobj->flag0 & 0x40100);
}

BOOL fn_80140474(HitCheckQuery * query, HitObj * hit)
{
    if (!fn_801403A4(query, hit))
        return false;
    if ((hitGetAttr(hit) & 0x80000000) && !(hit->owner.mobj->flag0 & 0x800))
        return false;
    return true;
}

HitObj * fn_801404DC(Vec3 * pos, s32 mode, BOOL background, f32 width, f32 depth, f32 step)
{
    MarioWork * mp = marioGetPtr();
    s32 j;
    HitObj * obj;
    HitObj * hit;
    s32 i;
    f32 reach;
    f32 nearest;
    f32 y;
    HitCheckQuery queries[8];
    Vec3 down, start, local, point, offset, result;
    depth = fabsf(depth);
    depth += 0.01f;
    reach = 5.0f + fabsf(step);
    f32 radius = 0.375f * width;
    f32 threshold = 2.0f;
    PSVECScale(&mp->gravUnitUp, &offset, reach);
    PSVECAdd(pos, &offset, &start);
    PSVECScale(&mp->gravUnitUp, &down, -1.0f);
    u32 mask = mode == 1 ? 0x40000000u : 0x20000000u;
    reach += depth;
    for (i = 0; i < 5; i++)
    {
        switch (i)
        {
            case 0:
                queries[i].targetPos = start;
                break;
            case 1:
                PSVECScale(&mp->gravUnitRight, &offset, radius);
                PSVECAdd(&start, &offset, &queries[i].targetPos);
                break;
            case 2:
                PSVECScale(&mp->gravUnitRight, &offset, -radius);
                PSVECAdd(&start, &offset, &queries[i].targetPos);
                break;
            case 3:
                PSVECScale(&mp->gravUnitForward, &offset, radius);
                PSVECAdd(&start, &offset, &queries[i].targetPos);
                break;
            case 4:
                PSVECScale(&mp->gravUnitForward, &offset, -radius);
                PSVECAdd(&start, &offset, &queries[i].targetPos);
                break;
        }
        queries[i].targetDir = down;
        queries[i].targetDistance = reach;
        queries[i].userWork = NULL;
        queries[i].user0 = mask;
    }
    marioGravityDotProduct(pos, &local);
    fn_80070F9C(queries, i, background ? fn_80140474 : fn_801403A4, width);

    y = local.y;
    nearest = 10000.0f;
    hit = NULL;
    for (j = 0; j < i; j++)
    {
        obj = queries[j].unkHitObj;
        if (!obj)
            continue;
        marioGravityDotProduct(&queries[j].hitPos, &point);
        if (point.y < local.y && fabsf(point.y - local.y) >= threshold)
        {
            if (fabsf(point.y - local.y) <= fabsf(step) && nearest > queries[j].targetDistance)
            {
                y = point.y;
                hit = obj;
                nearest = queries[j].targetDistance;
            }
        }
        else if (fabsf(point.y - local.y) <= 11.0f && nearest > queries[j].targetDistance)
        {
            y = point.y;
            hit = obj;
            nearest = queries[j].targetDistance;
        }
    }
    if (hit)
    {
        result.x = local.x;
        result.z = local.z;
        result.y = y;
        marioApplyGravity(&result, pos);
    }
    return hit;
}

static inline f32 probeSlope(Vec3 * normal)
{
    Vec3 local;
    marioGravityDotProduct(normal, &local);
    return angleABf(0.0f, 0.0f, sqrtf(local.x * local.x + local.z * local.z), -local.y);
}

HitObj * fn_8014082C(Vec3 * pos, s32 mode, BOOL background, f32 width, f32 height, f32 step)
{
    MarioWork * mp = marioGetPtr();
    HitObj * obj;
    HitObj * hit;
    s32 j;
    HitCheckQuery * query;
    s32 i;
    f32 reach;
    f32 radius;
    HitCheckQuery queries[8];
    Vec3 start, local, point, offset;
    radius = 0.5f * (0.8f * width - 0.5f);
    reach = height + step;
    u32 mask = mode == 1 ? 0x40000000u : 0x20000000u;
    PSVECScale(&mp->gravUnitUp, &offset, 0.5f * height);
    PSVECAdd(pos, &offset, &start);
    query = queries;
    for (i = 0; i < 5; i++, query++)
    {
        switch (i)
        {
            case 0:
                query->targetPos = start;
                break;
            case 1:
                PSVECScale(&mp->gravUnitRight, &offset, radius);
                PSVECAdd(&start, &offset, &query->targetPos);
                break;
            case 2:
                PSVECScale(&mp->gravUnitRight, &offset, -radius);
                PSVECAdd(&start, &offset, &query->targetPos);
                break;
            case 3:
                PSVECScale(&mp->gravUnitForward, &offset, radius);
                PSVECAdd(&start, &offset, &query->targetPos);
                break;
            case 4:
                PSVECScale(&mp->gravUnitForward, &offset, -radius);
                PSVECAdd(&start, &offset, &query->targetPos);
                break;
        }
        query->targetDir = mp->gravUnitUp;
        query->targetDistance = reach;
        query->userWork = NULL;
        query->user0 = mask;
        query->user1 = 0;
    }
    marioGravityDotProduct(pos, &local);
    fn_80070F9C(queries, i, background ? fn_80140474 : fn_801403A4, width);

    f32 nearest = -1.0f;
    f32 y = local.y;
    hit = NULL;
    for (j = 0; j < i; j++)
    {
        obj = queries[j].unkHitObj;
        if (!obj)
            continue;
        marioGravityDotProduct(&queries[j].hitPos, &point);
        f32 angle = probeSlope(&queries[j].hitNormal);
        if (angle <= 130.0f && angle >= 50.0f)
            continue;

        point.y = (s32) (100.0f * point.y + 0.5f * height) / 100.0f;
        if (local.y + height >= point.y)
        {
            y = point.y;
            nearest = 0.0f;
            hit = obj;
        }
        else
        {
            f32 gap = point.y - local.y - height;
            if (!hit && (nearest < 0.0f || nearest > gap))
                nearest = gap;
        }
    }
    local.y = y;
    marioApplyGravity(&local, pos);
    return hit;
}

static inline f32 roundProbeDirection(const f32 * value)
{
    return (s32) (10000.0f * *value + (*value > 0.0f ? 0.5f : -0.5f)) / 10000.0f;
}

static inline void makeProbeDirection(Vec3 * dir, f32 sine, f32 cosine)
{
    MarioWork * mp = marioGetPtr();
    Vec3 offset;
    PSVECScale(&mp->gravUnitRight, dir, sine);
    PSVECScale(&mp->gravUnitForward, &offset, cosine);
    PSVECAdd(dir, &offset, dir);
    dir->x = roundProbeDirection(&dir->x);
    dir->y = roundProbeDirection(&dir->y);
    dir->z = roundProbeDirection(&dir->z);
}

HitObj * fn_80140BDC(Vec3 * pos, BOOL is3d, BOOL background, BOOL checkSlope, f32 width,
                     f32 height, f32 distance, f32 angle)
{
    MarioWork * mp = marioGetPtr();
    HitCheckQuery queries[4];
    Vec3 dir, normal, offset;
    f32 heights[4];
    HitObj * hit;
    s32 i;
    HitObj * obj;
    f32 sine, cosine;
    sincosf(angle, &sine, &cosine);
    heights[0] = 0.72f * height;
    f32 radius = 0.5f * width;
    heights[1] = 8.0f;
    heights[2] = 2.0f;
    f32 reach = radius + distance;
    makeProbeDirection(&dir, sine, cosine);

    u32 mask = !is3d ? 0x20000000u : 0x40000000u;
    for (i = 0; i < 3; i++)
    {
        PSVECScale(&mp->gravUnitUp, &offset, heights[i]);
        PSVECAdd(pos, &offset, &queries[i].targetPos);
        queries[i].targetDir = dir;
        queries[i].targetDistance = reach;
        queries[i].userWork = NULL;
        queries[i].user0 = mask;
    }
    f32 span = fabsf(heights[2] - heights[0]);
    fn_80070F9C(queries, 3, background ? fn_80140474 : fn_801403A4, span);

    hit = NULL;
    for (i = 0; i < 3; i++)
    {
        obj = queries[i].unkHitObj;
        if (!obj)
            continue;
        if (checkSlope && !(probeSlope(&queries[i].hitNormal) > 50.0f))
            continue;
        if (!hit || queries[i].targetDistance < reach)
        {
            normal = queries[i].hitNormal;
            hit = obj;
            reach = queries[i].targetDistance;
        }
    }

    if (hit)
    {
        f32 nx = PSVECDotProduct(&mp->gravUnitRight, &normal);
        f32 nz = PSVECDotProduct(&mp->gravUnitForward, &normal);
        f32 z = cosine * distance;
        f32 x = sine * distance;
        f32 dot = x * nx + z * nz;
        x = 0.5f * (x - dot * nx);
        z = 0.5f * (z - dot * nz);
        PSVECScale(&mp->gravUnitRight, &offset, x);
        PSVECAdd(pos, &offset, pos);
        PSVECScale(&mp->gravUnitForward, &offset, z);
        PSVECAdd(pos, &offset, pos);
        return hit;
    }
    PSVECScale(&mp->gravUnitRight, &offset, distance * sine);
    PSVECAdd(pos, &offset, pos);
    PSVECScale(&mp->gravUnitForward, &offset, distance * cosine);
    PSVECAdd(pos, &offset, pos);
    return NULL;
}

// The filter remains a separate call from fn_801410CC in US0.
#pragma dont_inline on
BOOL fn_80141030(HitCheckQuery * query, HitObj * hit)
{
    (void) query;
    marioGetPtr();
    if (hit->attr & 0x80000)
        return false;
    if (hit->attr & 0x200)
        return false;
    if (hit->attr & 1)
        return false;
    if (!(hit->attr & 0x80000000))
        return true;

    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    return !(mobj->flag0 & 0x40100);
}
#pragma dont_inline reset

BOOL fn_801410CC(HitCheckQuery * query, HitObj * hit)
{
    if (fn_80141030(query, hit))
        return true;
    if (!(hitGetAttr(hit) & 0x80000000))
        return false;
    if (hit->owner.mobj->flag0 & 0x800)
        return true;
    return false;
}

// Partial view of the object passed by fn_8016192C.
typedef struct
{
/* 0x00 */ u16 flags;
/* 0x02 */ s16 is3d;
/* 0x04 */ u8 unknown_0x04[0x24];
/* 0x28 */ f32 radius;
/* 0x2C */ u8 unknown_0x2c[8];
/* 0x34 */ Vec3 position;
} MarioHitSource;
OFFSET_ASSERT(MarioHitSource, position, 0x34)

void fn_8014112C(MarioHitSource * source);

void fn_8014112C(MarioHitSource * source)
{
    MarioWork * mp = marioGetPtr();
    HitObj * hits[30];
    Vec3 center, offset;
    PSVECScale(&mp->gravUnitUp, &offset, 12.5f);
    PSVECAdd(&source->position, &offset, &center);
    BOOL is2d = source->is3d == 0;
    HitFilterCallback * filter = (source->flags & 0x800) ? fn_801410CC : fn_80141030;
    s32 count = fn_80071E2C(filter, is2d, hits, 30, center.x, center.y, center.z,
                            source->radius);
    for (s32 i = 0; i < count; i++)
        mp->hitObjs_0xc44[i] = hits[i];
    mp->numHitObjs_0xc44 = count;
}

BOOL fn_801412A8(HitCheckQuery * query, HitObj * hit)
{
    u32 attr = hitGetAttr(hit);
    if (attr & query->user0)
        return false;
    if (attr & 0x80000)
        return false;
    if (!(attr & 0x80000000))
        return true;

    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    if (mobj->flag0 & 0x100)
        return false;
    if (marioGetPtr()->flags & MARIO_FLAG_BG_MODE)
        return (mobj->flag0 & 0x800) != 0;
    return true;
}

HitObj * fn_80141364(Vec3 * dir, BOOL checkAbove, s32 mode, f32 x, f32 y, f32 z, f32 radius);

HitObj * fn_80141364(Vec3 * dir, BOOL checkAbove, s32 mode, f32 x, f32 y, f32 z, f32 radius)
{
    MarioWork * mp = marioGetPtr();
    HitObj * hit = fn_8006F364(fn_801412A8, dir, mode, x, y, z, radius);
    if (hit || !checkAbove)
        return hit;

    HitCheckQuery queries[9];
    Vec3 direction, pos, offset;
    direction = *dir;
    u32 mask = mode ? 0x20000000UL : 0x40000000UL;
    pos = (Vec3) {x, y, z};
    // US0 computes the scaled offset but adds the unscaled direction here.
    PSVECScale(&direction, &offset, -0.5f * radius);
    PSVECAdd(&pos, &direction, &pos);
    queries[0].targetPos = pos;
    queries[0].targetDir = direction;
    queries[0].targetDistance = radius;
    queries[0].user0 = mask;
    HitCheckQuery * query = &queries[1];
    s32 count = 1;
    for (f32 height = 25.0f; height < radius && count < 9; height += 25.0f)
    {
        PSVECScale(&mp->gravUnitUp, &offset, height);
        PSVECAdd(&pos, &offset, &query[0].targetPos);
        query[0].targetDir = direction;
        query[0].targetDistance = radius;
        query[0].user0 = mask;
        // US0 overwrites the lower sample with a second upper sample.
        PSVECSubtract(&pos, &offset, &query[1].targetPos);
        PSVECAdd(&pos, &offset, &query[1].targetPos);
        query[1].targetDir = direction;
        query[1].targetDistance = radius;
        query[1].user0 = mask;
        count += 2;
        query += 2;
    }
    fn_80070F9C(queries, count, fn_801412A8, radius);
    query = queries;
    for (s32 i = 0; i < count; i++, query++)
    {
        hit = query->unkHitObj;
        if (hit)
            return hit;
    }
    return NULL;
}

// NOT_DECOMPILED fn_801415D0
// NOT_DECOMPILED fn_80141848
// NOT_DECOMPILED fn_801418D0
// NOT_DECOMPILED fn_80141A14
// NOT_DECOMPILED fn_80141A94
// NOT_DECOMPILED fn_80141B70
// NOT_DECOMPILED fn_80141D04
// NOT_DECOMPILED fn_80141F30
// NOT_DECOMPILED fn_801420D8
// NOT_DECOMPILED fn_8014218C

void fn_801421C4(f32 springParam)
{
    marioGetPtr()->motTempF[6] = springParam;
    marioChgMotSub(MOT_SPRING, 1);
}

// NOT_DECOMPILED fn_80142200
// NOT_DECOMPILED fn_80142358
// NOT_DECOMPILED fn_80142464
// NOT_DECOMPILED fn_801424F8
// NOT_DECOMPILED marioJumpNpc
// NOT_DECOMPILED fn_801427EC
// NOT_DECOMPILED fn_80142864
}
