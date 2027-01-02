#include <common.h>
#include <spm/fairy.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <spm/spmario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_status.h>
#include <spm/memory.h>
#include <spm/animdrv.h>
#include <spm/effdrv.h>
#include <spm/mario_sbr.h>
#include <spm/mot_walk.h>
#include <msl/string.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <spm/mario.h>

extern "C" {

EffEntry * fn_800D0680(s32 type, f32 x, f32 y, f32 z, f32 scale);
HitObj * fn_80140BDC(Vec3 * pos, BOOL is3d, BOOL background, BOOL checkSlope, f32 width,
                     f32 height, f32 distance, f32 angle);
void fn_80113690(SpaceSwimEntry * entry, s32 level, s32 index, BOOL special);
s32 fn_8011396C(SpaceSwimEntry * entry, s32 count, s32 level, s32 index, BOOL special);
s32 fn_80113B3C(SpaceSwimEntry * entry, s32 count, s32 level, s32 index, BOOL special);
void fn_80113F0C(BOOL special);
void fn_80112FB4(Vec3 * origin);
void fn_80114094();
void fn_80114CF0(s32 cameraId, void * param);
void fn_80114DDC(s32 cameraId, void * param);
void fn_80114548();
bool fn_801151E8();
void fn_80116DE4(f32 bounceEjection, f32 jumpEjection, Vec3 * direction, BOOL moving, NPCEntry * npc);
void fn_80115DE8();
void fn_80116B40(Vec3 * origin);
void fn_8011596C();

// Partial view of the work of the shot effect made by fn_800D0680.
typedef struct
{
/* 0x0 */ u8 unknown_0x0[4];
/* 0x4 */ Vec3 position;
} ShotEffWork;

static inline f32 roundSwimDirection(const f32 * value)
{
    return (s32) (1000.0f * *value + (*value >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
}

extern f32 lbl_803E6940[7];
EffEntry * fn_8024FBCC(s32 param_1);
void fn_8024FFF4(EffEntry * effect, s32 param_2);
void fn_8015F378(s32 type, Vec3 pos, u32 flags);
bool fn_801508B0();
bool fn_80150A30();
bool fn_80150AB0();
s32 fn_80147D7C();
void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir);
void fn_80112AC8();
f32 fn_8011209C();
f32 fn_801120AC();
void fn_801120BC();
void fn_80112168(MarioWork * mp);
void fn_80112A10(MarioWork * mp);
void fn_80112CD0();
BOOL fn_80113254();
f32 fn_801132A0();
void fn_8011334C();
void fn_80113448();
void fn_801135B0(SpaceSwimWork * work, s32 mode);
SpaceSwimWork * fn_80114F14();
s32 fn_80114F4C();
SpaceSwimEntry * fn_80114F98();
void fn_80114FEC(SpaceSwimEntry * entry);
bool fn_80115014();
bool fn_801150A8();
bool fn_8011513C();
bool fn_80115328();
void fn_801153C4();
bool fn_801154A4();
void fn_80115578();
u8 fn_80115754();
bool fn_801157C8();
void fn_8011584C();
void fn_80116820(MarioWork * mp);
void fn_80116A90();
BOOL fn_80116D88();
BOOL fn_8011708C();
void fn_801170D8();
f32 fn_8011721C();

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 poseId; // -1 if none
/* 0x08 */ const char * anim;
/* 0x0C */ Vec3 pos;
/* 0x18 */ f32 angle;
/* 0x1C */ f32 targetAngle;
} SpaceSwimPose;
SIZE_ASSERT(SpaceSwimPose, 0x20)

typedef struct
{
/* 0x00 */ s8 speedLevel;
/* 0x01 */ s8 powerLevel;
/* 0x02 */ s8 missileLevel;
/* 0x03 */ s8 poseCount;
/* 0x04 */ s8 barrierCount;
/* 0x05 */ s8 unknown_0x5;
/* 0x06 */ s8 unknown_0x6;
/* 0x07 */ s8 missileVariant;
/* 0x08 */ EffEntry * effect;
/* 0x0C */ SpaceSwimPose poses[3];
} SpaceSwimHeader;
SIZE_ASSERT(SpaceSwimHeader, 0x6c)

static inline SpaceSwimHeader * getHeader()
{
    SpaceSwimWork * work = fn_80114F14();
    if (work == NULL)
        return NULL;
    if (work->mode)
        return (SpaceSwimHeader *) work->data;
    return NULL;
}

static inline SpaceSwimPose * getPoses()
{
    SpaceSwimHeader * header = getHeader();
    return header != NULL ? header->poses : NULL;
}

void fn_80113D64(SpaceSwimPose * pose);

static inline void setPoseAnim(SpaceSwimPose * pose, const char * name)
{
    if (pose->poseId >= 0 && (pose->anim == NULL || strcmp(pose->anim, name) != 0))
    {
        animPoseSetAnim(pose->poseId, name, true);
        pose->anim = name;
    }
}

void fn_801140C8(SpaceSwimPose * pose, Vec3 * origin, f32 distance);

static inline bool poseLooped(SpaceSwimPose * pose)
{
    if (pose->poseId < 0)
        return true;
    return animPoseGetLoopTimes(pose->poseId) >= 1.0f;
}

static inline void updatePoseAnim(SpaceSwimPose * pose, bool useA2)
{
    if (useA2)
    {
        if (strcmp(pose->anim, "A_2") == 0)
        {
            if (poseLooped(pose))
                setPoseAnim(pose, "S_7");
        }
        else
            setPoseAnim(pose, "S_7");
    }
    else
    {
        if (strcmp(pose->anim, "A_1") == 0)
        {
            if (poseLooped(pose))
                setPoseAnim(pose, "S_6");
        }
        else
            setPoseAnim(pose, "S_6");
    }
}

static inline void startSinking(MarioWork * mp, MarioJumpFallPara * jump)
{
    jump->nextJumpAccel = lbl_803E6940[1];
    jump->nextParam_3 = lbl_803E6940[2];
    jump->nextParam_4 = lbl_803E6940[3];
    marioSetJumpParaDirect(jump->nextSpeedY, jump->nextJumpAccel, jump->nextParam_3,
                           jump->nextParam_4);
    mp->flags &= ~0x10000;
    mp->flags |= 0x20000;
    mp->lastFallPeakPos = mp->position;
    mp->subMotionId++;
}

f32 fn_8011209C()
{
    return lbl_803E6940[5];
}

f32 fn_801120AC()
{
    return lbl_803E6940[6];
}

void fn_801120BC()
{
    MarioJumpFallPara * jump = &marioGetPtr()->jumpFallPara;
    fn_801443F0(jump);
    jump->nextJumpAccel = lbl_803E6940[1];
    jump->nextParam_3 = lbl_803E6940[2];
    jump->nextParam_4 = lbl_803E6940[3];
    if (marioGetPtr()->motionId == MOT_GUARD)
    {
        jump->nextSpeedY *= 0.22222222f;
        jump->nextJumpAccel *= 0.22222222f;
        jump->nextParam_3 *= 0.22222222f;
        jump->nextParam_4 *= 0.22222222f;
    }
    marioSetJumpParaDirect(jump->nextSpeedY, jump->nextJumpAccel, jump->nextParam_3,
                           jump->nextParam_4);
}

void fn_80112168(MarioWork * mp)
{
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        clear_hitobj_ride();
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        mp->airTimer = 0.0f;
        mp->motTime = 0.0f;
        mp->subMotionId = 0;
        mp->xzSpeed = 0.0f;
        mp->unknown_0x3ac = 0;
        mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
        marioChgPose("O_2B");
        fn_80144228(0.0f, 0.0f, 0.0f, 0.0f);
        mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
        mp->hitObjJumpFrom = mp->hitObjRide;
        mp->hitObjRide = NULL;
        fn_80113448();
    }

    if (!fn_80113254())
    {
        if (((mp->subMotionId >= 0 && mp->subMotionId <= 1) ||
             (mp->subMotionId >= 10 && mp->subMotionId <= 11)) &&
            fn_80150AB0())
            mp->subMotionId = 0;
        if (mp->subMotionId >= 0 && mp->subMotionId <= 1 &&
            (!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & 0x10))
            fn_80148134(mp, fn_801508B0() ? 2 : 1, true);

        const char * pose = mp->curPoseName;
        if (strncmp(pose, "O_2A", 4) == 0 || strncmp(pose, "O_2C", 4) == 0)
        {
            if (marioIsAnimFinished())
                marioChgPose("O_2B");
        }

        if (mp->character == PLAYER_MARIO && fn_80147D7C())
            return;
        if ((mp->character == PLAYER_PEACH || mp->character == PLAYER_BOWSER) && fn_80147D7C())
        {
            if (mp->character == PLAYER_PEACH && (mp->flags & 0x10000))
                return;
            fn_801443F0(jump);
            if (mp->flags & 0x10000)
                jump->nextSpeedY = lbl_803E6940[4];
            jump->nextJumpAccel = lbl_803E6940[1];
            jump->nextParam_3 = lbl_803E6940[2];
            jump->nextParam_4 = lbl_803E6940[3];
            jump->nextSpeedY = 0.22222222f * jump->nextSpeedY;
            jump->nextJumpAccel = 0.22222222f * jump->nextJumpAccel;
            jump->nextParam_3 = 0.22222222f * jump->nextParam_3;
            jump->nextParam_4 = 0.22222222f * jump->nextParam_4;
            marioSetJumpParaDirect(jump->nextSpeedY, jump->nextJumpAccel, jump->nextParam_3,
                                   jump->nextParam_4);
            mp->flags &= ~0x10000;
            mp->flags |= 0x20000;
            mp->lastFallPeakPos = mp->position;
            return;
        }
    }

    switch (mp->subMotionId)
    {
        case 0:
            fn_801443F0(jump);
            if (jump->nextSpeedY < lbl_803E6940[6])
                jump->nextSpeedY = lbl_803E6940[6];
            jump->nextSpeedY += lbl_803E6940[0];
            jump->nextJumpAccel = lbl_803E6940[1];
            jump->nextParam_3 = lbl_803E6940[2];
            jump->nextParam_4 = lbl_803E6940[3];
            if (jump->nextSpeedY > lbl_803E6940[5])
                jump->nextSpeedY = lbl_803E6940[5];
            marioSetJumpParaDirect(jump->nextSpeedY, jump->nextJumpAccel, jump->nextParam_3,
                                   jump->nextParam_4);
            mp->subMotionId++;
            mp->flags &= ~0x20000;
            mp->flags |= 0x10000;
            if (strncmp(mp->curPoseName, "O_2A", 4) != 0)
            {
                spsndSFXOn_3D("SFX_P_MARIO_WATER_BUBBLE1", &mp->position);
                marioChgPose("O_2A");
            }
            mp->lastJumpStartEndPos = mp->position;
            // fall through
        case 1:
            if (mp->hitObjHead != NULL)
            {
                marioSetJumpParaDirect(lbl_803E6940[4], -0.01f, 0.0f, 0.0f);
                if (mp->miscFlags & MARIO_MISC_FLAG_0x200)
                    mp->subMotionId = 20;
                else
                    mp->subMotionId = 10;
            }
            else
            {
                fn_80143A04(jump);
                mp->position.y += jump->speedY;
                fn_801443F0(jump);
                f32 speed = jump->nextSpeedY;
                if (mp->miscFlags & MARIO_MISC_FLAG_0x200)
                    mp->subMotionId = 20;
                else if (speed < 0.0f)
                    mp->subMotionId = 10;
            }
            break;

        case 10:
            fn_801443F0(jump);
            startSinking(mp, jump);
            break;

        case 20:
            fn_801443F0(jump);
            jump->nextSpeedY = 0.0f;
            startSinking(mp, jump);
            break;
        case 21:
            if (fn_80150AB0() && fn_80150A30())
            {
                // Jump out of the water
                fn_8011334C();
                mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
                if (fabsf(mp->position.y - mp->unknown_0x234) > fn_80130E40())
                    mp->position.y = mp->unknown_0x234 - fn_80130E40();
                mp->miscFlags |= MARIO_MISC_FLAG_WATER_JUMP;
                marioChgMot(MOT_JUMP);
            }
            else if (!(mp->miscFlags & MARIO_MISC_FLAG_0x200))
                mp->subMotionId = 10;
            break;

        case 30:
            if (mp->hitObjHead != NULL)
            {
                marioSetJumpParaDirect(lbl_803E6940[4], -0.01f, 0.0f, 0.0f);
                mp->subMotionId++;
            }
            else
            {
                fn_80143A04(jump);
                mp->position.y += jump->speedY;
                fn_801443F0(jump);
                if (jump->nextSpeedY < 0.0f)
                    mp->subMotionId++;
            }
            break;
        case 31:
            fn_801443F0(jump);
            startSinking(mp, jump);
            break;
        case 32:
            if (mp->lastJumpStartEndPos.y >= mp->position.y)
            {
                if (!(mp->miscFlags & 0x40000))
                    marioSetInvincibility(112.5f, 2);
                mp->miscFlags &= ~0x40000;
                mp->unknown_0x1478 = 0;
                mp->flags &= ~0x80;
                mp->miscFlags &= ~0x10000000;
                mp->dispFlags &= ~0x100;
                marioChgPose("O_2B");
                mp->subMotionId = 11;
            }
            break;
    }
}

void fn_80112A10(MarioWork * mp)
{
    if (mp->unknown_0x3ac == 4)
        mp->unknown_0x3ac = 0;
    mp->hitboxWidth = marioGetHitboxWidth();
    if (mp->motionId != MOT_JUMP)
        mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
    if (mp->subMotionId >= 30)
    {
        if (!(mp->miscFlags & 0x40000))
            marioSetInvincibility(75.0f, 2);
        mp->flags &= ~0x80;
        mp->unknown_0x1478 = 0;
        mp->miscFlags &= ~0x10000000;
        mp->dispFlags &= ~0x100;
    }
    mp->miscFlags &= ~0x40000;
}

// NOT_DECOMPILED fn_80112AC8

void fn_80112CD0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x10000000)
        return;
    fn_801443F0(&mp->jumpFallPara);
    if (mp->jumpFallPara.nextSpeedY <= 0.0f)
    {
        fn_80112AC8();
        return;
    }
    if (mp->motionId == MOT_JABARA || mp->motionId == MOT_THUDLEY_AIR)
    {
        MarioJumpFallPara jump = mp->jumpFallPara;
        marioChgMot2(MOT_SWIM);
        mp->jumpFallPara = jump;
    }
    else
        marioChgMot2(MOT_SWIM);
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->airTimer = 0.0f;
    mp->motTime = 0.0f;
    mp->unknown_0x3ac = 0;
    mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
    mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
    const char * pose = mp->curPoseName;
    if (strncmp(pose, "O_2A", 4) == 0 || strncmp(pose, "O_2C", 4) == 0)
    {
        if (marioIsAnimFinished())
            marioChgPose("O_2B");
    }
    else
        marioChgPose("O_2B");
    mp->subMotionId = 1;
    mp->flags |= 0x10000;
    mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
    mp->hitObjJumpFrom = mp->hitObjRide;
    mp->hitObjRide = NULL;
    fn_80113448();
}

void fn_80112FB4(Vec3 * origin)
{
    Vec3 delta;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SWIM)
    {
        marioChgMot2(MOT_SWIM);
        mp->airTimer = 0.0f;
        mp->motTime = 0.0f;
        mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
        fn_80113448();
    }
    mp->hitObjJumpFrom = mp->hitObjRide;
    mp->hitObjRide = NULL;
    if (mp->dispDirectionCurrent >= 90.0f && mp->dispDirectionCurrent <= 270.0f)
    {
        mp->dispDirectionCurrent = 180.0f;
        mp->dispDirectionTarget = 180.0f;
    }
    else
    {
        mp->dispDirectionCurrent = 0.0f;
        mp->dispDirectionTarget = 0.0f;
    }
    marioSetJumpParaDirect(0.742f, -0.017f, -0.001f, 0.0f);
    mp->flags |= 0x10000;
    mp->flags &= ~0x20000;

    if (!marioCheck3d())
    {
        delta.x = mp->position.x - origin->x;
        delta.y = 0.0f;
        delta.z = 0.0f;
    }
    else
    {
        delta.x = mp->position.x - origin->x;
        delta.y = 0.0f;
        delta.z = mp->position.z - origin->z;
    }
    f32 distanceSquared = PSVecSquareMag(&delta);
    if (distanceSquared)
        mp->directionView = mp->unknown_0x3c4 = mp->unknown_0x3c8 =
            angleABf(0.0f, 0.0f, delta.x, delta.z);
    else
        mp->directionView = mp->unknown_0x3c4 = mp->unknown_0x3c8 =
            fn_8014FA28(180.0f + mp->dispDirectionTarget);
    mp->lastJumpStartEndPos = mp->position;
    mp->flags |= 0x80;
    mp->miscFlags |= 0x10000000;
    mp->dispFlags |= 0x100;
    mp->xzSpeed = 2.0f;
    mp->xzSpeedFactor = 1440.0f;
    mp->subMotionId = 30;
    marioChgPose("D_2");
}

BOOL fn_80113254()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SWIM)
        return false;
    return mp->subMotionId >= 30;
}

f32 fn_801132A0()
{
    MarioWork * mp = marioGetPtr();
    if (fn_80113254())
        return 2.0f;
    f32 speed = mp->swimSpeed;
    if (mp->miscFlags & 0x4000)
        speed *= 0.75f;
    if (mp->statusFlags & STATUS_SLOW)
        speed *= 0.5f;
    if (mp->unknown_0x164 != 0.0f)
        speed *= mp->unknown_0x164;
    return speed;
}

void fn_8011334C()
{
    MarioWork * mp = marioGetPtr();
    Vec3 pos = {mp->position.x, mp->unknown_0x234, mp->position.z};
    fn_8015F378(1, pos, mp->flags & 0x2000000);
    switch (mp->character)
    {
        case PLAYER_MARIO:
            spsndSFXOn_3D("SFX_P_MARIO_JUMP_WATER1", &mp->position);
            break;
        case PLAYER_PEACH:
            spsndSFXOn_3D("SFX_P_PEACH_JUMP_WATER1", &mp->position);
            break;
        case PLAYER_BOWSER:
            spsndSFXOn_3D("SFX_P_KOOPA_JUMP_WATER1", &mp->position);
            break;
        case PLAYER_LUIGI:
            spsndSFXOn_3D("SFX_P_LUIGI_JUMP_WATER1", &mp->position);
            break;
    }
}

void fn_80113448()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & 0x4000))
    {
        bool changed = false;
        switch (mp->character)
        {
            case PLAYER_MARIO:
                mp->hitboxWidth = 24.0f;
                changed = true;
                break;
            case PLAYER_LUIGI:
                mp->hitboxWidth = 22.0f;
                changed = true;
                break;
        }
        if (changed && (mp->flags & 0x2000000))
            mp->hitboxWidth = 0.4f * mp->hitboxWidth;
    }
}

// NOT_DECOMPILED fn_801134D8

void fn_801135B0(SpaceSwimWork * work, s32 mode)
{
    work->data = work + 1;
    work->mode = mode;
    if (mode)
    {
        SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
        work->unknown_0x4 = 4;
        work->entries = (SpaceSwimEntry *) (header + 1);
        header->poses[0].poseId = -1;
        header->poses[1].poseId = -1;
        header->poses[2].poseId = -1;
    }
    else
    {
        work->entries = (SpaceSwimEntry *) work->data;
        work->unknown_0x4 = 4;
    }
}

// NOT_DECOMPILED fn_801135F8

void fn_80113690(SpaceSwimEntry * entry, s32 level, s32 index, BOOL special)
{
    MarioWork * mp = marioGetPtr();
    // The main shot originates at the extra Pixl, which must be active.
    FairyEntry * extra = fairyGetExtra();
    entry->flags = 0x80000001;
    if (mp->flags & 0x2000000)
        entry->flags |= 2;
    if (special)
        entry->flags |= 0x100;
    entry->unknown_0x6 = (s8) level;
    entry->poseIndex = (s8) index;

    if (index == 0)
    {
        if (!marioCheck3d())
        {
            f32 angle = reviseAngle(mp->dispDirectionTarget);
            if (angle >= 90.0f && angle <= 270.0f)
                entry->flags |= 0x20;
        }
        else
        {
            if (mp->dispFlags & 0x80000000)
                entry->flags |= 0x20;
        }
    }
    else
    {
        SpaceSwimPose * tbp = getPoses();
        SPM_ASSERT_NM_(1014, tbp)
        if (!marioCheck3d())
        {
            f32 angle = reviseAngle(tbp[index - 1u].targetAngle);
            if (angle >= 90.0f && angle <= 270.0f)
                entry->flags |= 0x20;
        }
        else
        {
            if (tbp[index - 1u].state & 1)
                entry->flags |= 0x20;
        }
    }

    f32 rise = 10.0f;
    if (entry->flags & 2)
        rise = 0.4f * rise;
    rise *= mp->scale.y;
    if (index == 0)
        entry->position = extra->position;
    else
    {
        SpaceSwimPose * tbp = getPoses();
        SPM_ASSERT_NM_(1040, tbp)
        entry->position = tbp[index - 1u].pos;
    }
    entry->position.y += rise;
    entry->unknown_0x24 = 120.0f;
}

s32 fn_8011396C(SpaceSwimEntry * entry, s32 count, s32 level, s32 index, BOOL special)
{
    MarioWork * mp = marioGetPtr();
    fairyGetExtra();
    s32 fired = 0;
    for (s32 i = 0; i < count; i++, entry++)
    {
        if (!(entry->flags & 1))
        {
            fn_80113690(entry, level, index, special);
            entry->type = 0;
            entry->variant = 0;

            f32 scale;
            if (level == 0)
            {
                entry->size.x = 30.0f;
                entry->size.y = 30.0f;
                entry->size.z = 30.0f;
                scale = 0.8f;
            }
            else
            {
                entry->size.x = 40.0f;
                entry->size.y = 40.0f;
                entry->size.z = 40.0f;
                scale = 1.0f;
            }
            if (entry->flags & 2)
            {
                scale = 0.4f * scale;
                entry->size.x = 0.4f * entry->size.x;
                entry->size.y = 0.4f * entry->size.y;
                entry->size.z = 0.4f * entry->size.z;
            }
            entry->size.x *= mp->scale.x;
            entry->size.y *= mp->scale.x;
            entry->size.z *= mp->scale.x;
            scale *= mp->scale.x;

            entry->speed = 6.0f;
            if (entry->flags & 2)
                entry->speed *= 0.4f;
            if (mp->miscFlags & 0x4000)
                entry->speed *= 0.75f;
            if (level == 0)
                entry->unknown_0x2c = 0.0f;
            else
                entry->unknown_0x2c = 1.0f;
            entry->effect = fn_800D0680(0, entry->position.x, entry->position.y,
                                        entry->position.z, scale);
            spsndSFXOn_3D(level == 0 ? "SFX_MAP_TAMARA_SHOT1" : "SFX_MAP_TAMARA_SHOT3",
                          &entry->position);
            fired++;
            break;
        }
    }
    return fired;
}

s32 fn_80113B3C(SpaceSwimEntry * entry, s32 count, s32 level, s32 index, BOOL special)
{
    MarioWork * mp = marioGetPtr();
    fairyGetExtra();
    SpaceSwimEntry * used = entry;
    s32 i;
    for (i = 0; i < count; used++, i++)
    {
        if (used->flags & 1)
            break;
    }
    if (i < count)
        return 0;

    s32 result = 0;
    for (i = 0; i < count; i++, entry++)
    {
        fn_80113690(entry, level, index, special);
        entry->type = 1;
        if ((level & 0xffff) == 1)
            entry->variant = (s8) (level >> 16);
        else
            entry->variant = (s8) (i & 1);

        entry->size.x = 30.0f;
        entry->size.y = 10.0f;
        entry->size.z = 10.0f;
        if (entry->flags & 2)
        {
            entry->size.x = 0.4f * entry->size.x;
            entry->size.y = 0.4f * entry->size.y;
            entry->size.z = 0.4f * entry->size.z;
        }
        entry->size.x *= mp->scale.x;
        entry->size.y *= mp->scale.x;
        entry->size.z *= mp->scale.x;

        entry->speed = 5.625f;
        if (entry->flags & 2)
            entry->speed *= 0.4f;
        if (mp->miscFlags & 0x4000)
            entry->speed *= 0.75f;
        entry->unknown_0x2c = 0.0f;
        entry->poseId = animPoseEntry("n_tamara_mis", 0);
        animPoseSetAnim(entry->poseId, "A_1", true);
        result++;
    }
    return result;
}

void fn_80113D64(SpaceSwimPose * pose)
{
    if (pose == NULL)
    {
        FairyEntry * extra = fairyGetExtra();
        MarioWork * mp = marioGetPtr();
        if (!marioCheck3d())
            fairySetAnim(extra, "A_2");
        else if (mp->dispFlags & 0x80000000)
            fairySetAnim(extra, "A_2");
        else
            fairySetAnim(extra, "A_1");
    }
    else
    {
        if (!marioCheck3d())
            setPoseAnim(pose, "A_2");
        else if (pose->state & 1)
            setPoseAnim(pose, "A_2");
        else
            setPoseAnim(pose, "A_1");
    }
}

// Each shooter has four effect slots followed by two missile slots.
void fn_80113F0C(BOOL special)
{
    MarioWork * mp = marioGetPtr();
    SpaceSwimWork * work = mp->spaceSwimWork;
    if (!(mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS))
        return;
    if (!work->mode)
    {
        if (fn_8011396C((SpaceSwimEntry *) work->data, 4, 0, 0, special) > 0)
            fn_80113D64(NULL);
        return;
    }

    SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
    s8 next = 0;
    bool missile = false;
    s32 total = header->poseCount + 1;
    if (header->missileLevel == 1)
        next = !header->missileVariant;
    for (s32 i = 0; i < total; i++)
    {
        SpaceSwimEntry * entry = (SpaceSwimEntry *) (header + 1) + i * 6u;
        s32 fired = fn_8011396C(entry, 4, header->powerLevel, i, special);
        if (header->missileLevel > 0)
        {
            s32 count;
            s32 mode = header->missileLevel;
            if (mode == 1)
            {
                count = 1;
                mode |= header->missileVariant << 16;
            }
            else
                count = 2;
            s32 result = fn_80113B3C(entry + 4, count, mode, i, special);
            if (result > 0)
                missile = true;
            fired += result;
        }
        if (fired > 0)
        {
            if (i == 0)
                fn_80113D64(NULL);
            else
                fn_80113D64(&header->poses[i - 1]);
        }
    }
    if (header->missileLevel == 1 && missile)
        header->missileVariant = next;
}

void fn_80114094()
{
    if (marioGetPtr()->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        fn_80113F0C(true);
}

void fn_801140C8(SpaceSwimPose * pose, Vec3 * origin, f32 distance)
{
    if (PSVECDistance(&pose->pos, origin) >= distance)
    {
        Vec3 delta;
        Vec3 old = {pose->pos.x, pose->pos.y, pose->pos.z};
        PSVECSubtract(&pose->pos, origin, &delta);
        PSVECNormalize(&delta, &delta);
        PSVECScale(&delta, &delta, distance);
        PSVECAdd(origin, &delta, &pose->pos);
        if (!marioCheck3d())
        {
            if (pose->pos.x > old.x)
                pose->targetAngle = 180.0f;
            else if (pose->pos.x < old.x)
                pose->targetAngle = 0.0f;
        }
        else
        {
            if (pose->pos.z > old.z)
                pose->targetAngle = 180.0f;
            else if (pose->pos.z < old.z)
                pose->targetAngle = 0.0f;
            if (pose->pos.x > old.x)
                pose->state |= 1;
            else
                pose->state &= ~1;
        }
    }

    if (fabsf(pose->targetAngle - pose->angle) < 0.5f)
        pose->angle = pose->targetAngle;
    else
        pose->angle +=
            0.125f * (pose->targetAngle - pose->angle) * fn_801213F4();

    // Active copies require an animation name before the first update.
    if (!marioCheck3d())
        updatePoseAnim(pose, true);
    else if (pose->state & 1)
        updatePoseAnim(pose, true);
    else
        updatePoseAnim(pose, false);

    if (pose->poseId >= 0)
    {
        animPoseMain(pose->poseId);
        dispEntry(CAM_ID_3D, 7, dispCalcZ(&pose->pos), fn_80114DDC, pose);
    }
}

void fn_80114548()
{
    MarioWork * mp = marioGetPtr();
    camGetPtr(mp->camId);
    s32 i;
    SpaceSwimEntry * entry;
    BOOL is3d = marioCheck3d();

    if (spmarioGetSystemLevel() != 0)
    {
        SpaceSwimWork * work = fn_80114F14();
        if (work == NULL)
            return;
        if (!work->mode)
            return;
        SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
        SpaceSwimPose * poses = header->poses;
        if (header->poseCount > 0)
        {
            for (i = header->poseCount - 1; i >= 0; i--)
            {
                SpaceSwimPose * pose = &poses[i];
                if (pose->poseId >= 0)
                {
                    animPoseMain(pose->poseId);
                    dispEntry(CAM_ID_3D, 7, dispCalcZ(&pose->pos), fn_80114DDC, pose);
                }
            }
        }
        return;
    }

    SpaceSwimWork * work = fn_80114F14();
    if (work == NULL)
        return;
    if (work->mode)
    {
        SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
        SpaceSwimPose * poses = header->poses;
        if (header->poseCount > 0)
        {
            for (i = header->poseCount - 1; i > 0; i--)
                fn_801140C8(&poses[i], &poses[i - 1u].pos, 30.0f);
            fn_801140C8(poses, &marioGetPtr()->position, 40.0f);
        }
    }

    entry = fn_80114F98();
    for (i = 0; i < fn_80114F4C(); i++, entry++)
    {
        if (!(entry->flags & 1))
            continue;
        if (!(entry->flags & 0x100) &&
            (!marioChkKey() || !marioCtrlOnChk() || (mp->flags & MARIO_FLAG_MOVE_POS)))
        {
            fn_80114FEC(entry);
            continue;
        }

        f32 speed = entry->speed * fn_801213F4();
        Vec3 pos;
        HitObj * hit;
        if ((entry->flags & 0x80000000) && !entry->poseIndex)
        {
            // The first check of the player's own shot starts at the player
            pos.x = mp->position.x;
            pos.z = mp->position.z;
            pos.y = entry->position.y - 0.5f * entry->size.y;
            BOOL background = (entry->flags & 2) != 0;
            hit = fn_80140BDC(&pos, is3d, background, false,
                              entry->size.x + fabsf(mp->position.x - entry->position.x),
                              entry->size.y, speed, (entry->flags & 0x20) ? 90.0f : 270.0f);
        }
        else
        {
            pos.x = entry->position.x;
            pos.y = entry->position.y;
            pos.z = entry->position.z;
            pos.y -= 0.5f * entry->size.y;
            BOOL background = (entry->flags & 2) != 0;
            hit = fn_80140BDC(&pos, is3d, background, false, entry->size.x,
                              entry->size.y, speed, (entry->flags & 0x20) ? 90.0f : 270.0f);
        }
        entry->flags &= ~0x80000000;
        if (hit != NULL)
        {
            hit->shotCount++;
            switch (hit->unknown_0xe2)
            {
                case 0:
                    break;
                case 1:
                    spsndSFXOn_3D("SFX_P_TAMARA_SHOT_MONORIS1", &entry->position);
                    break;
                case 2:
                    spsndSFXOn_3D("SFX_P_TAMARA_SHOT_ROCK1", &entry->position);
                    break;
            }
            fn_80114FEC(entry);
            continue;
        }

        if ((entry->flags & 0x100) && strcmp(gp->mapName, "sp1_01") == 0 &&
            entry->position.x > 450.0f)
        {
            entry->position.x = 450.0f;
            fn_80114FEC(entry);
            continue;
        }

        Vec3 delta;
        if (!entry->type)
        {
            if (entry->flags & 0x20)
                delta = (Vec3) {1.0f, 0.0f, 0.0f};
            else
                delta = (Vec3) {-1.0f, 0.0f, 0.0f};
        }
        else
        {
            delta.x = (entry->flags & 0x20) ? 1.0f : -1.0f;
            if (entry->unknown_0x24 > 110.0f)
            {
                if (entry->variant == 0)
                    delta.y = 1.5f;
                else
                    delta.y = -1.5f;
                speed *= 0.5f;
            }
            else
                delta.y = 0.0f;
            delta.z = 0.0f;
            PSVECNormalize(&delta, &delta);
        }
        PSVECScale(&delta, &delta, speed);
        PSVECAdd(&entry->position, &delta, &entry->position);

        entry->unknown_0x24 -= fn_801213F4();
        if (entry->unknown_0x24 < 0.0f)
        {
            fn_80114FEC(entry);
            continue;
        }

        if (!marioCheck3d())
        {
            Vec3 world = entry->position;
            f32 x, y, z;
            marioGetScreenPos(&world, &x, &y, &z);
            if (x < -50.0f || x > 658.0f || y < -50.0f || y > 530.0f)
            {
                entry->flags &= ~1;
                if (!entry->type)
                    effDelete(entry->effect);
                else
                    animPoseRelease(entry->poseId);
                continue;
            }
        }

        if (!entry->type)
        {
            ((ShotEffWork *) entry->effect->userWork)->position.x = entry->position.x;
            ((ShotEffWork *) entry->effect->userWork)->position.y = entry->position.y;
            ((ShotEffWork *) entry->effect->userWork)->position.z = entry->position.z;
        }
        else
        {
            if (strcmp(animPoseGetCurrentAnim(entry->poseId)->name, "A_1") == 0 &&
                animPoseGetLoopTimes(entry->poseId) >= 1.0f)
                animPoseSetAnim(entry->poseId, "S_1", true);
            animPoseMain(entry->poseId);
            dispEntry(CAM_ID_3D, 4, dispCalcZ(&entry->position), fn_80114CF0, entry);
        }
    }
}

void fn_80114CF0(s32 cameraId, void * param)
{
    (void) cameraId;
    SpaceSwimEntry * entry = (SpaceSwimEntry *) param;
    if (entry->flags & 1)
    {
        Mtx34 temp;
        Mtx34 mtx;
        f32 scale = marioGetScale();
        PSMTXScale(mtx, scale, scale, scale);
        if (entry->flags & 0x20)
        {
            PSMTXRotRad(DEG_TO_RAD(reviseAngle(180.0f)), temp, 'y');
            PSMTXConcat(temp, mtx, mtx);
        }
        PSMTXTrans(temp, entry->position.x, entry->position.y, entry->position.z);
        PSMTXConcat(temp, mtx, mtx);
        animPoseDrawMtx(entry->poseId, mtx, 1, 0.0f, 2.0f);
        animPoseDrawMtx(entry->poseId, mtx, 2, 0.0f, 2.0f);
        animPoseDrawMtx(entry->poseId, mtx, 3, 0.0f, 2.0f);
    }
}

void fn_80114DDC(s32 cameraId, void * param)
{
    (void) cameraId;
    SpaceSwimPose * pose = (SpaceSwimPose *) param;
    if (pose->poseId >= 0)
    {
        Mtx34 temp;
        Mtx34 mtx;
        f32 scale = marioGetScale();
        PSMTXScale(mtx, scale, scale, scale);
        f32 angle = fn_8014F9F4(pose->angle);
        if (angle >= 90.0f && angle <= 270.0f)
        {
            PSMTXScale(temp, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(temp, mtx, mtx);
        }
        PSMTXRotRad(DEG_TO_RAD(reviseAngle(pose->angle - marioGetPtr()->unknown_0x170)),
                    temp, 'Y');
        PSMTXConcat(temp, mtx, mtx);
        PSMTXTrans(temp, pose->pos.x, pose->pos.y, pose->pos.z);
        PSMTXConcat(temp, mtx, mtx);
        animPoseDrawMtx(pose->poseId, mtx, 1, 0.0f, 1.0f);
        animPoseDrawMtx(pose->poseId, mtx, 2, 0.0f, 1.0f);
        animPoseDrawMtx(pose->poseId, mtx, 3, 0.0f, 1.0f);
    }
}

SpaceSwimWork * fn_80114F14()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
        return NULL;
    return mp->spaceSwimWork;
}

s32 fn_80114F4C()
{
    // Requires an active space swim.
    SpaceSwimWork * work = fn_80114F14();
    s32 count = 4;
    if (work->mode)
        count = 24;
    return count;
}

SpaceSwimEntry * fn_80114F98()
{
    // Requires an active space swim.
    SpaceSwimWork * work = fn_80114F14();
    if (work->mode)
        return (SpaceSwimEntry *) ((SpaceSwimHeader *) work->data + 1);
    return (SpaceSwimEntry *) work->data;
}

void fn_80114FEC(SpaceSwimEntry * entry)
{
    entry->flags &= ~1;
    if (!entry->type)
        effSoftDelete(entry->effect);
    else
        animPoseRelease(entry->poseId);
}

bool fn_80115014()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    if (header->speedLevel >= 2)
        return false;
    header->speedLevel++;
    return true;
}

bool fn_801150A8()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    if (header->powerLevel >= 1)
        return false;
    header->powerLevel++;
    return true;
}

bool fn_8011513C()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    if (header->missileLevel >= 2)
        return false;
    header->missileLevel++;
    if (header->missileLevel > 1)
        header->missileVariant = 0;
    return true;
}

bool fn_801151E8()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    if (header->poseCount >= 3)
        return false;
    SpaceSwimPose * pose = &header->poses[header->poseCount];
    pose->state = 0;
    pose->poseId = animPoseEntry("n_stg4_tamara", 0);
    pose->anim = NULL;
    setPoseAnim(pose, "S_7");
    pose->pos = marioGetPtr()->position;
    pose->angle = pose->targetAngle = marioGetPtr()->dispDirectionTarget;
    header->poseCount++;
    return true;
}

bool fn_80115328()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    if (header->effect == NULL)
        header->effect = fn_8024FBCC(0);
    header->barrierCount = 3;
    return true;
}

void fn_801153C4()
{
    SpaceSwimHeader * header = getHeader();
    if (header != NULL)
    {
        for (s32 i = 0; i < header->poseCount; i++)
        {
            if (header->poses[i].poseId >= 0)
            {
                animPoseRelease(header->poses[i].poseId);
                header->poses[i].poseId = -1;
            }
        }
        header->speedLevel = 0;
        header->powerLevel = 0;
        header->missileLevel = 0;
        header->poseCount = 0;
        header->barrierCount = 0;
        header->missileVariant = 0;
    }
}

bool fn_801154A4()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    if (header->speedLevel > 0)
        return true;
    if (header->powerLevel > 0)
        return true;
    if (header->missileLevel > 0)
        return true;
    if (header->poseCount > 0)
        return true;
    return header->barrierCount > 0;
}

void fn_80115578()
{
    SpaceSwimHeader * header = getHeader();
    if (header != NULL)
    {
        if (fn_801154A4())
        {
            if (header->unknown_0x6 == 0)
                header->unknown_0x6 = 3;
            if (header->unknown_0x5 + header->unknown_0x6 > 64)
            {
                header->unknown_0x5 = 64;
                header->unknown_0x6 = -3;
            }
            else if (header->unknown_0x5 + header->unknown_0x6 < 0)
            {
                header->unknown_0x5 = 0;
                header->unknown_0x6 = 3;
            }
            else
                header->unknown_0x5 += header->unknown_0x6;
        }
        else
        {
            if (header->unknown_0x6 >= 0)
                header->unknown_0x6 = -3;
            if (header->unknown_0x5 + header->unknown_0x6 < 0)
                header->unknown_0x5 = 0;
            else
                header->unknown_0x5 += header->unknown_0x6;
        }
    }
}

u8 fn_80115754()
{
    SpaceSwimHeader * header = getHeader();
    return header != NULL ? (u8) header->unknown_0x5 : (u8) 0;
}

bool fn_801157C8()
{
    SpaceSwimHeader * header = getHeader();
    if (header == NULL)
        return false;
    return header->barrierCount > 0;
}

void fn_8011584C()
{
    if (fn_801157C8())
    {
        SpaceSwimHeader * header = getHeader();
        header->barrierCount--;
        if (header->barrierCount <= 0)
        {
            if (header->effect != NULL)
            {
                effSoftDelete(header->effect);
                header->effect = NULL;
            }
        }
        else if (header->effect != NULL)
            fn_8024FFF4(header->effect, 2);
    }
}

static inline f32 getSpeedScale()
{
    SpaceSwimWork * work = fn_80114F14();
    if (work == NULL)
        return 1.0f;
    if (!work->mode)
        return 1.0f;
    SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
    if (header->speedLevel == 0)
        return 1.0f;
    if (header->speedLevel == 1)
        return 2.0f;
    return 3.0f;
}

void fn_8011596C()
{
    MarioWork * mp = marioGetPtr();
    f32 x, y, z;
    f32 accel = 0.05f * marioGetWalkSpd();
    f32 max = 1.2f * marioGetWalkSpd();
    mp->miscFlags &= ~0x20;
    f32 scale = getSpeedScale();
    accel *= scale;
    max *= scale;
    if (mp->caught.npc != NULL)
    {
        accel *= 0.5f;
        max *= 0.5f;
    }

    // US0 clears this input in both modes, then still tests it below.
    Vec3 input;
    if (!marioCheck3d())
        input = (Vec3) {0.0f, 0.0f, 0.0f};
    else
    {
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = 0.0f;
    }

    if (mp->pseudoJoystickX || mp->pseudoJoystickY || PSVecMag(&input))
    {
        f32 sine, cosine;
        if (!marioCheck3d())
        {
            if (mp->pseudoJoystickX || mp->pseudoJoystickY)
            {
                sincosf(mp->motTempF[3], &sine, &cosine);
                x = sine;
                y = -cosine;
            }
            else
                y = x = 0.0f;
            z = 0.0f;
        }
        else
        {
            Vec3 dir;
            if (mp->pseudoJoystickX || mp->pseudoJoystickY)
            {
                sincosf(mp->motTempF[3], &sine, &cosine);
                dir.x = sine;
                dir.z = cosine;
                if (fabsf(dir.z) < 0.01f && input.z)
                {
                    if (input.z > 0.0f)
                        dir.z = -1.0f;
                    else
                        dir.z = 1.0f;
                    f32 norm = distABf(0.0f, 0.0f, dir.x, dir.z);
                    dir.x /= norm;
                    dir.z /= norm;
                }
            }
            else if (input.z)
            {
                dir.x = 0.0f;
                if (input.z > 0.0f)
                    dir.z = -1.0f;
                else
                    dir.z = 1.0f;
            }
            else
            {
                dir.x = 0.0f;
                dir.z = 0.0f;
            }
            if (input.x > 0.0f)
                dir.y = 1.0f;
            else if (input.x < 0.0f)
                dir.y = -1.0f;
            else
                dir.y = 0.0f;
            x = dir.x;
            y = dir.y;
            z = dir.z;
        }

        if (x || y || z)
        {
            if (!mp->xzSpeed)
            {
                mp->xzSpeed = accel;
                mp->unknown_0x1354 = x;
                mp->unknown_0x1358 = y;
                mp->unknown_0x135c = z;
            }
            else
            {
                Vec3 velocity;
                Vec3 thrust;
                velocity.x = mp->unknown_0x1354 * mp->xzSpeed;
                velocity.y = mp->unknown_0x1358 * mp->xzSpeed;
                velocity.z = mp->unknown_0x135c * mp->xzSpeed;
                thrust.x = x * accel;
                thrust.y = y * accel;
                thrust.z = z * accel;
                PSVECAdd(&velocity, &thrust, &velocity);
                mp->xzSpeed = PSVecMag(&velocity);
                if (mp->xzSpeed > max)
                    mp->xzSpeed = max;
                if (mp->xzSpeed)
                    PSVECNormalize(&velocity, &velocity);
                mp->unknown_0x1354 = velocity.x;
                mp->unknown_0x1358 = velocity.y;
                mp->unknown_0x135c = velocity.z;
                if (fabsf(mp->unknown_0x1354 - x) < 0.01f)
                    mp->unknown_0x1354 = x;
                if (fabsf(mp->unknown_0x1358 - y) < 0.01f)
                    mp->unknown_0x1358 = y;
                if (fabsf(mp->unknown_0x135c - z) < 0.01f)
                    mp->unknown_0x135c = z;
            }
        }
        mp->motTempF[4] = 0.0f;
    }
    else
    {
        mp->motTempF[4] += fn_801213F4();
        if (mp->motTempF[4] > 30.0f)
        {
            mp->motTempF[4] = 30.0f;
            mp->miscFlags |= 0x20;
        }
    }
}

void fn_80115DE8()
{
    MarioWork * mp = marioGetPtr();
    if (!fn_80116D88() && !(mp->miscFlags & 0x800000))
    {
        const char * movingPose;
        const char * idle;
        if (mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS)
        {
            movingPose = "O_3A";
            idle = "O_3B";
        }
        else
        {
            movingPose = "O_2A";
            idle = "O_2B";
        }

        bool moving = false;
        if (mp->pseudoJoystickX || mp->pseudoJoystickY)
            moving = true;
        // The same zero input is tested in fn_8011596C.
        Vec3 input;
        input.x = 0.0f;
        input.y = 0.0f;
        input.z = 0.0f;
        if (marioCheck3d() == 1 && PSVecMag(&input))
            moving = true;

        if (mp->caught.npc != NULL)
        {
            if (moving)
            {
                if (strncmp(mp->curPoseName, "N_3B", 4) != 0)
                    marioChgPose("N_3B");
            }
            else
            {
                if (strncmp(mp->curPoseName, "N_4", 4) != 0)
                    marioChgPose("N_4");
            }
            return;
        }

        switch (mp->unknown_0x3ac)
        {
            case 0:
                if (strcmp(mp->curPoseName, "O_7") == 0)
                {
                    if (marioIsAnimFinished())
                        marioChgPose(idle);
                }
                else if (moving)
                {
                    if (strncmp(mp->curPoseName, movingPose, 4) != 0)
                        marioChgPose(movingPose);
                    else if (marioIsAnimFinished())
                        marioSetPaperAnimeLocalTime(0);
                }
                else if (mp->suctionSpeed)
                    marioChgPose("E_3");
                else if (strncmp(mp->curPoseName, movingPose, 4) == 0 && marioIsAnimFinished())
                    marioChgPose(idle);
                break;
            case 3:
                if (marioIsAnimFinished())
                {
                    mp->unknown_0x3ac = 0;
                    if (mp->miscFlags & 0x800000)
                        marioChgPose("S_1");
                    else
                        marioChgPose(idle);
                }
                break;
            case 4:
                if (moving)
                {
                    marioChgPose(idle);
                    mp->unknown_0x3ac = 0;
                }
                break;
        }
    }
}

// NOT_DECOMPILED fn_801160A0

void fn_80116820(MarioWork * mp)
{
    if (mp->unknown_0x3ac == 4)
        mp->unknown_0x3ac = 0;
    mp->trigFlags &= ~0x20;
    mp->hitboxWidth = marioGetHitboxWidth();
    if (mp->subMotionId >= 10 && mp->subMotionId < 20)
    {
        if (!(mp->miscFlags & 0x40000))
            marioSetInvincibility(75.0f, 2);
        mp->unknown_0x1478 = 0;
    }
    mp->miscFlags &= ~0x40000;
}

SpaceSwimWork * fn_801134D8(SpaceSwimWork * work);
void fn_801168B0();

void fn_801168B0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        SpaceSwimWork * swdp = fn_80114F14();
        SPM_ASSERT_NM_(2916, swdp)
        if (swdp->mode)
            mp->spaceSwimWork = fn_801134D8(swdp);
    }
    if (mp->motionId != MOT_SPACE_SWIM)
        marioChgMot(MOT_SPACE_SWIM);
}

// NOT_DECOMPILED fn_80116958

void fn_80116A90()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        SpaceSwimWork * work = mp->spaceSwimWork;
        if (work->mode)
        {
            s32 i;
            SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
            for (i = 0; i < header->poseCount; i++)
            {
                if (header->poses[i].poseId >= 0)
                {
                    animPoseRelease(header->poses[i].poseId);
                    header->poses[i].poseId = -1;
                }
            }
        }
        __memFree(HEAP_MAIN, work);
        mp->spaceSwimWork = NULL;
        mp->miscFlags &= ~MARIO_MISC_FLAG_SPACE_SWIM;
        marioChgMot(MOT_STAY);
    }
}

void fn_80116B40(Vec3 * origin)
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPACE_SWIM)
    {
        marioChgMot2(MOT_SPACE_SWIM);
        fn_801170D8();
    }

    Vec3 dir;
    if (!marioCheck3d())
    {
        dir.x = mp->position.x - origin->x;
        dir.y = mp->position.y - origin->y;
        dir.z = 0.0f;
    }
    else
    {
        dir.x = mp->position.x - origin->x;
        dir.y = 0.0f;
        dir.z = mp->position.z - origin->z;
    }
    if (PSVecSquareMag(&dir))
        PSVECNormalize(&dir, &dir);
    else
    {
        sincosf(fn_8014FA28(180.0f + mp->dispDirectionTarget), &dir.x, &dir.z);
        dir.y = 0.0f;
    }
    mp->unknown_0x1354 = roundSwimDirection(&dir.x);
    mp->unknown_0x1358 = roundSwimDirection(&dir.y);
    mp->unknown_0x135c = roundSwimDirection(&dir.z);

    mp->xzSpeed = 2.0f;
    mp->motTempF[4] = 30.0f;
    mp->subMotionId = 10;
    marioChgPose("D_2");
    mp->motTime = 100.0f;
}

BOOL fn_80116D88()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->subMotionId < 10)
        return false;
    return mp->subMotionId < 20;
}

void fn_80116DE4(f32 bounceEjection, f32 jumpEjection, Vec3 * direction, BOOL moving, NPCEntry * npc)
{
    (void) moving;
    (void) npc;
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
        return;
    marioChgMot2(MOT_SPACE_SWIM);
    fn_801170D8();
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    marioClearJumpPara(&mp->jumpFallPara);
    mp->airTimer = 0.0f;

    Vec3 dir;
    if (PSVecSquareMag(direction))
        PSVECNormalize(direction, &dir);
    else
    {
        sincosf(fn_8014FA28(180.0f + mp->dispDirectionTarget), &dir.x, &dir.z);
        dir.y = 0.0f;
    }
    mp->unknown_0x1354 = roundSwimDirection(&dir.x);
    mp->unknown_0x1358 = roundSwimDirection(&dir.y);
    mp->unknown_0x135c = roundSwimDirection(&dir.z);

    mp->xzSpeed = bounceEjection + jumpEjection;
    if (mp->xzSpeed > 1.2f * marioGetWalkSpd())
        mp->xzSpeed = 1.2f * marioGetWalkSpd();
    mp->motTempF[4] = 30.0f;
    mp->subMotionId = 20;
    if (mp->miscFlags & 0x800000)
    {
        marioChgPose("S_1");
        mp->unknown_0x3ac = 0;
    }
    else
    {
        if (mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS)
            marioChgPose("O_3B");
        else
            marioChgPose("O_2B");
        mp->unknown_0x3ac = 0;
    }
    mp->motTime = 40.0f;
}

BOOL fn_8011708C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPACE_SWIM)
        return false;
    return mp->subMotionId >= 20;
}

void fn_801170D8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & 0x4000)
        return;
    if (mp->caught.npc != NULL)
        return;
    if (mp->miscFlags & 0x800000)
        return;

    if (!(mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS))
        fn_80113448();
    else
    {
        bool changed = false;
        switch (mp->character)
        {
            case PLAYER_MARIO:
                mp->hitboxWidth = 28.0f;
                changed = true;
                break;
            case PLAYER_PEACH:
                mp->hitboxWidth = 32.0f;
                changed = true;
                break;
            case PLAYER_LUIGI:
                mp->hitboxWidth = 30.0f;
                changed = true;
                break;
        }
        if (changed && (mp->flags & 0x2000000))
            mp->hitboxWidth = 0.4f * mp->hitboxWidth;
    }
}

f32 fn_8011721C()
{
    SpaceSwimWork * work = fn_80114F14();
    f32 scale;
    if (work == NULL)
        scale = 1.0f;
    else if (!work->mode)
        scale = 1.0f;
    else
    {
        SpaceSwimHeader * header = (SpaceSwimHeader *) work->data;
        if (header->speedLevel == 0)
            scale = 1.0f;
        else if (header->speedLevel == 1)
            scale = 2.0f;
        else
            scale = 3.0f;
    }
    f32 speed = marioGetWalkSpd();
    return speed * scale;
}

// NOT_DECOMPILED fn_801172BC

}
