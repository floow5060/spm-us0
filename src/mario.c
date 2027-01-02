/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mobjdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/fairy.h>
#include <spm/guide.h>
#include <spm/item_data_ids.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mario_sbr.h>
#include <spm/mot_walk.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

s32 fn_801262A0();
void fn_8012B2E0();

s32 fn_8016674C();
s32 fn_80165D30();
void fn_801632F0(FairyEntry * fairy);
BOOL fn_8012A634();

BOOL fn_801298F8();

void fn_80113448();
void fn_801170D8();
s32 fn_80175B84();
s32 fn_80175E3C();
extern const char * lbl_803E6DA0[][3];
s32 fn_801213BC(HitObj * hit);
void fn_801261AC();
void fn_801261C0();
bool fn_801222C0(u32 mask);
void fn_8012280C();
void fn_80123918();
bool fn_8012623C();
void fn_80129330();
s32 fn_8012935C();
void fn_80129380();
s32 fn_8012AA1C();
void fn_8012CA18(FairyEntry * fairy);
void fn_8012CE38();
void fn_8012CE88();
void fn_8012CF10();
void fn_8012CE14();
void fn_8012CEEC();
bool fn_8012A920();

typedef struct
{
/* 0x00 */ s32 useRotation;
/* 0x04 */ Vec3 pos;
/* 0x10 */ union
    {
        f32 rotation[4];
        f32 angle;
    };
} MarioAfterimage;
SIZE_ASSERT(MarioAfterimage, 0x20)

extern MarioAfterimage marioAfterimages[3];
extern s32 marioAfterimageIndex;
void C_QUATMtx(f32 rotation[4], const Mtx34 mtx);
void fn_8012791C(Mtx34 mtx, f32 direction);
void fn_8012769C();
void fn_801282C0(MarioWork * mp);
DispEntry * fn_8005B40C();
void fn_80127F60(MarioWork * mp);
void fn_801284D0(s32 cameraId, void * param);
void fn_8012879C(s32 cameraId, void * param);

f32 fn_801185A4();
s32 fn_80129608();
s32 fn_8016BAC0();
s32 fn_80113254();
s32 fn_80116D88();
s32 fn_8011708C();
void fn_8012970C();

void fn_801214F8();
s32 fn_80121720(void * param, s32 group, Mtx34 model);
s32 fn_80121848(void * param, s32 group, Mtx34 model);
void fn_801218B0(s32 group);
void fn_801219F0(s32 mega);
void fn_80154194();
void fn_801555FC(s32 arg);
void fn_80175D44();
void fn_801765C8();
s32 fn_80175B38();
void fn_8023B7B0(s32 channel, s32 time);

static MarioWork work;
static f32 speedScale;
static f32 lbl_8056D90C;

void fn_801213FC();
void fn_8016BA34();
void fn_8012C320();
void fn_8012C3D0();
s32 fn_8012C42C();
void fn_8012C4A4(f32 z);
void fn_8012C4C8(s32 useOverride);
void fn_8012AFEC();
void fn_8012B104();
void fn_8012B79C(void * param);
void fn_8012BFDC();
void fn_8012C070();
void fn_8012C084();
void fn_8012C0F0();
void fn_8012C150();
void fn_8012C1BC();
void fn_8012C21C();
void fn_8015B228();
SpaceSwimWork * fn_80114F14();

s32 fn_801213BC(HitObj * hit)
{
    if (hit->attr & 0x80000000)
        return 0;
    if (hit->attr & 0x2000)
        return 2;
    return !(hit->attr & (0x4000000 | 6));
}

f32 fn_801213F4()
{
    return speedScale;
}

void fn_801213FC()
{
    f32 target;
    if (4.0f * work.unknown_0x11c > 12.0f)
        target = 12.0f;
    else if (work.unknown_0x11c > 0.5f + marioGetWalkSpd())
        target = 4.0f * marioGetDashSpd();
    else if (work.unknown_0x11c > 1.0f)
        target = 4.0f * marioGetWalkSpd();
    else if (work.unknown_0x11c > 0.1f)
        target = work.unknown_0x11c;
    else
        target = 0.0f;

    if (target > lbl_8056D90C)
    {
        lbl_8056D90C += speedScale * 0.3f;
        if (lbl_8056D90C > target)
            lbl_8056D90C = target;
    }
    else
    {
        lbl_8056D90C -= speedScale * 0.3f;
        if (lbl_8056D90C < target)
            lbl_8056D90C = target;
    }
}

f32 fn_801214E4()
{
    return lbl_8056D90C;
}

MarioWork * marioGetPtr()
{
    return &work;
}

// NOT_DECOMPILED fn_801214F8

s32 fn_80121720(void * param, s32 group, Mtx34 model)
{
    (void) model;
    MarioWork * mp = (MarioWork *) param;
    if (mp->character == PLAYER_PEACH && (mp->dispFlags & 0x8000000))
    {
        if (!(mp->dispFlags & 0x400000))
        {
            for (s32 i = 0; mp->frontGroups[i] != -1; i++)
            {
                if (i > 3 && i < 8 && group == mp->frontGroups[i])
                    return 1;
            }
        }
        for (s32 i = 0; mp->frontGroupsAlt[i] != -1; i++)
        {
            if (group == mp->frontGroupsAlt[i])
                return 1;
        }
    }
    else if (!(mp->dispFlags & 0x400000))
    {
        for (s32 i = 0; mp->frontGroups[i] != -1; i++)
        {
            if (group == mp->frontGroups[i])
                return 1;
        }
    }
    else
    {
        for (s32 i = 0; mp->frontGroupsAlt[i] != -1; i++)
        {
            if (group == mp->frontGroupsAlt[i])
                return 1;
        }
    }
    if (!(mp->dispFlags & MARIO_DISP_FLAG_FLORO_SPROUT) || (mp->dispFlags & 0x1000000))
    {
        for (s32 i = 0; mp->frontGroupsExtra[i] != -1; i++)
        {
            if (group == mp->frontGroupsExtra[i])
                return 1;
        }
    }
    return 0;
}

s32 fn_80121848(void * param, s32 group, Mtx34 model)
{
    (void) model;
    MarioWork * mp = (MarioWork *) param;
    if (!(mp->dispFlags & 0x400000))
    {
        for (s32 i = 0; mp->rearGroups[i] != -1; i++)
        {
            if (group == mp->rearGroups[i])
                return 1;
        }
    }
    if (!(mp->dispFlags & MARIO_DISP_FLAG_FLORO_SPROUT))
    {
        for (s32 i = 0; mp->rearGroupsExtra[i] != -1; i++)
        {
            if (group == mp->rearGroupsExtra[i])
                return 1;
        }
    }
    return 0;
}

enum
{
    MARIO_ANIMEGROUP_MAX = 2
};

extern const char * lbl_803E6C08[4][MARIO_ANIMEGROUP_MAX];
extern const char * lbl_803E6C28[][MARIO_ANIMEGROUP_MAX];

void fn_801218B0(s32 group)
{
    MarioWork * mp = &work;
    s32 character = mp->character;
    SPM_ASSERT_NM_(521, 0 <= group && group < MARIO_ANIMEGROUP_MAX)

    if (mp->animPoseIds[0] >= 0)
        animPoseRelease(mp->animPoseIds[0]);
    mp->animPoseIds[0] = animPoseEntry(lbl_803E6C08[character][group], 2);
    if (group == 0)
        animPoseSetDispCallback(mp->animPoseIds[0], fn_80121720, mp);

    if (mp->animPoseIds[1] >= 0)
        animPoseRelease(mp->animPoseIds[1]);
    if (lbl_803E6C28[character][group] != NULL)
    {
        mp->animPoseIds[1] = animPoseEntry(lbl_803E6C28[character][group], 2);
        if (group == 0)
            animPoseSetDispCallback(mp->animPoseIds[1], fn_80121848, mp);
    }
    else
    {
        mp->animPoseIds[1] = -1;
        mp->dispFlags &= ~0x80000000;
    }
    if (group == 0)
        fn_801214F8();
}

// US0 reads this BGM name when leaving the Mega Star state.
typedef struct
{
/* 0x00 */ u8 unknown_0x0[0x34];
/* 0x34 */ const char * bgmName;
/* 0x38 */ u8 unknown_0x38[0x210 - 0x38];
} MarioBgmState;
SIZE_ASSERT(MarioBgmState, 0x210)

extern MarioBgmState lbl_804F09E8;

void fn_801219F0(s32 mega)
{
    MarioWork * mp = &work;
    if (mega)
    {
        if (!(mp->flags & 0x40000000))
        {
            mp->flags |= 0x40000000;
            fn_801218B0(1);
            mp->curPoseName = NULL;
            marioChgPose("S_1");
        }
        else
        {
            mp->curPoseName = NULL;
            marioChgPose("S_1");
        }
    }
    else if (mp->flags & 0x40000000)
    {
        mp->flags &= ~0x40000000;
        if ((s32) camCheck3d(mp->camId) == 1)
            marioFaceLeft();
        Vec3 scale = {1.0f, 1.0f, 1.0f};
        mp->scale = scale;
        mp->baseScale = scale;
        fn_801218B0(0);
        mp->curPoseName = NULL;
        switch (mp->motionId)
        {
            case MOT_WALK:
                marioChgPose("W_1");
                break;
            case MOT_DASH:
                marioChgPose("R_1");
                break;
            default:
                marioChgPose("S_1");
                break;
        }
        spsndBGMOn(0, lbl_804F09E8.bgmName);
        fn_8023B7B0(0, 1000);
        fn_8023B7B0(2, 1000);

        GuideWork * guide = guideGetWork();
        Vec3 pos, offset, direction;
        sincosf(mp->unknown_0x170, &direction.x, &direction.z);
        direction.y = 0.0f;
        PSVECScale(&direction, &offset, 5.0f);
        PSVECScale(&mp->gravUnitUp, &direction, 0.5f * fn_80130E40());
        PSVECAdd(&offset, &direction, &offset);
        PSVECAdd(&mp->position, &offset, &pos);
        guide->pos = pos;
        guide->flag2 &= ~1;
        s32 i;
        s32 count = fairyGetNum() + fairyGetNumExtra();
        for (i = 0; i < count; i++)
        {
            FairyEntry * fairy = fairyIdToPtr(i);
            if (fairy != NULL)
            {
                fairy->position = pos;
                fairy->flag0 &= ~2;
            }
        }
    }
    else
    {
        mp->curPoseName = NULL;
        marioChgPose("S_1");
    }
    marioUpdateCharProperties();
    if (!mega)
        fn_8013130C();
}

void marioUpdateCharProperties()
{
    MarioWork * mp = &work;
    if (mp->flags & 0x40000000)
    {
        CharacterProperties * props = &characterProperties[mp->character];
        switch (mp->character)
        {
            case PLAYER_MARIO:
            case PLAYER_LUIGI:
                mp->hitboxWidth = mp->baseHitboxWidth = 150.0f;
                mp->hitboxHeight = mp->baseHitboxHeight = 200.0f;
                break;
            case PLAYER_PEACH:
                mp->hitboxWidth = mp->baseHitboxWidth = 150.0f;
                mp->hitboxHeight = mp->baseHitboxHeight = 275.0f;
                break;
            case PLAYER_BOWSER:
                mp->hitboxWidth = mp->baseHitboxWidth = 200.0f;
                mp->hitboxHeight = mp->baseHitboxHeight = 290.0f;
                break;
        }
        mp->walkSpeed = props->walkSpeed * 1.5f;
        mp->dashSpeed = props->dashSpeed * 1.5f;
        mp->swimSpeed = props->swimSpeed * 1.5f;
        fn_8013146C();
    }
    else if (mp->miscFlags & 0x4000)
    {
        CharacterProperties * props = &characterProperties[mp->character];
        if (mp->character == PLAYER_BOWSER)
            mp->hitboxHeight = mp->baseHitboxHeight = 7.5f;
        else
            mp->hitboxHeight = mp->baseHitboxHeight = 5.0f;
        mp->hitboxWidth = mp->baseHitboxWidth = 7.5f;
        mp->walkSpeed = props->walkSpeed;
        mp->dashSpeed = props->dashSpeed;
        mp->swimSpeed = props->swimSpeed;
        fn_8013146C();
    }
    else
    {
        CharacterProperties * props = &characterProperties[mp->character];
        mp->hitboxWidth = mp->baseHitboxWidth = props->hitboxWidth;
        mp->hitboxHeight = mp->baseHitboxHeight = props->hitboxHeight;
        mp->walkSpeed = props->walkSpeed;
        mp->dashSpeed = props->dashSpeed;
        mp->swimSpeed = props->swimSpeed;
        if (mp->flags & MARIO_FLAG_BG_MODE)
        {
            mp->hitboxWidth = 0.4f * mp->baseHitboxWidth;
            mp->hitboxHeight = 0.4f * mp->baseHitboxHeight;
        }
        Vec3 scale = {1.0f, 1.0f, 1.0f};
        Vec3 baseScale = {1.0f, 1.0f, 1.0f};
        mp->scale = scale;
        mp->baseScale = baseScale;
        mp->flags &= ~0x80000000;
        fn_8013146C();
    }
}

f32 marioGetHitboxWidthRaw()
{
    return characterProperties[work.character].hitboxWidth;
}

f32 marioGetHitboxHeightRaw()
{
    return characterProperties[work.character].hitboxHeight;
}

f32 marioGetHitboxHeight_BowserSpecial()
{
    s32 character = work.character;
    if (character == PLAYER_BOWSER)
        return 63.0f;
    return characterProperties[character].hitboxHeight;
}

f32 marioGetDashSpeedRaw(s32 character)
{
    return characterProperties[character].dashSpeed;
}

void marioOnMapChange(f32 spawnX, f32 spawnY, f32 spawnZ)
{
    MarioWork * mp = &work;
    if (strncmp(gp->mapName, gp->prevMapName, 3) == 0)
        fn_80154194();
    else
    {
        fn_801555FC(7);
        fn_80154194();
    }
    mp->flags |= 1;
    Vec3 spawn = {spawnX, spawnY, spawnZ};
    mp->position = spawn;
    marioChgPose("S_1");
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        if (mp->motionId == MOT_SLIT)
        {
            mp->flags |= 0x100000;
            fn_80175D44();
        }
        marioChgMot(MOT_STAY);
    }
    else
    {
        switch (mp->motionId)
        {
            case MOT_SLIT:
                fn_801765C8();
                break;
            default:
                marioChgMot(MOT_STAY);
                break;
        }
    }
}

BOOL fn_80175AB4();

bool marioChkKey()
{
    if (seqGetSeq() != SEQ_GAME)
        return false;
    if (work.keyOff)
        return false;
    return fn_80175AB4() != 0;
}

bool marioCtrlOnChk()
{
    return work.ctrl == 0;
}

s32 marioCtrlOffChk()
{
    return work.ctrl;
}

s32 marioKeyOffChk()
{
    return work.keyOff;
}

s32 marioCtrlOff()
{
    MarioWork * mp = marioGetPtr();
    mp->flags |= 2;
    mp->ctrl++;
    return mp->ctrl;
}

s32 marioCtrlOn()
{
    MarioWork * mp = marioGetPtr();
    mp->ctrl--;
    if (mp->ctrl == 0)
        mp->flags &= ~2;
    return mp->ctrl;
}

s32 marioKeyOff()
{
    MarioWork * mp = marioGetPtr();
    mp->flags |= 8;
    mp->xzSpeedFactor = 0.0f;
    mp->keyOff++;
    mp->xzSpeed = 0.0f;
    return mp->keyOff;
}

s32 marioKeyOn()
{
    MarioWork * mp = marioGetPtr();
    mp->keyOff--;
    if (mp->keyOff == 0)
        mp->flags &= ~8;
    return mp->keyOff;
}

void marioBgModeOn()
{
    MarioWork * mp = &work;
    mp->flags |= MARIO_FLAG_BG_MODE;
    marioUpdateCharProperties();
    if (mp->motionId == MOT_SWIM)
        fn_80113448();
    else if (mp->motionId == MOT_SPACE_SWIM)
        fn_801170D8();
}

void marioBgModeOff()
{
    MarioWork * mp = &work;
    mp->flags &= ~MARIO_FLAG_BG_MODE;
    marioUpdateCharProperties();
    if (mp->motionId == MOT_SWIM)
        fn_80113448();
    else if (mp->motionId == MOT_SPACE_SWIM)
        fn_801170D8();
}

bool fn_801222C0(u32 mask)
{
    MarioWork * mp = &work;
    bool active = false;
    if ((mask & 1) && (mp->flags & 0x10000))
        active = true;
    if ((mask & 2) && (mp->flags & 0x20000))
        active = true;
    if ((mask & 4) && (mp->flags & 0x100000))
        active = true;
    if ((mask & 8) && mp->motionId == MOT_JABARA)
        active = true;
    return active;
}

static inline void clearNamedContact(HitObj ** hit, const char * name)
{
    if (*hit != NULL && strcmp(hitGetName(*hit), name) == 0)
        *hit = NULL;
}

void marioResetHitObj(const char * name)
{
    MarioWork * mp = &work;
    clearNamedContact(&mp->hitObjBalloon, name);
    clearNamedContact(&mp->hitObjInteract, name);
    clearNamedContact(&mp->hitObjRide, name);
    clearNamedContact(&mp->hitObjJumpFrom, name);
    clearNamedContact(&mp->hitObjPush, name);
    clearNamedContact(&mp->hitObjWall, name);
    clearNamedContact(&mp->hitObjHead, name);
    clearNamedContact(&mp->hitObjUnder, name);
    clearNamedContact(&mp->hitObjHammeredWall, name);
    clearNamedContact(&mp->hitObjs2[0], name);
    clearNamedContact(&mp->hitObjs2[1], name);
    clearNamedContact(&mp->hitObjs2[2], name);
}

void fn_8011EC44(s32 extraNo);
void fn_8011EFA8();
void fn_8011EEFC();
void fn_8011EFBC();

static inline void clearCompanionFlag(u32 mask)
{
    MarioWork * mp = &work;
    if (mp->miscFlags & mask)
    {
        mp->miscFlags &= ~mask;
        fn_8011EEFC();
    }
}

void marioReset()
{
    MarioWork * mp = &work;
    fn_80130204(9);
    fn_801555FC(9);
    clearCompanionFlag(MARIO_MISC_FLAG_SQUIRPS);
    clearCompanionFlag(MARIO_MISC_FLAG_LUVBI);
    mp->dispFlags = 0;
    mp->miscFlags = 0;
    mp->trigFlags = 0;
    marioUpdateCharProperties();
    mp->flags &= ~0x100000;
    marioPaperOff();
    marioChgPaper(NULL);
    mp->dispFlags &= ~8;
    mp->dispFlags &= ~0x100;
    marioOfsRotReset();
    mp->xzSpeed = 0.0f;
    marioChgMot(MOT_STAY);
    fn_8011EFBC();
}

void marioOfsRotReset()
{
    MarioWork * mp = &work;
    mp->axisRotation = (Vec3) {0};
    mp->pivotPoint = (Vec3) {0};
    mp->modelTranslation = (Vec3) {0};
    mp->unknown_0x98 = (Vec3) {0};
}

void fn_8012280C()
{
    for (s32 i = 0; i < 4; i++)
        work.sfxIds[i] = -1;
}

// NOT_DECOMPILED fn_8012282C

// NOT_DECOMPILED fn_80122940
// NOT_DECOMPILED fn_80122C54

void fn_801BE54C();
void fn_801BE4D4(MarioWork * mp);
void fn_801BE58C();
s32 fn_80176190();
void fn_801234B0();

void fn_801234B0()
{
    MarioWork * mp = &work;
    fn_801BE54C();
    if (!(mp->flags & 1))
        return;
    if (mp->keyOff || mp->ctrl)
        return;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        return;
    switch (mp->motionId)
    {
        case MOT_HAZARD_RESPAWN_UNUSED:
        case MOT_HAZARD_RESPAWN:
        case MOT_HAZARD_RESPAWN_END:
        case MOT_FORCE_RESET:
        case MOT_DEATH:
        case MOT_BOTTOMLESS:
        case MOT_LIFE_SHROOM:
        case MOT_31:
        case MOT_32:
        case MOT_33:
        case MOT_47:
        case MOT_CHAR_CHANGE:
        case MOT_FAIRY_CHANGE:
        case MOT_FLIP:
            return;
    }

    f32 x = mp->unknown_0x134.x;
    f32 z = mp->unknown_0x134.z;
    fn_801BE4D4(mp);
    mp->unknown_0x140 = mp->unknown_0x134.x - x;
    mp->unknown_0x144 = mp->unknown_0x134.z - z;
    fn_801BE58C();
    if (fn_80176190())
    {
        mp->unknown_0x134.x = 0.0f;
        mp->unknown_0x134.z = 0.0f;
        mp->unknown_0x140 = 0.0f;
        mp->unknown_0x144 = 0.0f;
    }
}

static inline s32 respawnSurfaceType(HitObj * hit)
{
    if (hit->attr & 0x80000000)
        return 0;
    if (hit->attr & 0x2000)
        return 2;
    return !(hit->attr & 0x4000006);
}

void marioUpdateRespawnPos()
{
    MarioWork * mp = &work;
    if (mp->gravityType != MARIO_GRAVITY_DOWN)
        return;
    if (strcmp(gp->mapName, "ta3_06") == 0 && mp->position.x >= -400.0f && mp->position.x <= 100.0f)
        return;
    if (mp->flags & MARIO_FLAG_RESPAWN_LOCKED)
        return;

    HitObj * hit = NULL;
    Vec3 point;
    Vec3 grid;
    if (mp->motionId == MOT_SWIM)
        hit = fn_80133224(&mp->position, &point, 1000.0f);
    else
    {
        if (((mp->flags & 0x100000) && !fn_80175B38()) || (mp->flags & 0x200000))
            return;
        else if (mp->hitObjRideArray[0] != NULL)
            hit = fn_80133224(&mp->position, &point, 10.0f);
    }
    if (hit == NULL)
        return;
    if (hit->flags & 0x20)
        return;
    if (hitGetAttr(hit) & 0x200)
        return;
    if (respawnSurfaceType(hit) != 1)
        return;

    if (point.x >= 0.0f)
    {
        grid.x = 25.0f * ((s32) point.x / 25);
        mp->respawnPosition.x = grid.x + 12.5f;
    }
    else
    {
        grid.x = 25.0f * ((s32) point.x / 25);
        mp->respawnPosition.x = grid.x - 12.5f;
    }
    if (point.z >= 0.0f)
    {
        if (mp->flags & MARIO_FLAG_BG_MODE)
            mp->respawnPosition.z = mp->position.z;
        else
        {
            grid.z = 25.0f * ((s32) point.z / 25);
            mp->respawnPosition.z = grid.z + 12.5f;
        }
    }
    else
    {
        if (mp->flags & MARIO_FLAG_BG_MODE)
            mp->respawnPosition.z = mp->position.z;
        else
        {
            grid.z = 25.0f * ((s32) point.z / 25);
            mp->respawnPosition.z = grid.z - 12.5f;
        }
    }
    mp->respawnPosition.y = point.y;
    if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
        mp->unknown_0x3e4 = true;
    else
        mp->unknown_0x3e4 = false;
}

void fn_80123918()
{
    MarioWork * mp = &work;
    if (mp->unknown_0x3e4 == 1)
        mp->miscFlags |= MARIO_MISC_FLAG_WATER;
    else
        mp->miscFlags &= ~(MARIO_MISC_FLAG_WATER | MARIO_MISC_FLAG_0x200);
}

// NOT_DECOMPILED marioMain

void fn_80124DF8();

void fn_80124DF8()
{
    MarioWork * mp = &work;
    mp->previousAirTimer = mp->airTimer;
    mp->previousRide = mp->hitObjRide;
    Vec3 delta;
    PSVECSubtract(&mp->position, &mp->previousPosition, &delta);
    f32 x = PSVECDotProduct(&mp->gravUnitRight, &delta);
    f32 z = PSVECDotProduct(&mp->gravUnitForward, &delta);
    f32 distance = sqrtf(x * x + z * z);
    if (distance > 0.1f)
    {
        mp->unknown_0x114 = distance;
        mp->unknown_0x118 = 0.0f;
    }
    else
    {
        mp->unknown_0x118 += fn_801213F4();
        if (mp->unknown_0x118 >= 50.0f)
        {
            mp->unknown_0x114 = 0.0f;
            mp->unknown_0x118 = 0.0f;
        }
    }
    mp->unknown_0x11c = distance;
    mp->olderPosition = mp->previousPosition;
    mp->previousPosition = mp->position;
    mp->trigFlags &= ~0x80000;
    mp->trigFlags &= ~0x40000000;
    mp->acrobatFlags &= ~0x200;
    mp->unknown_0x134.x = 0.0f;
    mp->unknown_0x134.y = 0.0f;
    mp->unknown_0x134.z = 0.0f;
    mp->unknown_0x140 = 0.0f;
    mp->unknown_0x144 = 0.0f;
    mp->unknown_0x30++;
}

// NOT_DECOMPILED fn_80124F3C
// NOT_DECOMPILED fn_801255D8
// NOT_DECOMPILED fn_80125B44

s32 fn_80125BBC()
{
    return (s32) (work.dispFlags >> 31);
}

void fn_80125BD0()
{
    MarioWork * mp = marioGetPtr();

    if (mp->animPoseIds[0] >= 0)
        func_80043b90(mp->animPoseIds[0]);
    if (mp->animPoseIds[1] >= 0)
        func_80043b90(mp->animPoseIds[1]);
    if (mp->animPoseIds[5] >= 0)
        func_80043b90(mp->animPoseIds[5]);
}

void fn_80125C2C()
{
    MarioWork * mp = marioGetPtr();

    if (mp->animPoseIds[0] >= 0)
        func_80043ca4(mp->animPoseIds[0]);
    if (mp->animPoseIds[1] >= 0)
        func_80043ca4(mp->animPoseIds[1]);
    if (mp->animPoseIds[5] >= 0)
        func_80043ca4(mp->animPoseIds[5]);
}

// NOT_DECOMPILED marioChgPose

void marioChgPoseTime(const char * name, s16 time)
{
    MarioWork * mp = marioGetPtr();
    if (mp->dispFlags & 2)
        return;
    if (mp->flags & 0x40000000)
        return;
    if (mp->curPoseName && strcmp(mp->curPoseName, name) == 0)
        return;
    mp->curPoseName = name;
    mp->poseTime = (u16) time;
    mp->trigFlags |= MARIO_TRIG_FLAG_POSE_CHANGED;
}

void marioChgPaper(const char * name)
{
    MarioWork * mp = &work;
    if (!(mp->dispFlags & MARIO_DISP_FLAG_PAPER))
        return;
    if (mp->dispFlags & MARIO_DISP_FLAG_LOCK_POSE)
        return;
    if (mp->flags & 0x40000000)
        return;
    if (mp->paperPoseName != NULL && !strcmp(mp->paperPoseName, name))
        return;
    mp->paperPoseName = name;
    mp->poseTime = 0;
    mp->trigFlags |= 0x2000;
}

void marioChgPaper2(const char * name)
{
    MarioWork * mp = &work;
    if (!(mp->dispFlags & MARIO_DISP_FLAG_PAPER))
        return;
    if (mp->dispFlags & MARIO_DISP_FLAG_LOCK_POSE)
        return;
    if (mp->flags & 0x40000000)
        return;
    if (mp->paperPoseName != NULL && !strcmp(mp->paperPoseName, name))
        return;
    mp->paperPoseName = name;
    mp->trigFlags |= 0x4000;
}

void marioSetPaperAnimeLocalTime(s16 time)
{
    MarioWork * mp = &work;
    mp->poseTime = (u16) time;
    animPoseSetLocalTime(mp->animPoseIds[mp->dispFlags >> 31], time);
}

// NOT_DECOMPILED marioPaperOn

void marioPaperOff()
{
    MarioWork * mp = &work;
    if ((mp->dispFlags & MARIO_DISP_FLAG_PAPER) && mp->paperPoseName != NULL)
    {
        animPoseSetPaperAnimGroup(mp->animPoseIds[0], NULL, false);
        mp->paperPoseName = NULL;
        mp->dispFlags &= ~MARIO_DISP_FLAG_PAPER;
        if (mp->animPoseIds[5] >= 0)
        {
            animPaperPoseRelease(mp->animPoseIds[5]);
            mp->animPoseIds[5] = -1;
        }
    }
}

void fn_801261AC()
{
    animPoseSetMaterialLightFlagOn(work.animPoseIds[0], 1);
}

void fn_801261C0()
{
    animPoseSetMaterialLightFlagOff(work.animPoseIds[0], 1);
}

bool marioIsAnimFinished()
{
    MarioWork * mp = marioGetPtr();
    if (mp->trigFlags & MARIO_TRIG_FLAG_POSE_CHANGED)
        return false;
    f32 loops = animPoseGetLoopTimes(mp->animPoseIds[mp->dispFlags >> 31]);
    if (loops >= 1.0f)
        return true;
    return false;
}

bool fn_8012623C()
{
    MarioWork * mp = &work;
    if (mp->animPoseIds[5] == -1)
        return true;
    if (mp->trigFlags & 0x2000)
        return false;
    return animPoseGetLoopTimes(mp->animPoseIds[5]) >= 1.0f;
}

s32 fn_801262A0()
{
    MarioWork * mp = &work;
    s32 id = mp->animPoseIds[5];
    if (id == -1)
        return -1;
    return (s32) animPoseGetAnimPosePtr(id)->unknown_0x24;
}

void marioGetScreenPos(Vec3 * worldPos, f32 * xOut, f32 * yOut, f32 * zOut)
{
    CamEntry * cam = camGetPtr(work.camId);
    GXProject(worldPos->x, worldPos->y, worldPos->z, cam->viewMtx, cam->projection, cam->viewport,
              xOut, yOut, zOut);
}

bool marioChkInScreen(s32 x, s32 y)
{
    return x >= 0 && x <= 600 && y >= 0 && y <= 480;
}

f32 marioGetScale()
{
    return (work.flags & MARIO_FLAG_BG_MODE) ? 0.8f : 2.0f;
}

f32 fn_801263C0();

f32 fn_801263C0()
{
    MarioWork * mp = &work;
    f32 scale = 1.0f;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        scale *= 0.6f;
    scale *= mp->scale.x;
    if (mp->miscFlags & 0x4000)
    {
        scale *= 3.5f;
        if (scale > 1.0f)
            scale = 1.0f;
    }
    return scale;
}

static inline f32 playerFacingDirection()
{
    MarioWork * mp = &work;
    f32 direction = mp->directionWorld;
    if (mp->dispFlags & MARIO_DISP_FLAG_LOCK_FACING)
    {
        Vec3 pos, target;
        pos.x = PSVECDotProduct(&mp->gravUnitRight, &mp->position);
        pos.y = PSVECDotProduct(&mp->gravUnitUp, &mp->position);
        pos.z = PSVECDotProduct(&mp->gravUnitForward, &mp->position);
        target.x = PSVECDotProduct(&mp->gravUnitRight, &mp->facingTarget);
        target.y = PSVECDotProduct(&mp->gravUnitUp, &mp->facingTarget);
        target.z = PSVECDotProduct(&mp->gravUnitForward, &mp->facingTarget);
        if (camCheck3d(mp->camId) == 0)
            direction = fn_8014F9F4(angleABf(pos.x, 0.0f, target.x, 0.0f));
        else
            direction = fn_8014F9F4(angleABf(pos.x, pos.z, target.x, target.z));
    }
    return direction;
}

f32 fn_80126410()
{
    MarioWork * mp = &work;
    f32 direction = playerFacingDirection();
    f32 angle = fn_8014F9F4(direction - mp->unknown_0x170);
    f32 facing = (f32) (s32) (0.5f + mp->dispDirectionTarget);
    if (!(mp->dispFlags & 0x1000000) && (facing == 290.0f || facing == 250.0f))
    {
        facing = 180.0f;
        if (angle >= 180.0f)
            facing = 0.0f;
    }

    bool turn = false;
    if (!marioChkKey() || !marioCtrlOnChk() || (mp->flags & MARIO_FLAG_MOVE_POS))
    {
        if (mp->xzSpeed || (mp->dispFlags & MARIO_DISP_FLAG_LOCK_FACING))
            turn = true;
    }
    else if (mp->motionId == MOT_SLIDE && (mp->flags & 0x1000000))
        turn = true;
    else
    {
        if (mp->stickLateralMagnitude)
            turn = true;
        if (mp->motionId == MOT_SPACE_SWIM && mp->xzSpeed)
            turn = true;
        if (mp->posLockTimer > 0.0f || (mp->acrobatFlags & 0x200))
            turn = false;
    }

    if (turn)
    {
        if (angle >= 190.0f && angle <= 350.0f)
            facing = 0.0f;
        else if (angle >= 10.0f && angle <= 170.0f)
            facing = 180.0f;
    }
    return facing;
}

static inline void advanceFacingZero(MarioWork * mp)
{
    if (mp->trigFlags & 0x400)
    {
        mp->trigFlags &= ~0x400;
        mp->trigFlags &= ~0x100;
    }
    mp->trigFlags |= 0x200;
    f32 step;
    if ((mp->trigFlags & 0x100) == 0)
        step = 0.125f * (-30.0f - mp->dispDirectionCurrent) * fn_801213F4();
    else
        step = 0.3f * (10.0f - mp->dispDirectionCurrent) * fn_801213F4();
    mp->dispDirectionCurrent += step;
    if ((mp->trigFlags & 0x100) == 0)
    {
        if (mp->dispDirectionCurrent < -20.0f)
            mp->trigFlags |= 0x100;
    }
    else if (mp->dispDirectionCurrent >= 0.0f)
    {
        mp->dispDirectionCurrent = 0.0f;
        mp->trigFlags &= ~0x100;
    }
}

// The two US0 paths differ in when a turn can settle at 180 degrees.
// If already past 180, the clamp is inside the initial step, before bit 0x100 is set.
static inline void advanceFacing180(MarioWork * mp, bool past180)
{
    if (mp->trigFlags & 0x200)
        mp->trigFlags &= ~(0x200 | 0x100);
    mp->trigFlags |= 0x400;
    f32 step;
    if ((mp->trigFlags & 0x100) == 0)
        step = 0.125f * (210.0f - mp->dispDirectionCurrent) * fn_801213F4();
    else
        step = 0.3f * (170.0f - mp->dispDirectionCurrent) * fn_801213F4();
    mp->dispDirectionCurrent += step;
    if ((mp->trigFlags & 0x100) == 0)
    {
        if (mp->dispDirectionCurrent > 200.0f)
            mp->trigFlags |= 0x100;
        else if (past180 && mp->dispDirectionCurrent <= 180.0f)
        {
            mp->dispDirectionCurrent = 180.0f;
            mp->trigFlags &= ~0x100;
        }
    }
    else if (!past180 && mp->dispDirectionCurrent <= 180.0f)
    {
        mp->dispDirectionCurrent = 180.0f;
        mp->trigFlags &= ~0x100;
    }
}

void marioMakeDispDir()
{
    MarioWork * mp = &work;
    if (mp->dispFlags & 0x1000000)
        return;
    if (mp->flags & 0x40000000)
    {
        if (!camCheck3d(mp->camId))
            mp->dispDirectionTarget = fn_80126410();
        else
            mp->dispDirectionTarget = 270.0f;
        mp->dispDirectionCurrent = mp->dispDirectionTarget;
        return;
    }
    if (!(mp->dispFlags & 0x100))
    {
        mp->dispDirectionTarget = fn_80126410();
        if (mp->dispFlags & 0x200)
            mp->dispDirectionCurrent = mp->dispDirectionTarget;
        if (mp->dispDirectionCurrent == mp->dispDirectionTarget)
        {
            mp->trigFlags &= ~0x100;
            return;
        }
    }

    if (mp->motionId == MOT_HAMMER)
    {
        if (mp->dispDirectionCurrent <= 180.0f)
        {
            if (mp->dispDirectionTarget == 0.0f)
            {
                mp->dispDirectionCurrent = 0.0f;
                mp->trigFlags &= ~0x100;
            }
            else if (mp->dispDirectionTarget == 180.0f)
            {
                mp->dispDirectionCurrent = 180.0f;
                mp->trigFlags &= ~0x100;
            }
        }
        else
        {
            if (mp->dispDirectionTarget == 0.0f)
            {
                mp->dispDirectionCurrent = 0.0f;
                mp->trigFlags &= ~0x100;
            }
            else
            {
                mp->dispDirectionCurrent = 180.0f;
                mp->trigFlags &= ~0x100;
            }
        }
        return;
    }

    if (mp->dispDirectionCurrent <= 180.0f)
    {
        f32 target = (f32) (s32) mp->dispDirectionTarget;
        if (target == 0.0f)
            advanceFacingZero(mp);
        else if (target == 180.0f)
            advanceFacing180(mp, false);
    }
    else
    {
        if (mp->dispDirectionTarget == 0.0f)
            advanceFacingZero(mp);
        else if (mp->dispDirectionTarget == 180.0f)
            advanceFacing180(mp, true);
    }
}

const char * toRearPose(const char * name);
const char * toFrontPose(const char * name);
void fn_80126B80();

void fn_80126B80()
{
    MarioWork * mp = &work;
    bool useRear = true;
    if (!camCheck3d(mp->camId))
        useRear = false;
    else if (mp->gravityType == MARIO_GRAVITY_LEFT || mp->gravityType == MARIO_GRAVITY_RIGHT)
        useRear = false;
    if (mp->character == PLAYER_MARIO)
    {
        if ((mp->dispFlags & (MARIO_DISP_FLAG_PAPER | MARIO_DISP_FLAG_FORCE_FRONT_POSE)) ||
            (mp->flags & 0x40000000))
            useRear = false;
    }
    else
        useRear = false;

    if (useRear)
    {
        f32 direction = playerFacingDirection();
        f32 angle = fn_8014F9F4(direction - mp->unknown_0x170);
        if (angle >= 290.0f || angle <= 70.0f)
        {
            const char * rear = toRearPose(mp->curPoseName);
            if (rear != NULL)
            {
                mp->dispFlags |= 0x80000000;
                marioChgPose(rear);
            }
            else if (!toFrontPose(mp->curPoseName))
                mp->dispFlags &= ~0x80000000;
        }
        else
        {
            mp->dispFlags &= ~0x80000000;
            const char * front = toFrontPose(mp->curPoseName);
            if (front != NULL)
                marioChgPose(front);
        }
    }
    else if (mp->dispFlags & 0x80000000)
    {
        mp->dispFlags &= ~0x80000000;
        const char * front = toFrontPose(mp->curPoseName);
        if (front != NULL)
            marioChgPose(front);
    }
}

// NOT_DECOMPILED fn_80126D98
// NOT_DECOMPILED fn_80127500

static inline void recordAfterimage(MarioWork * mp, MarioAfterimage * image, Mtx34 scale, Mtx34 rotation)
{
    image->pos.x = mp->position.x;
    image->pos.y = mp->position.y;
    image->pos.z = mp->position.z;
    if (mp->dispFlags & 0x40)
    {
        image->useRotation = 1;
        MarioWork * current = &work;
        f32 factor = current->flags & MARIO_FLAG_BG_MODE ? 0.8f : 2.0f;
        PSMTXScale(scale, 1.0f / (factor * current->scale.x), 1.0f / (factor * current->scale.y),
                   1.0f / (factor * current->scale.z));
        PSMTXConcat(scale, mp->unknown_0x130c, rotation);
        C_QUATMtx(image->rotation, rotation);
    }
    else
    {
        image->useRotation = 0;
        image->angle = mp->dispDirectionCurrent;
    }
}

void fn_8012769C()
{
    MarioWork * mp = &work;
    if (mp->effectFlags)
    {
        s32 interval = 6;
        s32 frame = mp->unknown_0x30;
        if (mp->motionId == MOT_SPINDASH)
            interval = 4;
        if (frame % interval == 0)
        {
            Mtx34 scale, rotation;
            recordAfterimage(mp, &marioAfterimages[marioAfterimageIndex], scale, rotation);
            marioAfterimageIndex++;
            if (marioAfterimageIndex >= 3)
                marioAfterimageIndex = 0;
        }
    }
}

void marioEffectFlagOn(u8 mask)
{
    s32 i;
    MarioAfterimage * image;
    MarioWork * mp = &work;
    if (!mp->effectFlags)
    {
        marioAfterimageIndex = 0;
        image = marioAfterimages;
        Mtx34 rotation, scale;
        for (i = 0; i < 3; i++, image++)
            recordAfterimage(mp, image, scale, rotation);
    }
    mp->effectFlags |= mask;
}

void marioEffectFlagOff(u8 mask)
{
    work.effectFlags &= ~mask;
}

static inline bool facingBack(f32 angle)
{
    angle = fn_8014F9F4(angle);
    return angle >= 90.0f && angle <= 270.0f;
}

static inline void mirrorModel(Mtx34 model, Mtx34 transform)
{
    PSMTXScale(transform, 1.0f, 1.0f, -1.0f);
    PSMTXConcat(transform, model, model);
}

void fn_8012791C(Mtx34 model, f32 direction)
{
    MarioWork * mp = &work;
    Mtx34 transform;
    f32 sign = 1.0f;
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
    f32 factor = work.flags & MARIO_FLAG_BG_MODE ? 0.8f : 2.0f;
    PSMTXScale(transform, mp->scale.x * factor, mp->scale.y * factor, mp->scale.z * factor);
    PSMTXConcat(model, transform, model);

    if (!(mp->dispFlags & 8) && mp->motionId == MOT_JABARA)
    {
        PSMTXScale(transform, 1.0f, 1.0f, facingBack(mp->axisRotation.x) ? -1.0f : 1.0f);
        PSMTXConcat(transform, model, model);
    }
    if (!(mp->dispFlags & 0xc00))
    {
        if (mp->dispFlags & 0x10)
        {
            mirrorModel(model, transform);
        }
        else if (!(mp->dispFlags & 8))
        {
            f32 facing = fn_8014F9F4(direction);
            if (facing >= 90.0f && facing <= 270.0f)
            {
                mirrorModel(model, transform);
                sign *= -1.0f;
            }
        }
    }
    else
    {
        if (mp->dispFlags & 0x400)
        {
            PSMTXScale(transform, 1.0f, 1.0f, 1.0f);
        }
        else
        {
            PSMTXScale(transform, 1.0f, 1.0f, -1.0f);
            sign *= -1.0f;
        }
        PSMTXConcat(transform, model, model);
    }
    if ((s32) camCheck3d(work.camId) == 1 &&
        (mp->gravityType == MARIO_GRAVITY_LEFT || mp->gravityType == MARIO_GRAVITY_RIGHT))
    {
        mirrorModel(model, transform);
        sign *= -1.0f;
    }
    if (fabsf(compAngle(0.0f, fn_8014F9F4(mp->axisRotation.y))) >= 90.0)
    {
        mirrorModel(model, transform);
        sign *= -1.0f;
    }
    if (fabsf(compAngle(0.0f, reviseAngle(mp->axisRotation.x))) >= 90.0f)
    {
        mirrorModel(model, transform);
        sign *= -1.0f;
    }

    f32 offset = 0.0f;
    if (!(mp->dispFlags & 0x1000000))
    {
        switch (mp->character)
        {
            case PLAYER_MARIO:
                offset = sign < 0.0f ? 4.0f : -4.0f;
                break;
            case PLAYER_PEACH:
                offset = sign < 0.0f ? 2.0f : -2.0f;
                break;
        }
    }
    offset *= mp->scale.z;
    PSMTXTrans(transform, -mp->pivotPoint.x, -mp->pivotPoint.y, -mp->pivotPoint.z + offset);
    PSMTXConcat(transform, model, model);
    PSMTXRotAxisRad(transform, &mp->gravUnitForward, DEG_TO_RAD(mp->axisRotation.z));
    PSMTXConcat(transform, model, model);
    PSMTXRotAxisRad(transform, &mp->gravUnitRight, DEG_TO_RAD(mp->axisRotation.x));
    PSMTXConcat(transform, model, model);

    f32 angle = fn_8014F9F4(direction - mp->unknown_0x170);
    if ((s32) camCheck3d(work.camId) == 1)
    {
        if (mp->gravityType == MARIO_GRAVITY_UP)
            PSMTXRotRad(DEG_TO_RAD(angle), transform, 'y');
        else if (mp->gravityType == MARIO_GRAVITY_LEFT)
        {
            Vec3 axis = {-1.0f, 0.0f, 0.0f};
            PSMTXRotAxisRad(transform, &axis, DEG_TO_RAD(angle));
        }
        else
            PSMTXRotAxisRad(transform, &mp->gravUnitUp, DEG_TO_RAD(angle));
    }
    else
    {
        PSMTXRotAxisRad(transform, &mp->gravUnitUp, DEG_TO_RAD(angle));
    }
    PSMTXConcat(transform, model, model);
    PSMTXRotAxisRad(transform, &mp->gravUnitUp, DEG_TO_RAD(fn_8014F9F4(mp->axisRotation.y)));
    PSMTXConcat(transform, model, model);
    if (mp->dispFlags & 0xc00)
    {
        f32 facing = fn_8014F9F4(direction);
        if (facing >= 90.0f && facing <= 270.0f)
        {
            angle = mp->dispFlags & 0x400 ? 180.0f : 0.0f;
            PSMTXRotAxisRad(transform, &mp->gravUnitUp, DEG_TO_RAD(angle));
            PSMTXConcat(transform, model, model);
        }
        else
        {
            angle = mp->dispFlags & 0x400 ? 0.0f : 180.0f;
            PSMTXRotAxisRad(transform, &mp->gravUnitUp, DEG_TO_RAD(angle));
            PSMTXConcat(transform, model, model);
        }
    }

    f32 sine, cosine;
    sincosf(mp->unknown_0x170, &sine, &cosine);
    PSMTXTrans(transform, mp->pivotPoint.x - sine * fabsf(offset), mp->pivotPoint.y,
               mp->pivotPoint.z - cosine * fabsf(offset));
    PSMTXConcat(transform, model, model);
}

static inline void offsetCharacterModel(Mtx34 mtx)
{
    MarioWork * mp = &work;
    f32 offset = 0.0f;
    switch (mp->character)
    {
        case PLAYER_PEACH:
            offset = -1.2f;
            break;
        case PLAYER_BOWSER:
            offset = -0.7f;
            break;
    }
    if (0.0f != offset)
    {
        if (mp->flags & MARIO_FLAG_BG_MODE)
            offset = 0.4f * offset;
        Mtx34 translation;
        Vec3 delta;
        PSVECScale(&mp->gravUnitUp, &delta, offset * mp->scale.y);
        PSMTXTrans(translation, delta.x, delta.y, delta.z);
        PSMTXConcat(translation, mtx, mtx);
    }
}

static inline f32 rideAngleRadians(MarioWork * mp)
{
    return DEG_TO_RAD(mp->unknown_0x170);
}

void fn_80127F60(MarioWork * mp)
{
    Mtx34 model, translation;
    Vec3 offset = {0.0f, 0.0f, 0.0f};
    Vec3 ride, pos;
    fn_8012791C(model, mp->dispDirectionCurrent);
    pos.x = mp->unknown_0x98.x + (mp->position.x + mp->modelTranslation.x);
    pos.y = mp->unknown_0x98.y + (mp->position.y + mp->modelTranslation.y);
    pos.z = mp->unknown_0x98.z + (mp->position.z + mp->modelTranslation.z);
    if (mp->ridePart != NULL && !camCheck3d(mp->camId))
    {
        fn_801B3F84(mp->ridePart, &ride);
        if (fabsf(compAngle(mp->unknown_0x170, 0.0f)) < 45.0f)
            pos.z = ride.z;
        else
            pos.x = ride.x;
        offset.x = 10.0f * sinf(rideAngleRadians(mp));
        offset.z = 10.0f * -cosf(rideAngleRadians(mp));
    }
    PSMTXTrans(translation, pos.x + offset.x, pos.y + offset.y, pos.z + offset.z);
    PSMTXConcat(translation, model, model);
    if (mp->dispFlags & 0x2000)
        GXSetZScaleOffset(0.1f, 0.0f);
    if (mp->dispFlags & 0x40)
        PSMTXCopy(mp->unknown_0x130c, model);
    offsetCharacterModel(model);

    if (mp->motionId == MOT_JABARA)
        mapSetPaperAmbColor((GXColor) {255, 255, 255, 255});
    if (mp->flags & 0x100000)
        mapSetPaperAmbColor((GXColor) {255, 255, 255, 255});
    switch ((u8) fn_8005B40C()->renderMode)
    {
        case 4:
            animPoseDrawMtx(mp->animPoseIds[work.dispFlags >> 31], model, 1, 0.0f, 1.0f);
            break;
        case 7:
            animPoseDrawMtx(mp->animPoseIds[work.dispFlags >> 31], model, 2, 0.0f, 1.0f);
            break;
        case 10:
        default:
            animPoseDrawMtx(mp->animPoseIds[work.dispFlags >> 31], model, 3, 0.0f, 1.0f);
            break;
    }
    mapResetPaperAmbColor();
    if (mp->dispFlags & 0x2000)
        GXSetZScaleOffset(1.0f, 0.0f);
}

static inline void drawCharacterModel(MarioWork * mp, Mtx34 mtx)
{
    animPoseDrawMtx(mp->animPoseIds[work.dispFlags >> 31], mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(mp->animPoseIds[work.dispFlags >> 31], mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(mp->animPoseIds[work.dispFlags >> 31], mtx, 3, 0.0f, 1.0f);
}

void fn_801282C0(MarioWork * mp)
{
    Mtx34 model, translation;
    fn_8012791C(model, mp->dispDirectionCurrent);
    PSMTXTrans(translation, mp->unknown_0x98.x + (mp->position.x + mp->modelTranslation.x),
               mp->unknown_0x98.y + (mp->position.y + mp->modelTranslation.y),
               mp->unknown_0x98.z + (mp->position.z + mp->modelTranslation.z));
    PSMTXConcat(translation, model, model);
    if (mp->dispFlags & 0x40)
        PSMTXCopy(mp->unknown_0x130c, model);
    offsetCharacterModel(model);
    drawCharacterModel(mp, model);
}

void marioDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    MarioWork * mp = (MarioWork *) param;
    fn_80127F60(mp);
    animPoseSetLocalTimeRate(mp->animPoseIds[work.dispFlags >> 31], mp->flags & 0x4000000 ? 0.75f : 1.0f);
}

void fn_801284D0(s32 cameraId, void * param)
{
    (void) cameraId;
    MarioWork * mp = (MarioWork *) param;
    if (mp->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    fn_80127F60(mp);
    animPoseSetLocalTimeRate(mp->animPoseIds[work.dispFlags >> 31], mp->flags & 0x4000000 ? 0.75f : 1.0f);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(mp->offscreenId, left, top, right, bottom);
}

void marioDrawAfterimg(Vec3 * pos, Mtx34 mtx, u8 alpha)
{
    MarioWork * mp = &work;
    Mtx34 model;
    PSMTXTrans(model, pos->x, pos->y, pos->z);
    PSMTXConcat(model, mtx, model);
    offsetCharacterModel(model);

    GXColor color;
    if (mp->effectFlags & 4)
        color = (GXColor) {255, 0, 0, alpha};
    else if (mp->effectFlags & 8)
        color = (GXColor) {0, 255, 255, alpha};
    else
        color = (GXColor) {255, 255, 255, alpha};
    s32 poseId = mp->animPoseIds[work.dispFlags >> 31];
    animPoseSetMaterialEvtColor(poseId, color);
    drawCharacterModel(mp, model);
}

// US0 calls marioDrawAfterimg out of line for each of the three samples.
#pragma dont_inline on
void fn_8012879C(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    MarioWork * mp = &work;
    u32 flags = animPoseGetMaterialFlag(mp->animPoseIds[work.dispFlags >> 31]);
    GXColor color = animPoseGetMaterialEvtColor(mp->animPoseIds[work.dispFlags >> 31]);
    Mtx34 model, scale;
    Vec3 offset, pos;
    sincosf(mp->unknown_0x170, &offset.x, &offset.z);
    offset.y = 0.0f;
    PSVECScale(&offset, &offset, 5.0f);
    animPoseSetMaterialFlagOn(mp->animPoseIds[work.dispFlags >> 31], 0x2000);
    MarioAfterimage * image;
    s32 i;
    s32 index = marioAfterimageIndex - 1;
    if (index < 0)
        index = 2;
    for (i = 0; i < 3; i++)
    {
        image = &marioAfterimages[index];
        if (image->useRotation)
        {
            f32 factor = work.flags & MARIO_FLAG_BG_MODE ? 0.8f : 2.0f;
            PSMTXScale(scale, factor * mp->scale.x, factor * mp->scale.y, factor * mp->scale.z);
            PSMTXQuat(model, image->rotation);
            PSMTXConcat(model, scale, model);
        }
        else
        {
            fn_8012791C(model, image->angle);
        }
        PSVECAdd(&image->pos, &mp->modelTranslation, &pos);
        PSVECAdd(&pos, &mp->unknown_0x98, &pos);
        PSVECAdd(&pos, &offset, &pos);
        u8 alpha;
        if (mp->motionId == MOT_SPINDASH)
        {
            if (i == 2)
                alpha = 32;
            else
                alpha = (u8) (128 - i * 64);
        }
        else
            alpha = (u8) (128 - i * 42);
        marioDrawAfterimg(&pos, model, alpha);
        if (--index < 0)
            index = 2;
    }
    animPoseSetMaterialFlagOff(mp->animPoseIds[work.dispFlags >> 31], 0x2000);
    animPoseSetMaterialFlagOn(mp->animPoseIds[work.dispFlags >> 31], flags);
    animPoseSetMaterialEvtColor(mp->animPoseIds[work.dispFlags >> 31], color);
}
#pragma dont_inline reset

// NOT_DECOMPILED toRearPose
// NOT_DECOMPILED toFrontPose
// NOT_DECOMPILED fn_80128F9C

void fn_80129330()
{
    MarioWork * mp = &work;
    if (mp->cam3dRelated == 0)
        mp->cam3dRelated = 2;
    else
        mp->cam3dRelated = 1;
}

s32 fn_8012935C()
{
    MarioWork * mp = &work;
    if (mp->flags & 1)
        return mp->cam3dRelated;
    return 0;
}

void fn_80129380()
{
    MarioWork * mp = &work;
    if (mp->flags & 1)
        mp->cam3dRelated = 0;
}

void fn_801293A0();

void fn_801293A0()
{
    MarioWork * mp = &work;
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return;
    if (camCheck3d(mp->camId))
        return;

    if (mp->gravityType == MARIO_GRAVITY_DOWN || mp->gravityType == MARIO_GRAVITY_UP)
    {
        f32 angle = angleABf(0.0f, 0.0f, mp->pseudoJoystickX, mp->pseudoJoystickY);
        mp->stickLateralMagnitude = fabsf(mp->stickLateralMagnitude * sinf(DEG_TO_RAD(angle)));
        f32 delta = compAngle(camGetPtr(mp->camId)->targetAngle, mp->stickDirection);
        if (fabsf(delta) < 1.0f || fabsf(delta) > 179.0f)
        {
            mp->stickLateralMagnitude = 0.0f;
            mp->stickDirection = 0.0f;
        }
        else if (delta > 0.0f)
        {
            mp->stickDirection =
                (s32) (fn_8014F9F4(camGetPtr(mp->camId)->targetAngle + 90.0f) + 0.5f);
        }
        else
        {
            mp->stickDirection =
                (s32) (fn_8014F9F4(camGetPtr(mp->camId)->targetAngle - 90.0f) + 0.5f);
        }
    }
    else
    {
        f32 angle = angleABf(0.0f, 0.0f, mp->pseudoJoystickX, mp->pseudoJoystickY);
        mp->stickLateralMagnitude = fabsf(mp->stickLateralMagnitude * cosf(DEG_TO_RAD(angle)));
        f32 delta = fabsf(compAngle(camGetPtr(mp->camId)->targetAngle, mp->stickDirection));
        if (delta > 89.0f && delta < 91.0f)
        {
            mp->stickLateralMagnitude = 0.0f;
            mp->stickDirection = 0.0f;
        }
        else if (delta < 90.0f)
            mp->stickDirection = 90.0f;
        else
            mp->stickDirection = 270.0f;
    }
}

s32 fn_80129608()
{
    MarioWork * mp = &work;
    if (mp->keyOff || mp->ctrl)
        return 1;
    if (mp->flags & 0x40000000)
        return 1;

    switch (mp->motionId)
    {
        case MOT_STAY:
        case MOT_JUMP_EVT:
        case MOT_SPRING:
        case MOT_HIT_SUI:
        case MOT_BOUNCE:
        case MOT_13:
        case MOT_THUDLEY_AIR:
        case MOT_THUDLEY_LAND:
        case MOT_HAMMER:
        case MOT_JABARA:
        case MOT_SLIT:
        case MOT_TALK:
        case MOT_HAZARD_RESPAWN_UNUSED:
        case MOT_HAZARD_RESPAWN:
        case MOT_HAZARD_RESPAWN_END:
        case MOT_FORCE_RESET:
        case MOT_DEATH:
        case MOT_FLIP_AIR:
        case MOT_HIT:
        case MOT_31:
        case MOT_32:
        case MOT_33:
        case MOT_34:
        case MOT_MEGA_STAR:
        case MOT_CHAR_CHANGE:
        case MOT_FAIRY_CHANGE:
        case MOT_FLIP:
            return 1;
        case MOT_DAMAGE:
        case MOT_FIRE:
            if (mp->xzSpeed <= 0.0f)
                return 1;
            break;
        default:
            if (mp->motionId >= MOT_35 && mp->motionId <= MOT_67)
                return 1;
            break;
    }
    return 0;
}

void fn_8012970C()
{
    MarioWork * mp = &work;
    if (fn_80129608())
    {
        mp->unknown_0x164 = 1.0f;
        return;
    }
    if (fn_8016BAC0())
    {
        bool increase = false;
        if (mp->motionId == MOT_WALK || mp->motionId == MOT_DASH)
            increase = true;
        else if (mp->motionId == MOT_SWIM)
        {
            if (!fn_80113254())
                increase = true;
        }
        else if (mp->motionId == MOT_SPACE_SWIM)
        {
            if (!fn_80116D88() && !fn_8011708C())
                increase = true;
        }
        if (mp->posLockTimer > 0.0f)
            return;
        if (increase)
        {
            mp->unknown_0x164 += (1.0f / 30.0f) * fn_801213F4();
            if (mp->unknown_0x164 > 2.0f)
                mp->unknown_0x164 = 2.0f;
        }
        else if ((mp->flags & 0x30000) && mp->xzSpeed <= fn_801185A4())
            mp->unknown_0x164 = 1.0f;
    }
    else
    {
        bool decrease = false;
        bool limitSpeed = false;
        if (mp->motionId == MOT_WALK || mp->motionId == MOT_DASH ||
            mp->motionId == MOT_SWIM || mp->motionId == MOT_SPACE_SWIM)
            decrease = true;
        else if (mp->motionId == MOT_CROUCH)
        {
            decrease = true;
            if (mp->flags & 0x30000)
                limitSpeed = true;
        }
        else if (mp->motionId == MOT_JUMP || mp->motionId == MOT_FALL || mp->motionId == MOT_11)
        {
            decrease = true;
            limitSpeed = true;
        }
        if (decrease)
        {
            mp->unknown_0x164 -= (1.0f / 30.0f) * fn_801213F4();
            if (mp->unknown_0x164 < 1.0f)
                mp->unknown_0x164 = 1.0f;
        }
        if (limitSpeed && mp->lastGroundSpeed > marioGetDashSpd())
            mp->lastGroundSpeed = marioGetDashSpd();
    }
}

BOOL fn_801298F8()
{
    MarioWork * mp = marioGetPtr();
    if (fn_80175E3C())
        return true;
    return mp->unknown_0x1478 > 0.0f;
}

s32 marioCalcDamageToEnemy(s32 damageType, s32 tribeId)
{
    MarioWork * mp = marioGetPtr();
    s32 damage = pouchGetAttack();
    if (damageType == 11)
        damage = 99;

    // US0 has separate jump-table destinations even for equal multipliers.
    switch (damageType)
    {
        case 19:
            damage *= 2;
            break;
        case 14:
            damage *= 2;
            break;
        case 15:
            if (mp->character == PLAYER_BOWSER)
                damage *= 4;
            else
                damage *= 2;
            break;
        case 1:
            damage *= 2;
            break;
        case 8:
            damage *= 2;
            break;
        case 4:
            damage *= 2;
            break;
        case 5:
            damage *= 2;
            break;
    }

    if (mp->flags & 0x40000000)
        damage *= 2;
    else if (mp->statusFlags & 0x40)
        damage *= 2;

    switch (mp->character)
    {
        case PLAYER_MARIO:
            if (pouchCheckHaveItem(ITEM_ID_CARD_MARIO))
                damage *= pouchGetCardCount(ITEM_ID_CARD_MARIO) + 1;
            break;
        case PLAYER_PEACH:
            if (pouchCheckHaveItem(ITEM_ID_CARD_PEACH))
                damage *= pouchGetCardCount(ITEM_ID_CARD_PEACH) + 1;
            break;
        case PLAYER_BOWSER:
            if (pouchCheckHaveItem(ITEM_ID_CARD_KOOPA))
                damage *= pouchGetCardCount(ITEM_ID_CARD_KOOPA) + 1;
            if (damageType == 0)
                damage *= 2;
            break;
        case PLAYER_LUIGI:
            if (pouchCheckHaveItem(ITEM_ID_CARD_LUIGI))
                damage *= pouchGetCardCount(ITEM_ID_CARD_LUIGI) + 1;
            break;
    }

    if (tribeId >= 0)
    {
        s32 card = npcGetTribe(tribeId)->catchCardItemId;
        if (card != 0 && pouchCheckHaveItem(card))
            damage *= pouchGetCardCount(card) + 1;
    }

    switch (damageType)
    {
        case 18:
            damage = (s32) (0.5f * damage + 0.9f);
            break;
    }
    return damage;
}

void marioPlayDamageSfx()
{
    MarioWork * mp = &work;
    s32 roll = irand(7500);
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        s32 index;
        if (roll < 2500)
            index = 0;
        else if (roll < 5000)
            index = 1;
        else
            index = 2;
        spsndSFXOn_3D(lbl_803E6DA0[mp->character][index], &mp->position);
    }
}

// NOT_DECOMPILED marioTakeDamage
// NOT_DECOMPILED marioUpdateCatch
// NOT_DECOMPILED fn_8012A2C0

void marioDropCatch()
{
    MarioWork * mp = &work;
    if (mp->caught.npc == NULL)
    {
        mp->unknown_0x3ac = 0;
        return;
    }
    switch (mp->catchType)
    {
        case 1:
            npcDropFromCatch(mp->unknown_0x18);
            mp->unknown_0x3ac = 0;
            break;
        case 2:
            fn_801632F0(mp->caught.fairy);
            mp->caught.fairy = NULL;
            mp->unknown_0x3ac = 0;
            break;
        case 3:
            mobjDropFromCatch(mp->caught.mobj);
            mp->caught.mobj = NULL;
            mp->unknown_0x3ac = 0;
            break;
    }
}

void marioSetInvincibility(f32 frames, s32 flags)
{
    work.invincibilityTimer = frames;
    switch (flags)
    {
        case 0:
            work.dispFlags &= ~0x300000;
            break;
        case 1:
            work.dispFlags |= 0x100000;
            work.dispFlags &= ~0x200000;
            break;
        case 2:
            work.dispFlags |= 0x200000;
            work.dispFlags &= ~0x100000;
            break;
    }
}

BOOL marioCheck3d()
{
    return camCheck3d(work.camId);
}

BOOL fn_8012A634()
{
    MarioWork * mp = &work;
    if (mp->invincibilityTimer > 0.0f)
        return false;

    u16 motion = mp->motionId;
    if (motion == MOT_HAZARD_RESPAWN_UNUSED || motion == MOT_HAZARD_RESPAWN ||
        motion == MOT_BOTTOMLESS || motion == MOT_DEATH || motion == MOT_HAZARD_RESPAWN_END ||
        motion == MOT_FORCE_RESET || motion == MOT_LIFE_SHROOM || motion == MOT_HIT ||
        motion == MOT_DAMAGE || motion == MOT_MEGA_STAR || motion == MOT_FLIP ||
        motion == MOT_CHAR_CHANGE || motion == MOT_FAIRY_CHANGE || motion == MOT_TALK)
        return false;

    if (motion >= MOT_35 && motion <= MOT_67)
    {
        switch (motion)
        {
            case MOT_GRAB:
                if (!fn_8016674C())
                    return false;
                // Fall through
            case MOT_FLEEP:
                if (!fn_80165D30())
                    return false;
                break;
            case MOT_BOMB:
            case MOT_SHRINK:
            case MOT_GROW:
            case MOT_PICCOLO:
            case MOT_BARRY:
            case MOT_SPINDASH:
            case MOT_CARRIE_MOUNT:
            case MOT_CARRIE_DISMOUNT:
                break;
            default:
                return false;
        }
    }
    if (fn_80113254())
        return false;
    if (fn_80116D88())
        return false;
    if (fn_80175E3C())
        return false;
    return !fn_80175B84();
}

// NOT_DECOMPILED fn_8012A79C
// NOT_DECOMPILED fn_8012A848

void fn_8012A8F4()
{
    if (work.ridePart != NULL)
    {
        work.ridePart = NULL;
        work.trigFlags &= ~0x20000000;
    }
}

bool fn_8012A920()
{
    MarioWork * mp = &work;
    if (mp->flags & 0x40000000)
        return false;

    u16 motion = mp->motionId;
    if (motion == MOT_HAZARD_RESPAWN_UNUSED || motion == MOT_HAZARD_RESPAWN ||
        motion == MOT_BOTTOMLESS || motion == MOT_HIT || motion == MOT_DEATH ||
        motion == MOT_HAZARD_RESPAWN_END || motion == MOT_FORCE_RESET ||
        motion == MOT_31 || motion == MOT_32 || motion == MOT_33 ||
        motion == MOT_MEGA_STAR || motion == MOT_CHAR_CHANGE ||
        motion == MOT_FAIRY_CHANGE || motion == MOT_FLIP)
        return false;

    if (motion >= MOT_35 && motion <= MOT_67)
    {
        switch (motion)
        {
            case MOT_GRAB:
            case MOT_SPINDASH:
                break;
            default:
                return false;
        }
    }
    if (fn_80175E3C())
        return false;
    return !fn_80175B84();
}

s32 fn_8012AA1C()
{
    return (work.miscFlags & 0x4000) != 0;
}

bool fn_8012AA30()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->caught.npc)
        return false;
    return !(mp->miscFlags & 0x800000);
}

u32 fn_8012AA7C()
{
    return work.miscFlags & 0x80000000;
}

// NOT_DECOMPILED marioSetGravity

s32 marioGetGravity()
{
    return work.gravityType;
}

void marioGetGravUnitDown(Vec3 * dest)
{
    PSVECScale(&work.gravUnitUp, dest, -1.0f);
}

void marioApplyGravity(Vec3 * in, Vec3 * out)
{
    Vec3 component;
    PSVECScale(&work.gravUnitRight, out, in->x);
    PSVECScale(&work.gravUnitUp, &component, in->y);
    PSVECAdd(out, &component, out);
    PSVECScale(&work.gravUnitForward, &component, in->z);
    PSVECAdd(out, &component, out);
}

void marioGravityDotProduct(Vec3 * in, Vec3 * out)
{
    out->x = PSVECDotProduct(&work.gravUnitRight, in);
    out->y = PSVECDotProduct(&work.gravUnitUp, in);
    out->z = PSVECDotProduct(&work.gravUnitForward, in);
}

void fn_8012AD7C(Vec3 * pos, f32 x, f32 y);

void fn_8012AD7C(Vec3 * pos, f32 x, f32 y)
{
    MarioWork * mp = &work;
    Vec3 right, forward, offset;
    sincosf(reviseAngle(camGetPtr(CAM_ID_3D)->targetAngle + 90.0f), &right.x, &right.z);
    right.y = 0.0f;
    if (camCheck3d(CAM_ID_3D))
    {
        Vec3 player = mp->position;
        f32 screenX, screenY, screenZ;
        marioGetScreenPos(&player, &screenX, &screenY, &screenZ);
        screenX -= 304.0f;
        screenY = 240.0f - screenY;
        f32 dx = x - screenX;
        f32 dy = y - screenY;
        PSVECScale(&right, &right, 47.0f * dx / 80.0f);
        pos->x = mp->position.x + right.x;
        pos->y = mp->position.y + 47.0f * dy / 80.0f;
        pos->z = mp->position.z + right.z;
    }
    else
    {
        CamEntry * cam = camGetPtr(CAM_ID_3D);
        sincosf(camGetPtr(CAM_ID_3D)->targetAngle, &forward.x, &forward.z);
        forward.y = 0.0f;
        PSVECSubtract(&mp->position, &cam->pos, &offset);
        PSVECScale(&forward, &offset, PSVECDotProduct(&forward, &offset));
        PSVECAdd(&cam->pos, &offset, pos);
        PSVECScale(&right, &right, (x / gp->framebufferWidth) * fabsf(cam->left - cam->right));
        PSVECAdd(pos, &right, pos);
        pos->y += (y / gp->framebufferHeight) * fabsf(cam->top - cam->bottom);
    }
}

void fn_8012AFEC()
{
    MarioWork * mp = &work;
    s32 reset = 0;
    if ((s32) camCheck3d(mp->camId) == 1)
        return;
    if (camGetPtr(mp->camId)->projectionType != GX_ORTHOGRAPHIC)
        return;

    if (mp->hitObjRide != NULL)
    {
        for (s32 i = 0; i < mp->numHitObjRideArray; i++)
        {
            HitObj * hit = mp->hitObjRideArray[i];
            if (hit != NULL && (hitGetAttr(hit) & 0x1000))
            {
                reset = 1;
                break;
            }
        }
    }
    else if (mp->hitObjUnder != NULL && (hitGetAttr(mp->hitObjUnder) & 0x1000))
        reset = 1;
    if (reset)
        fn_8012B104();
}

void fn_8012B104()
{
    MarioWork * mp = &work;
    if (mp->bottomlessCallback != NULL)
        mp->bottomlessCallback(mp->bottomlessArg);
    else
    {
        mp->position.z = 0.0f;
        mp->previousPosition.z = 0.0f;
        mp->olderPosition.z = 0.0f;
    }
    fn_8015B228();
}

static inline void updatePane()
{
    MarioWork * mp = &work;
    s32 pane;
    Vec3 pos;
    if (mp->motionId == MOT_BOTTOMLESS)
        pos = mp->respawnPosition;
    else
        pos = mp->position;

    pane = marioGetPaneForPos(&pos);
    if (pane != mp->pane)
    {
        if (mp->paneChangeFunc != NULL)
        {
            if (mp->paneChangeFunc(pane))
                mp->pane = pane;
        }
        else
        {
            mp->pane = pane;
        }
    }
}

void marioSetPaneBoundaries(MarioPaneBoundary * boundaries)
{
    MarioWork * mp = &work;
    mp->paneBoundaries = boundaries;
    updatePane();
}

s32 marioGetPaneForPos(Vec3 * pos)
{
    MarioPaneBoundary * boundary = work.paneBoundaries;
    if (boundary == NULL)
        return -1;

    for (s32 i = 0; boundary->min != MARIO_PANE_END; boundary++, i++)
    {
        if (boundary->min <= pos->z && pos->z <= boundary->max)
            return i;
    }
    return -1;
}

f32 fn_8013A790();
f32 fn_8013B46C();

static inline void adjustHeight(MarioWork * mp, f32 previous, f32 clearance)
{
    if (mp->miscFlags & 0x400000)
    {
        f32 change = previous - marioGetHeight();
        if (change > 0.0f)
            mp->position.y += change;
        else if (fabsf(change) < fabsf(clearance))
            mp->position.y += change;
        else
            mp->position.y -= clearance;
    }
}

void fn_8012B2E0()
{
    MarioWork * mp = &work;
    f32 clearance = 0.0f;
    BOOL widthRestored = false;
    BOOL heightRestored = false;
    Vec3 scale, base;
    f32 height, width, current, target;
    if (!(mp->flags & 0x80000000))
        return;

    // US0 tests both widths with the same getter. The fallback divides by a fresh read.
    width = fn_8013A790();
    if (!(width <= marioGetHitboxWidth()))
    {
        if (width >= marioGetHitboxWidth())
        {
            scale.x = mp->scale.x;
            scale.y = 0.0f;
            scale.z = mp->scale.z;
            base.x = mp->baseScale.x;
            base.y = 0.0f;
            base.z = mp->baseScale.z;
            current = PSVecMag(&scale);
            target = PSVecMag(&base);
            current += 0.05f;
            if (current >= target)
            {
                mp->scale.x = mp->baseScale.x;
                mp->scale.z = mp->baseScale.z;
                widthRestored = true;
            }
            else
            {
                PSVECNormalize(&scale, &scale);
                PSVECScale(&scale, &scale, current);
                mp->scale.x = scale.x;
                mp->scale.z = scale.z;
            }
        }
        else
            mp->scale.x = mp->scale.z = width / marioGetHitboxWidth();
    }

    height = fn_8013B46C();
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        Vec3 start, dir, point, offset;
        f32 distance;
        PSVECScale(&mp->gravUnitUp, &offset, 20.0f);
        PSVECAdd(&mp->position, &offset, &start);
        PSVECAdd(&start, &mp->hitPartOffsets[0], &start);
        PSVECScale(&mp->gravUnitUp, &dir, -1.0f);
        distance = 1000.0f;
        fn_80132584(&start, &dir, &point, NULL, &distance);
        distance -= 20.0f;
        if (distance < 0.0f)
            distance = 0.0f;
        clearance = distance;
        height += clearance;
    }
    if (!(height <= marioGetHeight()))
    {
        if (height >= fn_801311E0())
        {
            f32 previous = marioGetHeight();
            scale.y = mp->scale.y;
            base.y = mp->baseScale.y;
            current = fabsf(scale.y);
            target = fabsf(base.y);
            current += 0.05f;
            if (current >= target)
            {
                mp->scale.y = base.y;
                heightRestored = true;
            }
            else
                mp->scale.y = current;
            adjustHeight(mp, previous, clearance);
        }
        else if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        {
            f32 previous = marioGetHeight();
            scale.y = mp->scale.y;
            current = fabsf(scale.y);
            f32 limit = height / fn_801311E0();
            current += 0.05f;
            if (current >= limit)
                mp->scale.y = limit;
            else
                mp->scale.y = current;
            adjustHeight(mp, previous, clearance);
        }
        else
            mp->scale.y = height / fn_801311E0();
    }
    if (widthRestored && heightRestored)
        mp->flags &= ~0x80000000;
}

s32 fn_8012B67C(f32 width, f32 * scale)
{
    MarioWork * mp = &work;
    f32 available = fn_8013A790();
    if (width > available)
    {
        if (available <= 0.0f)
            *scale = 0.1f;
        else
            *scale = available / width;
        return 1;
    }
    *scale = mp->baseScale.x;
    return 0;
}

s32 fn_8012B70C(f32 height, f32 * scale)
{
    MarioWork * mp = &work;
    f32 available = fn_8013B46C();
    if (height > available)
    {
        if (available <= 0.0f)
            *scale = 0.1f;
        else
            *scale = available / height;
        return 1;
    }
    *scale = mp->baseScale.y;
    return 0;
}

// NOT_DECOMPILED fn_8012B79C

static inline void setPoseEffect(MarioWork * mp)
{
    for (s32 i = 0; i < 5; i++)
    {
        if (mp->animPoseIds[i] != -1)
            animPoseSetDispCallback2(mp->animPoseIds[i], (void *) fn_8012B79C, NULL);
    }
}

static inline void clearPoseEffect(MarioWork * mp)
{
    for (s32 i = 0; i < 5; i++)
    {
        if (mp->animPoseIds[i] != -1)
            animPoseSetDispCallback2(mp->animPoseIds[i], NULL, NULL);
    }
}

// NOT_DECOMPILED fn_8012BECC

void fn_8012BFDC()
{
    MarioWork * mp = &work;
    setPoseEffect(mp);
    mp->effectIntensity = 0;
    mp->effectStep = 6;
    mp->dispFlags |= 0x10000000;
}

void fn_8012C070()
{
    work.effectStep = -6;
}

void fn_8012C084()
{
    setPoseEffect(&work);
}

void fn_8012C0F0()
{
    clearPoseEffect(&work);
}

void fn_8012C150()
{
    setPoseEffect(&work);
}

void fn_8012C1BC()
{
    clearPoseEffect(&work);
}

void fn_8012C21C()
{
    MarioWork * mp = &work;
    SpaceSwimWork * state = fn_80114F14();
    if (mp->dispFlags & 0x10000000)
        setPoseEffect(mp);
    else if (mp->statusFlags & 0x61)
        setPoseEffect(mp);
    else if (state != NULL && state->mode != 0)
        setPoseEffect(mp);
}

void fn_8012C320()
{
    MarioWork * mp = &work;
    FairyEntry * fairy = fairyIdToPtr(0);
    if (fairy != NULL && !(mp->flags & 0x4000))
    {
        fn_80130204(11);
        fn_80175D44();
        fn_8016BA34();
        marioDropCatch();
        if (mp->motionId >= MOT_35 && mp->motionId <= MOT_67)
            marioChgMot(MOT_STAY);
        else if (mp->motionId == MOT_SLIT)
            marioChgMot(MOT_STAY);
        mp->flags |= 0x4000;
        fairyEnterRunMode(fairy, 1);
    }
}

void fn_8012C3D0()
{
    MarioWork * mp = &work;
    FairyEntry * fairy = fairyIdToPtr(0);
    if (mp->flags & 0x4000)
    {
        mp->flags &= ~0x4000;
        fairyEnterRunMode(fairy, 2);
    }
}

s32 fn_8012C42C()
{
    MarioWork * mp = &work;
    if (fairyGetNum() <= 0)
        return 0;
    if (mp->flags & 0x4000)
        return 0;
    switch (mp->motionId)
    {
        case MOT_CHAR_CHANGE:
        case MOT_FAIRY_CHANGE:
        case MOT_FLIP:
            return 0;
    }
    return 1;
}

void fn_8012C4A4(f32 z)
{
    MarioWork * mp = &work;
    mp->overrideZ = z;
    mp->savedZ = mp->position.z;
    mp->flags |= 0x400000;
}

void fn_8012C4C8(s32 useOverride)
{
    MarioWork * mp = &work;
    if (!(mp->flags & 0x400000))
        return;
    if (!useOverride)
    {
        if (!camCheck3d(mp->camId))
        {
            mp->position.z = mp->savedZ;
            updatePane();
        }
    }
    else if (!camCheck3d(mp->camId))
    {
        mp->savedZ = mp->position.z;
        mp->position.z = mp->overrideZ;
        updatePane();
    }
}

void marioLockRespawnPos(Vec3 * pos, Unk arg)
{
    MarioWork * mp = marioGetPtr();
    mp->respawnPosition.x = pos->x;
    mp->respawnPosition.y = pos->y;
    mp->respawnPosition.z = pos->z;
    mp->unknown_0x3e4 = arg != 0;
    mp->flags |= MARIO_FLAG_RESPAWN_LOCKED;
}

void marioUnlockRespawnPos()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & MARIO_FLAG_RESPAWN_LOCKED)
    {
        mp->flags &= ~MARIO_FLAG_RESPAWN_LOCKED;
        marioUpdateRespawnPos();
    }
}

void fn_8012C76C(Vec3 * target)
{
    work.facingTarget = *target;
    work.dispFlags |= 0x20;
}

void fn_8012C79C()
{
    work.dispFlags &= ~0x20;
}

// NOT_DECOMPILED fn_8012C7B4
// NOT_DECOMPILED fn_8012CA18
void marioAddTamara()
{
    MarioWork * mp = &work;
    if ((mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS) == 0)
    {
        mp->miscFlags |= MARIO_MISC_FLAG_SQUIRPS;
        fn_8011EC44(0);
        fn_8012CE38();
    }
}

void fn_8012CE14()
{
    clearCompanionFlag(MARIO_MISC_FLAG_SQUIRPS);
}

void fn_8012CE38()
{
    MarioWork * mp = &work;
    if (mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS)
    {
        FairyEntry * fairy = fairyGetExtra();
        if (fairy != NULL)
        {
            fairy->unknown_0xcc = fn_8012CA18;
            fairyEnterRunMode(fairy, 6);
        }
    }
}

// Adds Luvbi. Only one extra companion is possible, so Squirps is removed first.
void fn_8012CE88()
{
    MarioWork * mp = &work;
    if ((mp->miscFlags & MARIO_MISC_FLAG_LUVBI) == 0)
    {
        if (mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS)
            fn_8012CE14();
        mp->miscFlags |= MARIO_MISC_FLAG_LUVBI;
        fn_8011EC44(1);
    }
}

void fn_8012CEEC()
{
    clearCompanionFlag(MARIO_MISC_FLAG_LUVBI);
}

// Undoes fn_8012CF80.
void fn_8012CF10()
{
    MarioWork * mp = &work;
    GuideWork * guide = guideGetWork();
    marioChangeCharacter(mp->savedCharacter);
    mp->miscFlags &= ~6;
    guide->flag0 &= ~GUIDE_FLAG0_DISABLE;
    fn_8011EFBC();
    mp->miscFlags &= ~8;
}

// NOT_DECOMPILED fn_8012CF80
bool func_8012dab0()
{
    return (work.miscFlags & 8) != 0;
}
}
