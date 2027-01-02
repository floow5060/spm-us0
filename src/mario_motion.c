/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/offscreendrv.h>
#include <spm/framedrv.h>
#include <evt_cmd.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/casedrv.h>
#include <spm/effdrv.h>
#include <spm/fairy.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/mario_fairy.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mot_fairy_mario.h>
#include <spm/spmario.h>
#include <spm/mario_sbr.h>
#include <spm/mobjdrv.h>
#include <spm/mot_walk.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

bool fn_8015150C();
void fn_8014949C(Vec3 * pos);
void fn_800C77C4(EffEntry * effect, s32 index);
void fn_800C780C(EffEntry * effect, Vec3 * direction);
void fn_800C7940(EffEntry * effect, Mtx34 mtx);
f32 fn_800C7A44(EffEntry * effect, s32 index, Mtx34 base, Mtx34 mtx);
HitObj * fn_80141364(Vec3 * dir, BOOL checkAbove, s32 mode, f32 x, f32 y, f32 z, f32 radius);
EffEntry * fn_8024E628(s32 type, f32 x, f32 y, f32 z, f32 scale);
void * fn_80163634(Vec3 * pos, f32 * distance, f32 radius);
void fn_80163928(void * data);
BOOL fn_801461FC();
void fn_801497C8();

void fn_801666C4();
void fn_80154100(const char * name, BOOL enable);
void fn_80068F38(const char * name, f32 x, f32 y);
void fn_80069308(const char * name);
s32 fn_80069474(const char * name);
s32 fn_80069554(const char * name);
void fn_8011CE98();
void fn_80147650(MarioWork * mp);

void fn_80116DE4(f32 bounceEjection, f32 jumpEjection, Vec3 * direction, BOOL moving, NPCEntry * npc);
s32 fn_801711F0();
bool fn_80150B00();
bool fn_80150A88();
f32 fn_80118564();
f32 fn_801185A4();
void fn_80142200();

void fn_8011334C();
bool fn_80150A30();
bool fn_80150AB0();
void fn_8015A488();
f32 fn_8014A1C8();

f32 fn_8011209C();
f32 fn_801120AC();

void fn_8014218C();
void fn_801427EC();
void fn_80142864();
void fn_8012EA44();
void fn_8016C0EC();
void fn_80175C78();
void fn_80175D44();
f32 fn_8014F884();
void fn_801420D8(Vec3 * position, HitObj * floor);
void fn_80142358(MarioWork * mp, Vec3 * source);
void fn_80142464(Vec3 * source);
void fn_801424F8(Vec3 * source);
f32 fn_80143764(s32 paramType);

void fn_80144478(MotionEntry * entry);
void fn_8014463C(MotionEntry * entry);
void fn_801446A8(MotionGroup * group);

static inline void initJump(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4)
{
    jump->initJumpSpeed = jump->nextSpeedY = speed;
    jump->jumpAccel = jump->nextJumpAccel = accel;
    jump->param_3 = jump->nextParam_3 = param3;
    jump->param_4 = jump->nextParam_4 = param4;
    jump->jumpFallPhase = 0.0f;
    jump->speedY = 0.0f;
    jump->jumpFallYDifference = 0.0f;
}

// The original single-precision coefficients are rounded decimal approximations.
static inline f32 jumpSpeed(f32 t, f32 speed, f32 accel, f32 p3, f32 p4)
{
    return speed + 0.1666667f * (t * (6.0f * accel + 3.0f * p3 + 2.0f * p4)) +
           0.5f * (t * (t * (p3 + p4))) + 0.1666667f * (t * (t * (p4 * t)));
}

// The jump and fall paths evaluate this polynomial directly on the phase field.
// Both arguments are used more than once.
#define JUMP_DISTANCE(jump, t) \
    (0.0416667f * ((t) * ((t) * ((t) * ((jump)->param_4 * (t)))) + \
                   (t) * ((t) * ((t) * (4.0f * (jump)->param_3 + 6.0f * (jump)->param_4))) + \
                   (t) * ((t) * (12.0f * (jump)->jumpAccel + 12.0f * (jump)->param_3 + \
                                 11.0f * (jump)->param_4)) + \
                   (t) * (24.0f * (jump)->initJumpSpeed + 12.0f * (jump)->jumpAccel + \
                          8.0f * (jump)->param_3 + 6.0f * (jump)->param_4)))

static const char * landingSounds[] = {
    "SFX_P_MARIO_LAND1", "SFX_P_PEACH_LAND1", "SFX_P_KOOPA_LAND1", "SFX_P_MARIO_LAND1"
};

void fn_801115A4(MarioWork * mp);
void fn_80111FD0(MarioWork * mp);
void fn_801185E4(MarioWork * mp);
void fn_80118B28(MarioWork * mp);
void fn_801745D8(MarioWork * mp);
void fn_801748A8(MarioWork * mp);
void fn_801199D4(MarioWork * mp);
void fn_80119CB4(MarioWork * mp);
void fn_80119ED0(MarioWork * mp);
void fn_8011A380(MarioWork * mp);
void fn_8017315C(MarioWork * mp);
void fn_80173BA0(MarioWork * mp);
void fn_80173D00(MarioWork * mp);
void fn_80174408(MarioWork * mp);
void fn_80174A4C(MarioWork * mp);
void fn_80174CB0(MarioWork * mp);
void fn_801748E4(MarioWork * mp);
void fn_80174A30(MarioWork * mp);
void fn_8011AC20(MarioWork * mp);
void fn_8016FC04(MarioWork * mp);
void fn_801710D0(MarioWork * mp);
void fn_80171360(MarioWork * mp);
void fn_80172E5C(MarioWork * mp);
void fn_8017675C(MarioWork * mp);
void fn_80176200(MarioWork * mp);
void fn_8015FDD8(MarioWork * mp);
void fn_80160C4C(MarioWork * mp);
void fn_80161008(MarioWork * mp);
void fn_801604BC(MarioWork * mp);
void fn_80160B94(MarioWork * mp);
void fn_80174D08(MarioWork * mp);
void fn_80174F7C(MarioWork * mp);
void fn_80174FF8(MarioWork * mp);
void fn_8017532C(MarioWork * mp);
void fn_8014AE84(MarioWork * mp);
void fn_8016124C(MarioWork * mp);
void fn_80161488(MarioWork * mp);
void fn_8014AF7C(MarioWork * mp);
void fn_8014B388(MarioWork * mp);
void fn_8016CD00(MarioWork * mp);
void fn_801677A4(MarioWork * mp);
void fn_801695C4(MarioWork * mp);
void fn_80163EC4(MarioWork * mp);
void fn_80164590(MarioWork * mp);
void fn_80164B6C(MarioWork * mp);
void fn_80165930(MarioWork * mp);
void fn_80169D24(MarioWork * mp);
void fn_8016A3BC(MarioWork * mp);
void fn_8016A520(MarioWork * mp);
void fn_8016AD0C(MarioWork * mp);
void fn_8016CD7C(MarioWork * mp);
void fn_8016D70C(MarioWork * mp);
void fn_8016B020(MarioWork * mp);
void fn_8016B414(MarioWork * mp);
void fn_8016C118(MarioWork * mp);
void fn_8016C6C4(MarioWork * mp);
void fn_8016C764(MarioWork * mp);
void fn_8016CBE8(MarioWork * mp);
void fn_80147ED8(MarioWork * mp);
void fn_80117590(MarioWork * mp);
void fn_80112168(MarioWork * mp);
void fn_80112A10(MarioWork * mp);
void fn_801160A0(MarioWork * mp);
void fn_80116820(MarioWork * mp);
void fn_80146D4C(MarioWork * mp);
void fn_8015E598(MarioWork * mp);
void fn_8015F308(MarioWork * mp);
void fn_80175434(MarioWork * mp);
void fn_801757C0(MarioWork * mp);

MarioMotFuncs marioMotTbl[78] = {
    {fn_801115A4, fn_80111FD0},
    {fn_801185E4, NULL},
    {fn_80118B28, NULL},
    {fn_801745D8, fn_801748A8},
    {fn_801199D4, fn_80119CB4},
    {fn_80119ED0, fn_8011A380},
    {fn_801745D8, NULL},
    {fn_8017315C, fn_80173BA0},
    {fn_80173D00, fn_80174408},
    {fn_801745D8, fn_801748A8},
    {fn_80174A4C, fn_80174CB0},
    {fn_80174A4C, NULL},
    {fn_801748E4, fn_80174A30},
    {fn_8011AC20, NULL},
    {fn_8016FC04, fn_801710D0},
    {fn_8016FC04, fn_801710D0},
    {mot_hammer, mot_hammer_post},
    {fn_80171360, fn_80172E5C},
    {fn_8017675C, fn_80176200},
    {mot_talk, NULL},
    {fn_8015FDD8, NULL},
    {fn_8015FDD8, NULL},
    {mot_22, NULL},
    {mot_23, NULL},
    {fn_80160C4C, fn_80161008},
    {fn_801604BC, fn_80160B94},
    {fn_80174D08, fn_80174F7C},
    {fn_80174FF8, fn_8017532C},
    {mot_28, fn_8014AE84},
    {mot_29, NULL},
    {fn_8016124C, fn_80161488},
    {mot_31, fn_8014AF7C},
    {mot_32, mot_32_post},
    {mot_33, fn_8014B388},
    {mot_34, mot_34_post},
    {fn_8016CD00, NULL},
    {fn_801677A4, fn_801695C4},
    {fn_80163EC4, fn_80164590},
    {fn_80164B6C, fn_80165930},
    {fn_80169D24, fn_8016A3BC},
    {fn_8016A520, fn_8016AD0C},
    {fn_8016CD7C, fn_8016D70C},
    {fn_8016B020, fn_8016B414},
    {mot_spindash, mot_spindash_post},
    {fn_8016C118, fn_8016C6C4},
    {fn_8016C764, fn_8016CBE8},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80147ED8, NULL},
    {fn_80117590, NULL},
    {fn_80112168, fn_80112A10},
    {fn_801160A0, fn_80116820},
    {fn_80146D4C, NULL},
    {fn_80147650, NULL},
    {fn_8015E598, fn_8015F308},
    {fn_80175434, fn_801757C0},
    {mot_parasol_guard, mot_75_post},
    {mot_fire, mot_fire_post},
    {fn_80147ED8, NULL},
};

f32 lbl_803E7448[4][JUMPPARA_MAX] = {
    {6.75f, -0.21f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     8.368f, -0.214f, -0.005f, 0.0f,
     32.0f, -10.0f, -15.0f},
    {6.75f, -0.21f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     8.368f, -0.214f, -0.005f, 0.0f,
     32.0f, -10.0f, -15.0f},
    {6.75f, -0.21f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     8.368f, -0.214f, -0.005f, 0.0f,
     32.0f, -10.0f, -15.0f},
    {7.462f, -0.208f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     8.857f, -0.192f, -0.005f, 0.0f,
     32.0f, -10.0f, -15.0f},
};

// The alternate table has three curves per character and no terminal fields.
f32 lbl_803E7538[4][JUMP_CURVE_PARAMS] = {
    {6.679f, -0.107f, 0.0f, 0.0f,
     -0.005f, -0.11f, 0.0f, 0.0f,
     8.368f, -0.115f, -0.002f, 0.0f},
    {6.679f, -0.107f, 0.0f, 0.0f,
     -0.005f, -0.11f, 0.0f, 0.0f,
     8.368f, -0.115f, -0.002f, 0.0f},
    {6.679f, -0.107f, 0.0f, 0.0f,
     -0.005f, -0.11f, 0.0f, 0.0f,
     8.368f, -0.115f, -0.002f, 0.0f},
    {7.397f, -0.117f, 0.0f, 0.0f,
     -0.005f, -0.117f, 0.0f, 0.0f,
     8.857f, -0.115f, -0.002f, 0.0f},
};

f32 lbl_803E75F8[4][JUMPPARA_MAX] = {
    {3.375f, -0.071f, 0.0f, 0.0f,
     -0.025f, -0.125f, 0.0f, 0.0f,
     4.197f, -0.09f, 0.0f, 0.0f,
     32.0f, -3.0f, -15.0f},
    {3.375f, -0.071f, 0.0f, 0.0f,
     -0.025f, -0.125f, 0.0f, 0.0f,
     4.197f, -0.09f, 0.0f, 0.0f,
     32.0f, -3.0f, -15.0f},
    {3.375f, -0.071f, 0.0f, 0.0f,
     -0.025f, -0.125f, 0.0f, 0.0f,
     4.197f, -0.09f, 0.0f, 0.0f,
     32.0f, -3.0f, -15.0f},
    {3.731f, -0.07f, 0.0f, 0.0f,
     -0.025f, -0.125f, 0.0f, 0.0f,
     4.438f, -0.084f, 0.0f, 0.0f,
     32.0f, -3.0f, -15.0f},
};

f32 lbl_803E76E8[4][4] = {
    {6.422f, -0.21f, 0.0f, 0.0f},
    {6.422f, -0.21f, 0.0f, 0.0f},
    {6.422f, -0.21f, 0.0f, 0.0f},
    {7.173f, -0.208f, 0.0f, 0.0f},
};

f32 lbl_803E7728[4][4] = {
    {6.348f, -0.107f, 0.0f, 0.0f},
    {6.348f, -0.107f, 0.0f, 0.0f},
    {6.348f, -0.107f, 0.0f, 0.0f},
    {7.021f, -0.117f, 0.0f, 0.0f},
};

f32 lbl_803E7768[JUMP_CURVE_PARAMS] = {
    6.75f, -0.21f, 0.0f, 0.0f,
    -0.05f, -0.3f, 0.0f, 0.0f,
    8.368f, -0.214f, -0.005f, 0.0f
};

f32 lbl_803E7798[JUMP_CURVE_PARAMS] = {
    3.375f, -0.071f, 0.0f, 0.0f,
    -0.025f, -0.125f, 0.0f, 0.0f,
    4.197f, -0.09f, 0.0f, 0.0f
};

f32 lbl_803E77C8[JUMP_CURVE_PARAMS] = {
    6.679f, -0.107f, 0.0f, 0.0f,
    -0.005f, -0.11f, 0.0f, 0.0f,
    8.368f, -0.115f, -0.002f, 0.0f
};

f32 lbl_803E77F8[4][8] = {
    {2.5f, -0.1f, -0.01f, 0.0f,
     -0.08f, -0.4f, 0.0f, 0.0f},
    {2.5f, -0.1f, -0.01f, 0.0f,
     -0.08f, -0.4f, 0.0f, 0.0f},
    {3.4f, -0.1f, -0.01f, 0.0f,
     -0.08f, -0.2f, -0.01f, 0.0f},
    {2.5f, -0.1f, -0.01f, 0.0f,
     -0.08f, -0.4f, 0.0f, 0.0f},
};

f32 lbl_803E7878[4][4] = {
    {8.11f, -0.283f, 0.0f, 0.0f},
    {8.11f, -0.265f, 0.0f, 0.0f},
    {8.11f, -0.236f, 0.0f, 0.0f},
    {8.816f, -0.26f, 0.0f, 0.0f},
};

f32 lbl_803E78B8[4][JUMP_CURVE_PARAMS] = {
    {4.136f, -0.315f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     4.136f, -0.315f, 0.0f, 0.0f},
    {4.136f, -0.315f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     4.136f, -0.315f, 0.0f, 0.0f},
    {4.136f, -0.315f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     4.136f, -0.315f, 0.0f, 0.0f},
    {4.115f, -0.312f, 0.0f, 0.0f,
     -0.05f, -0.3f, 0.0f, 0.0f,
     4.115f, -0.312f, 0.0f, 0.0f},
};

f32 lbl_803E7978[4][4] = {
    {8.11f, -0.497f, 0.0f, 0.0f},
    {8.11f, -0.443f, 0.0f, 0.0f},
    {8.11f, -0.368f, 0.0f, 0.0f},
    {8.816f, -0.603f, 0.0f, 0.0f},
};

// The landing handler calls this sound routine out of line in US0.
#pragma auto_inline off
void fn_801420D8(Vec3 * position, HitObj * floor)
{
    MarioWork * mp = marioGetPtr();
    if (floor == NULL)
        return;
    if (mp->miscFlags & 0x800000)
        return;
    u32 attr = hitGetAttr(floor);
    if (attr & 0x2000)
        return;
    if (attr & 0x100000)
        return;
    if ((attr & 0x80000000) && strcmp(mobjGetModelName(floor->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
        return;
    spsndSFXOn_3D(landingSounds[mp->character], position);
}
#pragma auto_inline reset

static inline void initRecoilJump(f32 speed)
{
    MarioJumpFallPara * jump = &marioGetPtr()->jumpFallPara;
    initJump(jump, speed, -0.638f, 0.0f, 0.0f);
    jump->maxJumpFallPhase = marioCalcFramesToPeak(speed, -0.638f, 0.0f, 0.0f);
}

void fn_8014218C()
{
    if (marioGetPtr()->motionId != MOT_SLIT)
        marioChgMotSub(MOT_STAY, 1);
}

void fn_801421C4(f32 springParam)
{
    marioGetPtr()->motTempF[6] = springParam;
    marioChgMotSub(MOT_SPRING, 1);
}

void fn_80142200()
{
    MarioWork * mp = marioGetPtr();
    mp->trigFlags |= 0x10000;
    marioChgMotSub(MOT_JUMP, 1);
    mp->flags |= 0x80;
    mp->hitObjJumpFrom = mp->hitObjRide;
    mp->hitObjRide = NULL;
    f32 speed = 7.0f;
    f32 accel = -0.7f;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        speed *= 0.48f;
        accel *= 0.48f;
    }
    marioSetJumpParaDirect(speed, accel, 0.0f, 0.0f);
}

void fn_80142358(MarioWork * mp, Vec3 * source)
{
    mp->trigFlags |= 0x10000;
    marioChgMotSub(MOT_HIT, 1);
    mp->flags |= 0x80;
    mp->hitObjJumpFrom = mp->hitObjRide;
    mp->hitObjRide = NULL;

    Vec3 player, origin;
    marioGravityDotProduct(&mp->position, &player);
    marioGravityDotProduct(source, &origin);
    if (!marioCheck3d())
    {
        if (player.x == origin.x)
            mp->directionView = fn_8014F884();
        else
            mp->directionView = angleABf(origin.x, 0.0f, player.x, 0.0f);
    }
    else
    {
        if (player.x == origin.x && player.z == origin.z)
            mp->directionView = fn_8014F884();
        else
            mp->directionView = angleABf(origin.x, origin.z, player.x, player.z);
    }
    mp->unknown_0x3cc = 0.0f;
    mp->xzSpeedFactor = 0.0f;
}

void fn_80142464(Vec3 * source)
{
    MarioWork * mp = marioGetPtr();
    fn_80142358(mp, source);
    initRecoilJump(6.51f);
    mp->xzSpeed = 1.6f;
}

void fn_801424F8(Vec3 * source)
{
    MarioWork * mp = marioGetPtr();
    fn_80142358(mp, source);
    initRecoilJump(6.5f);
    mp->xzSpeed = 1.6f;
    mp->trigFlags |= 0x40000;
}

void marioJumpNpc(f32 bounceEjection, f32 jumpEjection, Vec3 * direction, BOOL moving, NPCEntry * npc)
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        fn_80116DE4(bounceEjection, jumpEjection, direction, moving, npc);
        return;
    }
    if (mp->motionId == MOT_THUDLEY_AIR && !fn_801711F0() && fn_80150B00())
        mp->miscFlags |= 0x20000;
    marioChgMotSub(MOT_BOUNCE, 1);
    if (npc != NULL && (npc->tribeId == 334 || npc->tribeId == 335))
        mp->miscFlags |= 0x2000000;

    if (moving)
    {
        Vec3 unit, local;
        if (PSVecSquareMag(direction))
            PSVECNormalize(direction, &unit);
        else
            unit = (Vec3) {1.0f, 0.0f, 0.0f};
        marioGravityDotProduct(&unit, &local);
        mp->xzSpeed = bounceEjection + jumpEjection;
        if (mp->xzSpeed < fn_801185A4())
        {
            mp->unknown_0x15C = fn_801185A4();
            if (mp->xzSpeed > fn_80118564())
            {
                f32 t = (mp->xzSpeed - fn_80118564()) / (fn_801185A4() - fn_80118564());
                mp->xzSpeedFactor = 480.0f + 1440.0f * t;
                if (mp->xzSpeedFactor > 1440.0f)
                    mp->xzSpeedFactor = 1440.0f;
            }
            else
            {
                mp->xzSpeedFactor = 480.0f * (mp->xzSpeed / fn_80118564());
                if (mp->xzSpeedFactor > 480.0f)
                    mp->xzSpeedFactor = 480.0f;
            }
        }
        else
        {
            mp->unknown_0x15C = mp->xzSpeed;
            mp->xzSpeedFactor = 1440.0f;
        }
        mp->directionView = angleABf(0.0f, 0.0f, local.x, local.z);
        mp->directionWorld = mp->directionView;
        mp->unknown_0x3c8 = mp->directionWorld;
        mp->unknown_0x3c4 = mp->directionWorld;
    }
    else
    {
        mp->xzSpeed = 0.0f;
        mp->unknown_0x15C = marioGetDashSpd();
        mp->xzSpeedFactor = 0.0f;
    }
}

void fn_801427EC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x100000)
    {
        fn_80175C78();
        mp->trigFlags |= 0x10;
    }
    else if (mp->miscFlags & 0x800000)
    {
        mp->trigFlags |= 0x10;
        fn_8016C0EC();
    }
    else
        marioChgMotSub(MOT_TALK, 1);
}

void fn_80142864()
{
    fn_801302E8(3, 11);
    fn_80175D44();
    fn_8012EA44();
    marioDropCatch();
    marioChgMotSub(MOT_STAY, 1);
}

void marioMotion()
{
    MarioWork * mp = marioGetPtr();
    fn_80130C14();
    mp->hitObjs2[0] = NULL;
    do
    {
        marioMotTbl[mp->motionId].mainFunc(mp);
    } while (mp->trigFlags & 1);
}

void marioChgMot(s32 nextMotionId)
{
    marioChgMotSub(nextMotionId, 1);
}

void marioChgMotSub(s32 motionId, s32 runDelete)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x10000000)
        return;

    if ((mp->prevMotionId == MOT_THUDLEY_AIR || mp->prevMotionId == MOT_THUDLEY_LAND) &&
        (mp->dispFlags & 4))
        mp->dispFlags &= ~4;

    if ((mp->miscFlags & 0x100) && (u32) motionId <= 2)
    {
        Vec3 offset;
        f32 distance = PSVECDotProduct(&mp->gravUnitUp, &mp->hitPartOffsets[0]);
        PSVECScale(&mp->gravUnitUp, &offset, distance);
        PSVECAdd(&mp->position, &offset, &mp->position);
    }

    mp->prevMotionId = mp->motionId;
    mp->motionId = (u16) motionId;
    if (runDelete)
    {
        if (marioMotTbl[mp->prevMotionId].deleteFunc != NULL)
            marioMotTbl[mp->prevMotionId].deleteFunc(mp);
    }
    else if (mp->prevMotionId == MOT_JABARA)
    {
        if (marioMotTbl[mp->prevMotionId].deleteFunc != NULL)
            marioMotTbl[mp->prevMotionId].deleteFunc(mp);
    }
    mp->trigFlags |= 1;
}

void marioChgMot2(s32 motionId)
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x10000000)
        return;
    mp->prevMotionId = mp->motionId;
    mp->motionId = (u16) motionId;
    mp->trigFlags &= ~1;
    if (marioMotTbl[mp->prevMotionId].deleteFunc != NULL)
        marioMotTbl[mp->prevMotionId].deleteFunc(mp);
}

void marioClearJumpPara(MarioJumpFallPara * jump)
{
    memset(jump, 0, sizeof(*jump));
}

void fn_80142AD4(f32 * speed, f32 * accel, f32 * param3, f32 * param4)
{
    f32 scale = 0.48f;
    *speed = *speed * scale;
    *accel *= 0.75f;
    *param3 *= 0.75f;
    *param4 *= 0.75f;
}

static inline void scaleJumpCurve(f32 scale, f32 & speed, f32 & accel, f32 & param3, f32 & param4)
{
    speed *= scale;
    accel *= scale;
    param3 *= scale;
    param4 *= scale;
}

static inline void readHalfJumpCurve(const f32 * curve, f32 & speed, f32 & accel,
                                     f32 & param3, f32 & param4)
{
    speed = 0.5f * (*curve++);
    accel = 0.5f * (*curve++);
    param3 = 0.5f * (*curve++);
    param4 = 0.5f * *curve;
}

static inline const f32 * selectJumpCurve(MarioWork * mp)
{
    if (1.0f == mp->unknown_0x248)
    {
        if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
        {
            if (mp->statusFlags & 8)
                return lbl_803E78B8[mp->character];
            else if (mp->miscFlags & 0x800000)
                return lbl_803E7798;
            else
                return lbl_803E75F8[mp->character];
        }
        else
        {
            if (mp->statusFlags & 8)
                return lbl_803E78B8[mp->character];
            else if (mp->miscFlags & 0x800000)
                return lbl_803E7768;
            else
                return lbl_803E7448[mp->character];
        }
    }
    else
    {
        if (mp->statusFlags & 8)
            return lbl_803E78B8[mp->character];
        else if (mp->miscFlags & 0x800000)
            return lbl_803E77C8;
        else
            return lbl_803E7538[mp->character];
    }
}

void marioSetJumpPara()
{
    MarioWork * mp = marioGetPtr();
    const f32 * curve;
    f32 speed, accel, param3, param4;
    if (mp->miscFlags & MARIO_MISC_FLAG_WATER_JUMP)
    {
        if (mp->statusFlags & 8)
            curve = lbl_803E7978[mp->character];
        else
            curve = lbl_803E7878[mp->character];
        speed = curve[JUMP_SPEED];
        accel = curve[JUMP_ACCEL];
        param3 = curve[JUMP_PARAM3];
        param4 = curve[JUMP_PARAM4];
        marioSetJumpParaDirect(speed, accel, param3, param4);
        return;
    }
    switch (mp->motionId)
    {
        case MOT_HIT_SUI:
        {
            const f32 * hit = lbl_803E77F8[mp->character];
            speed = hit[JUMP_SPEED];
            accel = hit[JUMP_ACCEL];
            param3 = hit[JUMP_PARAM3];
            param4 = hit[JUMP_PARAM4];
            if (mp->flags & MARIO_FLAG_BG_MODE)
                fn_80142AD4(&speed, &accel, &param3, &param4);
            marioSetJumpParaDirect(speed, accel, param3, param4);
            break;
        }
        case MOT_BOUNCE:
        {
            bool high = false;
            if (!(mp->statusFlags & 8))
            {
                if (fn_80150A88())
                    high = true;
                else if (mp->prevMotionId == MOT_THUDLEY_AIR && fn_80150B00())
                    high = true;
            }
            if (mp->miscFlags & 0x2000000)
                high = false;
            mp->miscFlags &= ~0x2000000;
            const f32 * bounce;
            if (1.0f == mp->unknown_0x248)
            {
                if (high)
                    bounce = (mp->miscFlags & 0x800000) ? lbl_803E7768 : lbl_803E76E8[mp->character];
                else
                    bounce = lbl_803E78B8[mp->character];
            }
            else
            {
                if (high)
                    bounce = (mp->miscFlags & 0x800000) ? lbl_803E77C8 : lbl_803E7728[mp->character];
                else
                    bounce = lbl_803E78B8[mp->character];
            }
            speed = bounce[JUMP_SPEED];
            accel = bounce[JUMP_ACCEL];
            param3 = bounce[JUMP_PARAM3];
            param4 = bounce[JUMP_PARAM4];
            marioSetJumpParaDirect(speed, accel, param3, param4);
            break;
        }
        case MOT_JUMP:
        case MOT_CROUCH:
        case MOT_12:
        case MOT_THUDLEY_AIR:
        case MOT_JABARA:
        case MOT_SUCK_IN:
        {
            if (mp->trigFlags & 0x10000)
            {
                const f32 * base = lbl_803E7448[mp->character];
                if (mp->flags & 0x1000)
                {
                    readHalfJumpCurve(base, speed, accel, param3, param4);
                    if (mp->miscFlags & 0x800)
                        speed *= 0.6f;
                    marioSetJumpParaDirect(speed, accel, param3, param4);
                }
                break;
            }

            f32 speedY, jumpAccel, jumpParam3, jumpParam4;
            curve = selectJumpCurve(mp);
            if (!(mp->flags & 0x1000))
            {
                f32 walk = gp->gameSpeed * marioGetWalkSpd();
                f32 dash = gp->gameSpeed * marioGetDashSpd();
                if (mp->unknown_0x11c > walk)
                {
                    f32 startSpeed = curve[JUMP_SPEED];
                    f32 startAccel = curve[JUMP_ACCEL];
                    f32 startParam3 = curve[JUMP_PARAM3];
                    f32 startParam4 = curve[JUMP_PARAM4];
                    f32 endSpeed = curve[FAST_JUMP_SPEED];
                    f32 endAccel = curve[FAST_JUMP_ACCEL];
                    f32 endParam3 = curve[FAST_JUMP_PARAM3];
                    f32 endParam4 = curve[FAST_JUMP_PARAM4];
                    f32 t;
                    if (mp->dispFlags & 0x1000000)
                        t = mp->unknown_0x11c / (0.8f * walk);
                    else
                        t = (mp->unknown_0x11c - walk) / (0.8f * dash - walk);
                    if (t > 1.0f)
                        t = 1.0f;
                    speedY = startSpeed + t * (endSpeed - startSpeed);
                    jumpAccel = startAccel + t * (endAccel - startAccel);
                    jumpParam3 = startParam3 + t * (endParam3 - startParam3);
                    jumpParam4 = startParam4 + t * (endParam4 - startParam4);
                }
                else
                {
                    speedY = curve[JUMP_SPEED];
                    jumpAccel = curve[JUMP_ACCEL];
                    jumpParam3 = curve[JUMP_PARAM3];
                    jumpParam4 = curve[JUMP_PARAM4];
                }
            }
            else
            {
                readHalfJumpCurve(curve, speedY, jumpAccel, jumpParam3, jumpParam4);
            }
            if (mp->flags & 0x40000000)
                scaleJumpCurve(1.5f, speedY, jumpAccel, jumpParam3, jumpParam4);
            // US0 applies a unit scale to all four coefficients for this flag.
            if (mp->miscFlags & 0x4000)
                scaleJumpCurve(1.0f, speedY, jumpAccel, jumpParam3, jumpParam4);
            if (mp->miscFlags & 0x800)
                speedY *= 0.806f;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                fn_80142AD4(&speedY, &jumpAccel, &jumpParam3, &jumpParam4);
            marioSetJumpParaDirect(speedY, jumpAccel, jumpParam3, jumpParam4);
            break;
        }
    }
}

void marioSetFallPara()
{
    MarioWork * mp = marioGetPtr();
    const f32 * curve;
    if (1.0f == mp->unknown_0x248)
    {
        if (mp->motionId == MOT_HIT_SUI)
            curve = &lbl_803E77F8[mp->character][FALL_SPEED];
        else if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
            curve = &lbl_803E75F8[mp->character][FALL_SPEED];
        else
            curve = &lbl_803E7448[mp->character][FALL_SPEED];
    }
    else
        curve = &lbl_803E7538[mp->character][FALL_SPEED];

    f32 speed = curve[0];
    f32 accel = curve[1];
    f32 param3 = curve[2];
    f32 param4 = curve[3];
    if (mp->flags & 0x40000000)
        scaleJumpCurve(1.5f, speed, accel, param3, param4);
    if (mp->flags & MARIO_FLAG_BG_MODE)
        scaleJumpCurve(0.47f, speed, accel, param3, param4);
    marioSetJumpParaDirect(speed, accel, param3, param4);
}

f32 fn_801435D4()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->motionId)
    {
        case MOT_SWIM:
            return fn_8011209C();
        default:
            return lbl_803E7448[mp->character][JUMP_UNKNOWN_12];
    }
}

// US0 keeps the shared terminal-velocity lookup out of line in both jump setters.
#pragma dont_inline on
f32 fn_80143628()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->motionId)
    {
        case MOT_SWIM:
            return fn_801120AC();
        case MOT_FIRE:
            if (mp->miscFlags & 0x100)
                return fn_801120AC();
            return lbl_803E7448[mp->character][JUMP_TERMINAL];
        case MOT_BOTTOMLESS:
        case MOT_HAZARD_RESPAWN_UNUSED:
        case MOT_HAZARD_RESPAWN:
            return -10.0f;
        case MOT_JABARA:
            return -6.0f;
        case MOT_THUDLEY_AIR:
            if (mp->miscFlags & 0x100)
                return lbl_803E75F8[mp->character][THUDLEY_TERMINAL];
            return lbl_803E7448[mp->character][THUDLEY_TERMINAL];
        default:
            if (mp->miscFlags & 0x100)
                return fn_801120AC();
            return lbl_803E7448[mp->character][JUMP_TERMINAL];
    }
}

f32 fn_80143764(s32 paramType)
{
    SPM_ASSERT_NM_(1422, paramType >= 0 && paramType < JUMPPARA_MAX);
    return lbl_803E7448[marioGetPtr()->character][paramType];
}

#pragma dont_inline reset

void fn_801437E8(MarioJumpFallPara * jump)
{
    f32 previous = jump->jumpFallYDifference;
    f32 phase = jump->jumpFallPhase;
    f32 next = jump->jumpFallPhase + fn_801213F4();
    jump->jumpFallPhase = next;
    if (phase > jump->maxJumpFallPhase)
    {
        f32 elapsed = fn_801213F4();
        jump->nextSpeedY = jump->terminalVelocity;
        jump->jumpFallYDifference += jump->terminalVelocity * elapsed;
    }
    else if (next > jump->maxJumpFallPhase)
    {
        f32 distance = JUMP_DISTANCE(jump, jump->maxJumpFallPhase);
        f32 speed = jump->terminalVelocity;
        f32 remaining = next - jump->maxJumpFallPhase;
        jump->nextSpeedY = speed;
        jump->jumpFallYDifference = distance + speed * remaining;
    }
    else
    {
        jump->jumpFallYDifference = JUMP_DISTANCE(jump, jump->jumpFallPhase);
        jump->nextSpeedY = jumpSpeed(jump->jumpFallPhase, jump->initJumpSpeed, jump->jumpAccel,
                                     jump->param_3, jump->param_4);
    }
    jump->speedY = jump->jumpFallYDifference - previous;
}

f32 fn_80143A04(MarioJumpFallPara * jump)
{
    f32 previous = jump->jumpFallYDifference;
    jump->jumpFallPhase += fn_801213F4();
    if (jump->jumpFallPhase >= jump->maxJumpFallPhase)
        jump->jumpFallYDifference = JUMP_DISTANCE(jump, jump->maxJumpFallPhase);
    else
        jump->jumpFallYDifference = JUMP_DISTANCE(jump, jump->jumpFallPhase);
    jump->speedY = jump->jumpFallYDifference - previous;
    return jump->speedY;
}

#undef JUMP_DISTANCE

// Both frame searches are separate calls in US0, including in the recoil paths.
#pragma auto_inline off
f32 marioCalcFramesToPeak(f32 speed, f32 accel, f32 param3, f32 param4)
{
    s32 frm = 0;
    for (;;)
    {
        if (jumpSpeed(frm, speed, accel, param3, param4) < 0.0f)
            break;
        frm += 10;
        SPM_ASSERT_(1509, frm < 5000, "ジャンプのパラメータおかしくない？");
        if (frm >= 5000)
            return 60.0f;
    }
    if (frm == 0)
        return frm;
    do
    {
        frm--;
    } while (!(jumpSpeed(frm, speed, accel, param3, param4) >= 0.0f));
    return frm;
}

f32 marioCalcFramesToTerminalVel(f32 speed, f32 accel, f32 param3, f32 param4, f32 terminal)
{
    s32 frm = 0;
    for (;;)
    {
        if (jumpSpeed(frm, speed, accel, param3, param4) < terminal)
            break;
        frm += 10;
        SPM_ASSERT_(1547, frm < 5000, "落下のパラメータおかしくない？\n(%f %f %f %f)",
                    speed, accel, param3, param4);
        if (frm >= 5000)
            return 60.0f;
    }
    if (frm == 0)
        return frm;
    do
    {
        frm--;
    } while (!(jumpSpeed(frm, speed, accel, param3, param4) > terminal));
    return frm;
}

#pragma auto_inline reset

f32 marioSetJumpParaDirect(f32 speed, f32 accel, f32 param3, f32 param4)
{
    MarioWork * mp = marioGetPtr();
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    f32 frames;
    if (speed > 0.0f)
    {
        initJump(jump, speed, accel, param3, param4);
        jump->maxJumpFallPhase = frames = marioCalcFramesToPeak(speed, accel, param3, param4);
    }
    else
    {
        f32 terminal = fn_80143628();
        initJump(jump, speed, accel, param3, param4);
        frames = marioCalcFramesToTerminalVel(speed, accel, param3, param4, terminal);
        jump->maxJumpFallPhase = frames;
        jump->terminalVelocity = terminal;
    }
    return frames;
}

void fn_80144228(f32 speed, f32 accel, f32 param3, f32 param4)
{
    MarioWork * mp = marioGetPtr();
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    if (speed > 0.0f)
        initJump(jump, speed, accel, param3, param4);
    else
    {
        f32 terminal = fn_80143628();
        initJump(jump, speed, accel, param3, param4);
        jump->terminalVelocity = terminal;
    }
}

void fn_80144318(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4)
{
    initJump(jump, speed, accel, param3, param4);
    jump->maxJumpFallPhase = marioCalcFramesToPeak(speed, accel, param3, param4);
}

void fn_80144378(MarioJumpFallPara * jump, f32 speed, f32 accel, f32 param3, f32 param4,
                 f32 terminal)
{
    initJump(jump, speed, accel, param3, param4);
    jump->maxJumpFallPhase = marioCalcFramesToTerminalVel(speed, accel, param3, param4, terminal);
    jump->terminalVelocity = terminal;
}

void fn_801443F0(MarioJumpFallPara * jump)
{
    f32 t = jump->jumpFallPhase;
    jump->nextSpeedY = jump->initJumpSpeed +
                       0.1666667f * (t * (6.0f * jump->jumpAccel + 3.0f * jump->param_3 +
                                          2.0f * jump->param_4)) +
                       0.5f * (t * (t * (jump->param_3 + jump->param_4))) +
                       0.1666667f * (t * (t * (jump->param_4 * t)));
    jump->nextJumpAccel = jump->param_3 * t + jump->jumpAccel +
                          0.5f * ((1.0f + t) * (jump->param_4 * t));
    jump->nextParam_3 = jump->param_4 * t + jump->param_3;
    jump->nextParam_4 = jump->param_4;
}

void fn_80144478(MotionEntry * entry)
{
    MarioWork * mp = marioGetPtr();
    const f32 * curves = mp->unknown_0x248 == 1.0f ? lbl_803E7448[0] : lbl_803E7538[0];
    f32 speed, accel, param3, param4;
    if (mp->xzSpeedFactor > 480.0f)
    {
        f32 startSpeed = curves[JUMP_SPEED];
        f32 endSpeed = curves[FAST_JUMP_SPEED];
        f32 startAccel = curves[JUMP_ACCEL];
        f32 endAccel = curves[FAST_JUMP_ACCEL];
        f32 startParam3 = curves[JUMP_PARAM3];
        f32 endParam3 = curves[FAST_JUMP_PARAM3];
        f32 startParam4 = curves[JUMP_PARAM4];
        f32 endParam4 = curves[FAST_JUMP_PARAM4];
        f32 t = (mp->xzSpeedFactor - 480.0f) / 960.0f;
        speed = startSpeed + t * (endSpeed - startSpeed);
        accel = startAccel + t * (endAccel - startAccel);
        param3 = startParam3 + t * (endParam3 - startParam3);
        param4 = startParam4 + t * (endParam4 - startParam4);
    }
    else
    {
        speed = curves[JUMP_SPEED];
        accel = curves[JUMP_ACCEL];
        param3 = curves[JUMP_PARAM3];
        param4 = curves[JUMP_PARAM4];
    }
    fn_80144318(&entry->jump, speed, accel, param3, param4);
}

void fn_80144570(MotionEntry * entry)
{
    MarioWork * mp = marioGetPtr();
    const f32 * curves = mp->unknown_0x248 == 1.0f ? lbl_803E7448[0] : lbl_803E7538[0];
    f32 speed = curves[FALL_SPEED];
    f32 accel = curves[FALL_ACCEL];
    f32 param3 = curves[FALL_PARAM3];
    f32 param4 = curves[FALL_PARAM4];
    fn_80144378(&entry->jump, speed, accel, param3, param4, lbl_803E7448[0][JUMP_TERMINAL]);
}

f32 fn_8014462C()
{
    return lbl_803E7448[0][JUMP_TERMINAL];
}

void fn_8014463C(MotionEntry * entry)
{
    fn_80144318(&entry->jump, 7.5f, -0.2f, -0.003f, 0.0f);
}

void fn_801446A8(MotionGroup * group)
{
    MotionEntry * entry = group->entries;
    for (s32 i = 0; i < group->count; i++, entry++)
    {
        if ((entry->flags & 1) && !(entry->flags & 0x40))
        {
            if (entry->flags & 0x10)
                fn_80143A04(&entry->jump);
            else if (entry->flags & 0x20)
                fn_801437E8(&entry->jump);
        }
    }
}

static inline bool canEnterSwimMotion()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & MARIO_MISC_FLAG_WATER))
        return false;
    if (mp->caught.npc != NULL)
        return false;
    if (mp->flags & 0x100000)
        return false;
    if (mp->miscFlags & 0x800000)
        return false;
    return mp->motionId != MOT_SPINDASH;
}

f32 fn_80135CB0();
void fn_8014F7C4();
void fn_801120BC();
void fn_80112CD0();
s32 fn_8016FB08(s32 itemId, u32 arg);

static inline void advanceJumpPosition(MarioWork * mp, Vec3 * delta)
{
    PSVECScale(&mp->gravUnitUp, delta, mp->jumpFallPara.speedY);
    PSVECAdd(&mp->position, delta, &mp->position);
}

static inline void saveFallPeak(MarioWork * mp)
{
    mp->lastFallPeakPos.x = mp->position.x;
    mp->lastFallPeakPos.y = mp->position.y;
    mp->lastFallPeakPos.z = mp->position.z;
}

void marioJump()
{
    MarioWork * mp = marioGetPtr();
    Vec3 delta;
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    switch (mp->motionId)
    {
        case MOT_JUMP_EVT:
        case MOT_SPRING:
        case MOT_HIT_SUI:
        case MOT_33:
        case MOT_SWIM:
            fn_80135CB0();
            // fall through
        case MOT_THUDLEY_AIR:
            return;
    }
    if (mp->subMotionId < 10)
        return;

    f32 previousSpeed = jump->nextSpeedY;
    fn_80143A04(jump);
    if (mp->motionId != MOT_BOUNCE && jump->jumpFallPhase < jump->maxJumpFallPhase &&
        jump->jumpFallPhase >= 4.0f && !fn_80150A88() && !(mp->miscFlags & 1) &&
        !(mp->miscFlags & MARIO_MISC_FLAG_SWIM))
    {
        f32 adjustment = (mp->miscFlags & MARIO_MISC_FLAG_WATER) ? -0.263f : -0.526f;
        if (mp->flags & MARIO_FLAG_BG_MODE)
            adjustment *= 0.47f;
        fn_801443F0(jump);
        fn_80135CB0();
        if (mp->hitObjHead != NULL)
            return;
        advanceJumpPosition(mp, &delta);
        marioSetJumpParaDirect(jump->nextSpeedY + adjustment, jump->nextJumpAccel + adjustment,
                               jump->nextParam_3, jump->nextParam_4);
        if (jump->initJumpSpeed < 0.0f)
            jump->maxJumpFallPhase = 0.0f;
        mp->miscFlags |= 1;
    }
    if (jump->jumpFallPhase >= jump->maxJumpFallPhase ||
        (!(mp->miscFlags & MARIO_MISC_FLAG_WATER_JUMP) &&
         (mp->miscFlags & MARIO_MISC_FLAG_WATER) && (mp->miscFlags & MARIO_MISC_FLAG_0x200)))
    {
        if (previousSpeed > 0.0f)
            mp->jumpPeakAirTime = mp->airTimer;
        advanceJumpPosition(mp, &delta);
        fn_8014F7C4();
        marioSetFallPara();
        switch (mp->motionId)
        {
            case MOT_CROUCH:
            case MOT_HIT:
            case MOT_DAMAGE:
            case MOT_GRAB:
            case MOT_SPINDASH:
            case MOT_48:
            case MOT_64:
            case MOT_65:
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                saveFallPeak(mp);
                break;
            case MOT_BARRY:
            case MOT_GUARD:
            case MOT_FIRE:
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                    fn_801120BC();
                saveFallPeak(mp);
                break;
            default:
            {
                bool thudley = false;
                if ((mp->miscFlags & 0x20000) && pouchCheckPixlSelected(224) && marioChkKey() &&
                    marioCtrlOnChk())
                    thudley = true;
                if (canEnterSwimMotion())
                    fn_80112CD0();
                else
                    marioChgMotSub(MOT_FALL, 1);
                if (thudley)
                    fn_8016FB08(224, 0x400);
                mp->miscFlags &= ~0x20000;
                break;
            }
        }
    }
    fn_80135CB0();
    if (mp->hitObjHead == NULL)
        advanceJumpPosition(mp, &delta);
}

bool fn_801508B0();
void fn_80148134(MarioWork * mp, s32 mode, BOOL arg);
HitObj * fn_80135730(Vec3 * pos, f32 speed);
s32 fn_8012A79C(s32 id);
void fn_8015FDA8(f32 y);
void fn_80175A0C();
void fn_80175A64();
s32 fn_80175BD8();
extern const char * lbl_803E7A98[22];
s32 fn_80147E34();
void fn_8014549C();

void marioFall()
{
    MarioWork * mp = marioGetPtr();
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    if (!(mp->flags & 0x10) && !marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y))
    {
        mp->flags |= 0x80;
        mp->xzSpeed += 0.1f * -mp->xzSpeed;
    }
    if (mp->motionId == MOT_THUDLEY_AIR || mp->motionId == MOT_THUDLEY_LAND)
        return;

    if (!(mp->miscFlags & 0x100000) && (!marioKeyOffChk() || !marioCtrlOffChk()) &&
        !(mp->flags & 0x10))
        fn_80148134(mp, fn_801508B0() ? 2 : 1, true);
    clear_hitobj_ride();
    if (!fn_80150A88() && !(mp->miscFlags & 0x20000000) && mp->prevMotionId != MOT_BOUNCE)
    {
        f32 speed = (mp->miscFlags & 0x100) ? -0.75f : -1.5f;
        if (mp->flags & MARIO_FLAG_BG_MODE)
            speed *= 0.47f;
        fn_801443F0(jump);
        if (jump->nextSpeedY > speed)
            marioSetJumpParaDirect(speed, jump->nextJumpAccel, jump->nextParam_3,
                                   jump->nextParam_4);
    }

    if (!(mp->miscFlags & 0x4000000))
    {
        fn_801437E8(jump);
        Vec3 pos;
        HitObj * hit = fn_80135730(&pos, jump->speedY);
        if (hit != NULL)
        {
            mp->hitObjRide = hit;
            mp->hitObjJumpFrom = NULL;
            mp->position = pos;
        }
        else
        {
            Vec3 delta;
            PSVECScale(&mp->gravUnitUp, &delta, mp->jumpFallPara.speedY);
            PSVECAdd(&mp->position, &delta, &mp->position);
        }
        if (mp->hitObjRide != NULL)
            fn_8014549C();
    }
}

extern const char * lbl_803E7A28[18];
extern EvtScriptCode lbl_803E7A70[];
void fn_801452E8(HitObj * hit);

static inline bool allowLandingEvent(HitObj * hit)
{
    const char * model = mobjGetModelName(hit->owner.mobj);
    for (u32 i = 0; i < 18; i++)
    {
        if (strcmp(model, lbl_803E7A28[i]) == 0)
            return false;
    }
    return true;
}

void fn_801452E8(HitObj * hit)
{
    MarioWork * mp = marioGetPtr();
    u32 attr = hitGetAttr(hit);
    s32 amount;
    s32 duration;
    if ((attr & 0x80000000) && !allowLandingEvent(hit))
        return;
    if (attr & 0x100000)
        return;
    if (attr & 0x2000)
        return;

    if (mp->flags & 0x40000000)
    {
        amount = FLOAT(1.2f);
        duration = 100;
    }
    else if (mp->character == PLAYER_BOWSER)
    {
        if (mp->dispFlags & 0x1000000)
            return;
        if (mp->miscFlags & 0x4000)
            return;
        if (mp->miscFlags & 0x800000)
            return;
        f32 peak = PSVECDotProduct(&mp->gravUnitUp, &mp->lastFallPeakPos);
        f32 current = PSVECDotProduct(&mp->gravUnitUp, &mp->position);
        f32 distance = fabsf(peak - current);
        if (distance <= 25.0f)
            return;
        if (distance <= 50.0f)
        {
            amount = (mp->flags & 0x2000000) ? FLOAT(0.1f) : FLOAT(0.15f);
            duration = 200;
        }
        else
        {
            amount = (mp->flags & 0x2000000) ? FLOAT(0.2f) : FLOAT(0.3f);
            duration = 200;
        }
    }
    else
        return;

    EvtEntry * evt = evtEntryType(lbl_803E7A70, 0, 0, 0);
    evt->lw[0] = 5;
    evt->lw[1] = amount;
    evt->lw[2] = duration;
}

static inline bool canUseAbilityOnFloor(HitObj * hit)
{
    if (!hit)
        return false;
    if (!(hitGetAttr(hit) & 0x80000000))
        return true;
    const char * model = mobjGetModelName(hit->owner.mobj);
    for (const char ** name = lbl_803E7A98; *name; name++)
    {
        if (strcmp(model, *name) == 0)
            return false;
    }
    return true;
}

static inline void resumeSlit(MarioWork * mp)
{
    if (mp->flags & 0x100000)
        fn_80175A0C();
    else if ((mp->dispFlags & 0x1000000) && !fn_80175BD8())
        fn_80175C78();
}

static inline void resumeGroundMotion(MarioWork * mp, s32 previous)
{
    if (mp->xzSpeedFactor <= 0.0f)
    {
        mp->unknown_0x3ac = previous;
        marioChgMotSub(MOT_STAY, 1);
    }
    else
        marioChgMotSub(MOT_WALK, 1);
}

void fn_8014549C()
{
    MarioWork * mp = marioGetPtr();
    marioClearJumpPara(&mp->jumpFallPara);
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->flags &= ~0xc0;
    mp->dispFlags &= ~0x8000;
    mp->airTimer = 0.0f;
    mp->jumpPeakAirTime = 0.0f;
    s32 previous = mp->unknown_0x3ac;
    if (previous == 4)
        mp->unknown_0x3ac = 0;

    // The fall update calls this handler only after finding a floor.
    BOOL playLanding = true;
    if (mp->hitObjRide->flags & 2)
        playLanding = false;
    BOOL ability = (mp->miscFlags & 0x80) != 0;
    mp->miscFlags &= ~0x80;
    if (playLanding)
    {
        Vec3 pos = mp->position;
        fn_801420D8(&pos, mp->hitObjRide);
    }
    if (mp->motionId == MOT_HIT)
        mp->unknown_0x1478 = 0.0f;
    mp->jumpDistanceXZ = fabsf(distABf(mp->position.x, mp->position.z,
                                      mp->lastJumpStartEndPos.x, mp->lastJumpStartEndPos.z));
    mp->lastJumpStartEndPos = mp->position;
    u32 attr = hitGetAttr(mp->hitObjRide);
    if (mp->motionId != MOT_HAZARD_RESPAWN && fn_8012A79C(0) == 2 && (attr & 4))
    {
        f32 y = mp->position.y;
        marioChgMotSub(MOT_HAZARD_RESPAWN, 1);
        fn_8015FDA8(y);
        return;
    }
    if (playLanding)
        fn_801452E8(mp->hitObjRide);
    if (fn_8014597C())
    {
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        return;
    }
    if (ability && canUseAbilityOnFloor(mp->hitObjRide) && fn_80147E34())
        return;

    if (attr & 0x80000000)
    {
        if (!(mp->dispFlags & 0x1000000))
            resumeGroundMotion(mp, previous);
        else
            resumeSlit(mp);
    }
    else if (mp->stickLateralMagnitude > 0.0f && !(mp->flags & MARIO_FLAG_MOVE_POS))
    {
        if (!(mp->dispFlags & 0x1000000))
            marioChgMotSub(MOT_WALK, 1);
        else
            fn_80175A64();
    }
    else if (!(mp->dispFlags & 0x1000000))
    {
        if (!(mp->flags & MARIO_FLAG_MOVE_POS))
            resumeGroundMotion(mp, previous);
        else
            marioChgMotSub(mp->xzSpeed > mp->walkSpeed ? MOT_DASH : MOT_WALK, 1);
    }
    else
        resumeSlit(mp);
}

s32 fn_8014597C()
{
    MarioWork * mp = marioGetPtr();
    switch (mp->motionId)
    {
        case MOT_CROUCH:
        case MOT_HIT:
        case MOT_DAMAGE:
        case MOT_31:
        case MOT_32:
        case MOT_33:
        case MOT_34:
        case MOT_GRAB:
        case MOT_BARRY:
        case MOT_SPINDASH:
        case MOT_48:
        case MOT_64:
        case MOT_65:
        case MOT_GLIDE:
        case MOT_GUARD:
        case MOT_FIRE:
            return 1;
        case MOT_SLIDE:
            if (mp->flags & 0x1000000)
                return 1;
            break;
    }
    return 0;
}

s32 fn_80145A50()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_SWIM)
        return 1;
    if ((mp->miscFlags & 0x100) && (mp->miscFlags & 0x20))
        return 1;
    return 0;
}

static inline s32 waterJumpMode(MarioWork * mp)
{
    if (!(mp->miscFlags & MARIO_MISC_FLAG_WATER))
        return 0;
    if (!canEnterSwimMotion())
    {
        if ((mp->miscFlags & MARIO_MISC_FLAG_0x400) && fn_80150A30())
            return 1;
        return 0;
    }
    return 2;
}

s32 marioEndMotIfJump()
{
    MarioWork * mp = marioGetPtr();
    if (!fn_80150AB0())
        return 0;

    s32 mode = waterJumpMode(mp);
    if (!mode || mode == 1)
    {
        if (mode == 1)
        {
            mp->miscFlags |= MARIO_MISC_FLAG_WATER_JUMP;
            fn_8011334C();
        }
        marioChgMotSub(MOT_JUMP, 1);
        fn_8015A488();
    }
    else
        marioChgMotSub(MOT_SWIM, 1);
    return 1;
}

bool fn_80150BA0();
bool fn_801508E4();
s32 fn_80176090();
bool fn_8011A3C8(f32 y);

s32 fn_80145BDC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x40000000)
        return 0;
    if (mp->caught.npc != NULL)
        return 0;
    if (mp->miscFlags & 0x800000)
        return 0;
    if (mp->miscFlags & 0x4000)
        return 0;
    if (mp->hitObjRide != NULL)
    {
        CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
        if (entry != NULL && entry->type == 3)
        {
            if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                return 0;
        }
    }

    if ((mp->flags & 0x1000000) && mp->motionId == MOT_STAY)
    {
        marioChgMotSub(MOT_SLIDE, 1);
        return 1;
    }
    if (!fn_80150BA0())
        return 0;
    if (mp->flags & 0x1000000)
    {
        if (mp->hitObjRide != NULL)
            marioChgMotSub(MOT_SLIDE, 1);
    }
    else if (mp->unknown_0x238 >= 10.0f && !(mp->miscFlags & MARIO_MISC_FLAG_WATER))
    {
        marioChgMotSub(MOT_SLIDE, 1);
    }
    else
    {
        marioChgMotSub(MOT_CROUCH, 1);
    }
    return 1;
}

s32 fn_80145D40()
{
    MarioWork * mp = marioGetPtr();
    s32 allowed = 0;
    switch (mp->motionId)
    {
        case MOT_STAY:
        case MOT_WALK:
        case MOT_DASH:
        case MOT_SLIT:
        case MOT_SPACE_SWIM:
            if (mp->trigFlags & 1)
                break;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                break;
            if (mp->caught.npc != NULL)
                break;
            if (mp->motionId == MOT_SLIT && !fn_80176090())
                return 0;
            if (!(mp->miscFlags & 0x4000))
                allowed = 1;
            break;
    }
    return allowed;
}

static inline s32 canCheckWallMotion()
{
    MarioWork * mp = marioGetPtr();
    if (mp->caught.npc != NULL)
        return 0;
    if (mp->miscFlags & 0x800000)
        return 0;
    if (mp->miscFlags & 0x4000)
        return 0;
    return !(mp->miscFlags & 0x40000000);
}

s32 fn_80145DFC()
{
    MarioWork * mp = marioGetPtr();
    if (!canCheckWallMotion())
        return 0;

    HitObj * hit = NULL;
    f32 direction;
    if (!marioCheck3d())
    {
        if (fabsf(mp->pseudoJoystickY) > 60.0f)
        {
            if (mp->hitObjWallBack2D != NULL && (hitGetAttr(mp->hitObjWallBack2D) & 0x400))
            {
                hit = mp->hitObjWallBack2D;
                direction = 180.0f;
            }
            else if (mp->hitObjWallFront2D != NULL && (hitGetAttr(mp->hitObjWallFront2D) & 0x400))
            {
                hit = mp->hitObjWallFront2D;
                direction = 0.0f;
            }
        }
    }
    else if (mp->hitObjInteract != NULL && mp->stickLateralMagnitude)
    {
        f32 angle = fn_8014F9F4(180.0f + mp->stickDirection);
        if (fabsf(compAngle(angle, mp->unknown_0x218)) < 160.0f)
        {
            f32 delta = fabsf(compAngle(mp->unknown_0x218, 0.0f));
            if (delta < 10.0f || delta > 170.0f)
                return 0;
            if (hitGetAttr(mp->hitObjInteract) & 0x400)
            {
                hit = mp->hitObjInteract;
                direction = mp->unknown_0x218;
            }
        }
    }

    if (hit != NULL)
    {
        if (mp->character == PLAYER_BOWSER && mp->hitObjRide == NULL)
            return 0;
        if (fn_8011A3C8(mp->wallHitY))
        {
            mp->wallMotionAngle = direction;
            marioChgMotSub(MOT_13, 1);
            return 1;
        }
    }
    return 0;
}

s32 fn_80146008()
{
    MarioWork * mp = marioGetPtr();
    if (!fn_801508E4())
        return 0;
    if (!canCheckWallMotion())
        return 0;
    if (mp->character == PLAYER_BOWSER)
        return 0;
    if (marioCheck3d() == 1)
        return 0;
    if (mp->hitObjRide == NULL)
        return 0;
    if (!(hitGetAttr(mp->hitObjRide) & 0x400))
        return 0;

    Vec3 pos;
    f32 y, distance;
    f32 drop = 5.0f;
    f32 direction;
    pos.x = mp->position.x;
    pos.y = mp->position.y - drop;
    pos.z = mp->position.z;
    HitObj * hit = fn_8013C93C(&pos, &y, &distance, 1, 1, fn_801311A8(), marioGetHitboxWidth());
    if (hit != NULL)
    {
        mp->hitObjWallBack2D = hit;
        direction = 180.0f;
        mp->wallHitY = y;
    }
    else
    {
        pos.x = mp->position.x;
        pos.y = mp->position.y - drop;
        pos.z = mp->position.z;
        hit = fn_8013D194(&pos, &y, &distance, 1, 1, fn_801311A8(), marioGetHitboxWidth());
        if (hit != NULL)
        {
            mp->hitObjWallFront2D = hit;
            direction = 0.0f;
            mp->wallHitY = y;
        }
        else
            return 0;
    }
    mp->position.y -= drop;
    mp->wallMotionAngle = direction;
    marioChgMotSub(MOT_13, 1);
    return 1;
}

BOOL fn_801461FC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->character != PLAYER_PEACH)
        return false;
    if (!fn_8015150C())
        return false;
    if (mp->unknown_0x148c > 0.0f)
        return false;
    if (mp->caught.npc != NULL)
        return false;
    if (mp->miscFlags & 0x800)
        return false;
    if (mp->miscFlags & 0x800000)
        return false;
    if (mp->flags & 0x40000000)
        return false;
    if (mp->statusFlags & 4)
        return false;
    if (mp->airTimer - mp->jumpPeakAirTime < 5.0f)
        return false;
    if (mp->dispFlags & 0x1000000)
        return false;
    marioChgMotSub(MOT_GLIDE, 1);
    return true;
}

s32 fn_801517D4();
NPCPart * fn_801C2B44(MarioWork * mp, s32 param2, s32 param3);

s32 fn_8014630C()
{
    marioGetPtr();
    return 0;
}

s32 fn_80146330()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->flags & 0x20000))
        return 0;

    s32 mode = fn_8014630C();
    NPCPart * part = fn_801C2B44(mp, mode, fn_801517D4());
    if (part != NULL)
    {
        mp->ridePartPosition = part->position;
        mp->ridePart = part;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        if (mp->motionId != MOT_CROUCH)
        {
            if (!mp->stickLateralMagnitude && !mp->xzSpeed)
                marioChgMotSub(MOT_STAY, 1);
            else
                marioChgMotSub(MOT_WALK, 1);
        }
        return 1;
    }
    fn_8012A8F4();
    return 0;
}

s32 fn_80157E64();
s32 fn_80175C24();
s32 fn_8016D860();
s32 fn_80146418();

s32 fn_80146418()
{
    MarioWork * mp = marioGetPtr();
    if (func_8012dab0())
        return 0;
    if (fn_80157E64())
        return 0;
    if (mp->flags & 0x40000000)
        return 0;
    switch (mp->motionId)
    {
        case MOT_STAY:
        case MOT_WALK:
        case MOT_DASH:
        case MOT_31:
        case MOT_32:
        case MOT_33:
        case MOT_SWIM:
        case MOT_SPACE_SWIM:
            break;
        case MOT_SLIT:
            if ((mp->dispFlags & 0x1000000) && !(mp->flags & 0x100000))
                return 0;
            if (fn_80175C24())
                return 0;
            break;
        case MOT_PICCOLO:
            return fn_8016D860() != 0;
        default:
            return 0;
    }
    return 1;
}

s32 fn_80146528()
{
    MarioWork * mp = marioGetPtr();
    if (marioKeyOffChk() || marioCtrlOffChk())
        return 0;
    if (mp->motionId == MOT_35)
        return 0;
    if (mp->motionId == MOT_FLEEP)
        return 0;
    if (mp->motionId == MOT_CHAR_CHANGE || mp->motionId == MOT_FAIRY_CHANGE ||
        mp->motionId == MOT_FLIP)
        return 0;
    if (mp->motionId == MOT_BOTTOMLESS || mp->motionId == MOT_DEATH ||
        mp->motionId == MOT_LIFE_SHROOM)
        return 0;
    if (mp->motionId == MOT_31 || mp->motionId == MOT_32 ||
        mp->motionId == MOT_33 || mp->motionId == MOT_34)
        return 0;
    return 1;
}

s32 fn_80175B38();
s32 fn_80169B98();

bool fn_801465E4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_SLIT &&
        mp->motionId != MOT_PICCOLO)
        return false;
    if (mp->dispFlags & 0x1000000)
    {
        if (!(mp->flags & 0x100000))
            return false;
        if (!fn_80175B38())
            return false;
    }
    if ((mp->miscFlags & 0x4000) && !fn_80169B98())
        return false;
    if (mp->motionId == MOT_PICCOLO && !fn_8016D860())
        return false;
    if (mp->flags & 0x40000000)
        return false;
    return marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y) != 0;
}

bool fn_801466F4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & 0x10002)
        return false;
    if (!fn_801465E4())
        return false;
    if (fairyGetNum() > 0)
    {
        FairyEntry * fairy = fairyIdToPtr(0);
        if (fairy != NULL)
        {
            Vec3 pos = fairy->position;
            f32 x, y, z;
            marioGetScreenPos(&pos, &x, &y, &z);
            if (!marioChkInScreen((s32) x, (s32) y))
                return false;
        }
    }
    return true;
}

bool fn_801467C0()
{
    if (marioGetPtr()->miscFlags & 4)
        return false;
    return fn_801465E4();
}

void fn_801467F8(s32 mode);

void fn_801467F8(s32 mode)
{
    MarioWork * mp = marioGetPtr();
    if (marioCheck3d() == 1)
        return;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        return;
    if (mode != 0)
        return;

    Vec3 pos;
    Vec3 dir;
    Vec3 point;
    f32 distance;
    f32 sine, cosine;
    pos.x = mp->position.x;
    pos.y = mp->position.y + 11.0f;
    pos.z = mp->position.z;
    sincosf(mp->unknown_0x170, &sine, &cosine);
    dir.x = sine;
    dir.y = 0.0f;
    dir.z = cosine;
    f32 radius = 0.5f * fn_80130D24();
    distance = radius;
    if (fn_80132584(&pos, &dir, &point, NULL, &distance))
    {
        f32 backSine, backCosine;
        sincosf(reviseAngle(mp->unknown_0x170 + 180.0f), &backSine, &backCosine);
        dir.x = backSine;
        dir.y = 0.0f;
        dir.z = backCosine;
        distance = radius;
        if (!fn_80132584(&pos, &dir, NULL, NULL, &distance))
        {
            mp->position.x = point.x + -sine * radius;
            mp->position.z = point.z + -cosine * radius;
        }
    }
}

enum { MARIO_MODE = PLAYER_MARIO, MARIO_MODE_END = PLAYER_LUIGI + 1 };

void fn_801218B0(s32 group);
void fn_80146958(s32 charMode);
void fn_80165DD8();
void fn_8016D8A4();

void fn_80146958(s32 charMode)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_(3332, charMode >= MARIO_MODE && charMode < MARIO_MODE_END,
                "おかしなキャラになろうとしています\ncharMode = %d", charMode);
    if (mp->character == charMode)
        return;
    mp->nextCharacter = charMode;
    if (mp->flags & 0x100000)
    {
        fn_80175C78();
        mp->trigFlags |= 0x100000;
    }
    else if (mp->miscFlags & 0x800000)
    {
        mp->trigFlags |= 0x100000;
        fn_8016C0EC();
    }
    else if (mp->motionId == MOT_FLEEP)
    {
        fn_80165DD8();
        mp->trigFlags |= 0x100000;
    }
    else if (mp->motionId == MOT_PICCOLO)
    {
        fn_8016D8A4();
        mp->trigFlags |= 0x100000;
    }
    else
    {
        marioChgMotSub(MOT_CHAR_CHANGE, 1);
        mp->flags |= 0x10000000;
    }
}

void marioChangeCharacter(s32 charMode)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_(3387, charMode >= MARIO_MODE && charMode < MARIO_MODE_END,
                "おかしなキャラになろうとしています\ncharMode = %d", charMode);
    if (mp->character == charMode)
        return;
    _marioChangeCharacter(charMode);
}

void _marioChangeCharacter(s32 character)
{
    MarioWork * mp = marioGetPtr();
    u32 flags = 0;
    u32 lock;
    if (mp->character == PLAYER_LUIGI && mp->animPoseIds[6] != -1)
    {
        animPoseRelease(mp->animPoseIds[6]);
        mp->animPoseIds[6] = -1;
    }
    mp->character = (s8) character;
    if (mp->animPoseIds[fn_80125BBC()] != -1)
        flags = animPoseGetMaterialFlag(mp->animPoseIds[fn_80125BBC()]);
    fn_801218B0(0);
    for (s32 i = 0; i < 5; i++)
    {
        if (mp->animPoseIds[i] != -1)
            animPoseSetMaterialFlagOn(mp->animPoseIds[i], flags);
    }
    if (mp->character == PLAYER_LUIGI && mp->animPoseIds[6] <= -1)
        mp->animPoseIds[6] = animPoseEntry("p_jyabara", 2);

    lock = mp->dispFlags & MARIO_DISP_FLAG_LOCK_POSE;
    mp->dispFlags &= ~MARIO_DISP_FLAG_LOCK_POSE;
    mp->curPoseName = NULL;
    marioChgPose("S_1");
    mp->dispFlags |= lock;
    marioUpdateCharProperties();
    fn_8013146C();
}

void fn_80152E84(s32 character, s32 mode, s32 * x, s32 * y, s32 * w, s32 * h, s32 arg);
void fn_80146C54(s32 * left, s32 * top, s32 * width, s32 * height);

void fn_80146C54(s32 * left, s32 * top, s32 * width, s32 * height)
{
    MarioWork * mp = marioGetPtr();
    s32 x0, x1, y0, y1, w0, w1, h0, h1;
    fn_80152E84(mp->character, 1, &x0, &y0, &w0, &h0, 1);
    fn_80152E84(mp->nextCharacter, 1, &x1, &y1, &w1, &h1, 1);
    s32 xMin = x0;
    s32 xMax = x0 + w0;
    s32 yMin = y0;
    s32 yMax = y0 + h0;
    s32 right = x1 + w1;
    s32 bottom = y1 + h1;
    if (x1 < xMin)
        xMin = x1;
    if (right > xMax)
        xMax = right;
    if (y1 < yMin)
        yMin = y1;
    if (bottom > yMax)
        yMax = bottom;
    *left = xMin;
    *top = yMin;
    *width = xMax - xMin;
    *height = yMax - yMin;
}

static inline void beginChange(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->motTempU[0] = mp->flags;
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        if (mp->hitObjRide == NULL)
        {
            mp->flags &= ~0xf0000;
            mp->miscFlags &= ~1;
            mp->flags |= 0x300;
        }
        mp->flags |= 0x10002400;
        mp->subMotionId = 0;
    }
}

static inline void startChangeFrame(MarioWork * mp, const char * screen, const char * frame,
                                    s32 x, s32 y, s32 width, s32 height)
{
    frameOffscreenEntry(frame, "OFF_rot", "A_1", x, y, width, height);
    frameBindOffscreenEntry(frame, screen);
    frameOffscreenSetCallback(frame, (void *) fn_80154100);
    frameNameToPtr(frame)->flags |= FRAME_OFFSCREEN_DRAW;
    OffscreenEntry * entry = fn_800351B0(screen);
    entry->copyFormat = GX_TF_RGBA8;
    entry->textureFormat = GX_TF_RGBA8;
    spsndSFXOn_3D("SFX_P_CHANGE_LINE_DRAW1", &mp->position);
    if (mp->character == PLAYER_BOWSER)
        marioChgPose("I_1");
    else
        marioChgPose("I_2");
    mp->subMotionId++;
}

static inline void turnChangeFrame(MarioWork * mp, const char * frame)
{
    camGetPtr(mp->camId)->flag |= 0x800;
    mp->flags |= 0x100;
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->flags |= 0x200;
    frameNameToPtr(frame)->flags &= ~FRAME_OFFSCREEN_DRAW;
    spsndSFXOn_3D("SFX_P_CHANGE_LINE_TURN1", &mp->position);
    mp->subMotionId++;
}

static inline void endChangeFrame(MarioWork * mp, const char * screen, const char * frame)
{
    frameDeleteEntry(frame);
    offscreenDelete(screen);
    mp->flags &= ~0x10000000;
    mp->flags &= ~0x100;
    mp->flags &= ~0x2600;
    camGetPtr(mp->camId)->flag &= ~0x800;
}

// NOT_DECOMPILED fn_80146D4C

void marioChangePixl(s32 prevPixl, s32 newPixl)
{
    MarioWork * mp = marioGetPtr();
    mp->prevPixl = prevPixl;
    mp->curPixl = newPixl;
    if (mp->flags & 0x100000)
    {
        fn_80175C78();
        mp->trigFlags |= 0x200000;
    }
    else if (mp->miscFlags & 0x800000)
    {
        mp->trigFlags |= 0x200000;
        fn_8016C0EC();
    }
    else if (mp->miscFlags & 0x4000)
    {
        marioChgMotSub(MOT_GROW, 1);
        mp->trigFlags |= 0x200000;
    }
    else if (mp->motionId == MOT_FLEEP)
    {
        fn_80165DD8();
        mp->trigFlags |= 0x200000;
    }
    else if (mp->motionId == MOT_PICCOLO)
    {
        fn_8016D8A4();
        mp->trigFlags |= 0x200000;
    }
    else
    {
        marioChgMotSub(MOT_FAIRY_CHANGE, 1);
        mp->flags |= 0x10000000;
    }
}

void fn_80153BA0(s32 pixl, s32 x, s32 y, s32 * left, s32 * top, s32 * width, s32 * height);
void fn_80147420(s32 prevPixl, s32 newPixl, s32 * left, s32 * top, s32 * width, s32 * height);

static inline void clampBounds(s32 * x, s32 * y, s32 * w, s32 * h)
{
    if (*x < 0)
        *x = 0;
    if (*y < 0)
        *y = 0;
    if (*x + *w > 608)
        *x = 608 - *w;
    if (*y + *h > 480)
        *y = 480 - *h;
}

void fn_80147420(s32 prevPixl, s32 newPixl, s32 * left, s32 * top, s32 * width, s32 * height)
{
    // US0 calls the getter again on the fallback path.
    marioGetPtr();
    FairyEntry * fairy = fairyItemIdToPtr(prevPixl);
    if (fairy == NULL)
    {
        s32 character = marioGetPtr()->character;
        fn_80152E84(character, 1, left, top, width, height, 1);
        return;
    }
    Vec3 pos = fairy->position;
    f32 screenX, screenY, screenZ;
    marioGetScreenPos(&pos, &screenX, &screenY, &screenZ);
    s32 x0, x1, y0, y1, w0, w1, h0, h1;
    s32 sx = (s32) screenX;
    s32 sy = (s32) screenY;
    fn_80153BA0(prevPixl, sx, sy, &x0, &y0, &w0, &h0);
    fn_80153BA0(newPixl, sx, sy, &x1, &y1, &w1, &h1);
    clampBounds(&x0, &y0, &w0, &h0);
    clampBounds(&x1, &y1, &w1, &h1);
    s32 xMin = x0;
    s32 xMax = x0 + w0;
    s32 yMin = y0;
    s32 yMax = y0 + h0;
    s32 right = x1 + w1;
    s32 bottom = y1 + h1;
    if (x1 < xMin)
        xMin = x1;
    if (right > xMax)
        xMax = right;
    if (y1 < yMin)
        yMin = y1;
    if (bottom > yMax)
        yMax = bottom;
    *left = xMin;
    *top = yMin;
    *width = xMax - xMin;
    *height = yMax - yMin;
}

static const char * pixlScreen = "marioFairyOfs";
static const char * pixlFrame = "marioFairyFrm";

void fn_80147650(MarioWork * mp)
{
    const char * screen = pixlScreen;
    const char * frame = pixlFrame;
    beginChange(mp);
    switch (mp->subMotionId)
    {
        case 0:
            fn_801666C4();
            fn_80130204(7);
            fairyAllEnterRunMode1();
            mp->subMotionId = 10;
            break;
        case 10:
        {
            s32 x, y, w, h;
            fn_80147420(mp->prevPixl, mp->curPixl, &x, &y, &w, &h);
            offscreenEntry(screen);
            offscreenSetEntryType(screen, 1);
            startChangeFrame(mp, screen, frame, x, y, w, h);
            break;
        }
        case 11:
        {
            s32 x, y, w, h;
            fn_80147420(mp->prevPixl, mp->curPixl, &x, &y, &w, &h);
            fn_80068F38(frame, x, y);
            if (fn_80069554(frame))
                turnChangeFrame(mp, frame);
            break;
        }
        case 12:
            if (!fn_80069474(frame))
                break;
            if (mp->prevPixl != 0)
                fairyItemIdToPtr(mp->prevPixl)->flag0 |= 2;
            mp->subMotionId = 20;
            // fall through
        case 20:
            fn_8011CE98();
            fairyAllEnterRunMode2();
            fn_80130204(8);
            frameOffscreenSetImgAnim(frame, "A_2");
            fn_80069308(frame);
            spsndSFXOn_3D("SFX_P_CHANGE_LINE_TURN1", &mp->position);
            mp->subMotionId = 30;
            break;
        case 30:
            if (fn_80069474(frame))
            {
                endChangeFrame(mp, screen, frame);
                marioChgMotSub(MOT_STAY, 1);
            }
            break;
    }
}

bool fn_8005873C();
s32 fn_8005829C();
bool fn_8015110C();
void fn_80151800();
s32 fn_80147A08();
s32 fn_80147CBC();
s32 fn_80147D7C();

s32 fn_80147A08()
{
    MarioWork * mp = marioGetPtr();
    if (fn_8005873C())
        return 0;
    if (mp->flags & 0x40000000)
        return 0;
    if (!marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y))
        return 0;
    if (mp->statusFlags & 4)
        return 0;

    switch (mp->character)
    {
        case PLAYER_MARIO:
        {
            s32 story = evtGetValue(NULL, GSW(0));
            if (story > 0 && story < 16)
                return 0;
            if (fn_8005829C())
                return 0;
            if (mp->flags & MARIO_FLAG_BG_MODE)
                return 0;
            break;
        }
        case PLAYER_LUIGI:
            if (mp->caught.npc != NULL)
                return 0;
            if (mp->miscFlags & 0x40)
                return 0;
            if (func_8012dab0())
                return 0;
            if (mp->hitObjRide != NULL)
            {
                CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
                if (entry != NULL && entry->type == CASE_DOWN)
                {
                    if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                        return 0;
                }
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                return 0;
            break;
        case PLAYER_PEACH:
            if (mp->caught.npc != NULL)
                return 0;
            if (mp->miscFlags & 0x40)
                return 0;
            if (mp->unknown_0x1490 > 0.0f)
                return 0;
            if (mp->hitObjRide != NULL)
            {
                CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
                if (entry != NULL && entry->type == CASE_DOWN)
                {
                    if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                        return 0;
                }
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                return 0;
            break;
        case PLAYER_BOWSER:
            if (mp->caught.npc != NULL)
                return 0;
            if (mp->miscFlags & 0x40)
                return 0;
            if (mp->hitObjRide != NULL)
            {
                CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
                if (entry != NULL && entry->type == CASE_DOWN)
                {
                    if ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40))
                        return 0;
                }
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                return 0;
            break;
    }
    return 1;
}

s32 fn_80147CBC()
{
    if (fn_8015110C())
        return fn_80147A08();
    return 0;
}

void marioChgMotCharAbility()
{
    switch (marioGetPtr()->character)
    {
        case PLAYER_MARIO:
            marioChgMotSub(MOT_FLIP, 1);
            break;
        case PLAYER_LUIGI:
            marioChgMotSub(MOT_JABARA, 1);
            break;
        case PLAYER_PEACH:
            marioChgMotSub(MOT_GUARD, 1);
            break;
        case PLAYER_BOWSER:
            marioChgMotSub(MOT_FIRE, 1);
            break;
    }
}

s32 fn_80147D7C()
{
    if (!fn_80147CBC())
        return 0;
    marioChgMotCharAbility();
    return 1;
}

s32 fn_80147E34()
{
    if (!fn_80147A08())
        return 0;
    marioChgMotCharAbility();
    return 1;
}

// Shared no-op for motion IDs 46 through 67 and 77.
void fn_80147ED8(MarioWork * mp)
{
    (void) mp;
}

// NOT_DECOMPILED mot_22

void mot_23(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->subMotionId = 0;
    }
    switch (mp->subMotionId)
    {
        case 0:
            fn_80175D44();
            marioChgMotSub(MOT_STAY, 1);
            mp->subMotionId = 1;
            break;
        case 1:
            marioReset();
            break;
    }
}

typedef struct
{
    f32 acceleration;
    f32 deceleration;
} MovementRates;

extern MovementRates lbl_803E7C08[4];
f32 fn_801132A0();
f32 fn_80118564();
f32 fn_801185A4();

void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir)
{
    s32 step = 32;
    s32 limit = 480;
    f32 tolerance = 50.0f;
    BOOL accelerate = false;
    BOOL crouch = false;
    MovementRates * rates = &lbl_803E7C08[mp->character];
    BOOL steer = false;

    if ((mp->miscFlags & 0x10000000) || (inAir && !mp->stickLateralMagnitude))
    {
        if (mp->hitObjInteract && mp->airTimer)
        {
            mp->xzSpeedFactor = 0.0f;
            mp->xzSpeed = 0.0f;
        }
        return;
    }

    if (mp->statusFlags & 2)
        mode = 1;
    if (mode == 2)
    {
        limit = 1440;
        step = 64;
    }
    else if (!mp->stickLateralMagnitude && mode > 0 && mp->xzSpeedFactor > 480.0f)
        step = 64;
    if (mode == 1 && mp->xzSpeedFactor > limit)
    {
        limit = 1440;
        step *= 2;
    }
    if (inAir)
    {
        if (mp->motionId == MOT_BOUNCE ||
            (mp->prevMotionId == MOT_BOUNCE && mp->motionId == MOT_FALL))
            step /= 2;
        else
            step -= step / 4;
        tolerance = 1.0f;
    }
    else if (mp->motionId == MOT_CROUCH)
        crouch = true;

    mp->unknown_0x3c8 = mp->unknown_0x3c4;
    mp->unknown_0x3c4 = mp->stickDirection;
    if (mp->miscFlags & 0x20)
        step *= rates->deceleration;
    else if (!crouch)
    {
        if (mode == 1 && mp->xzSpeedFactor > 480.0f)
        {
            if (mp->stickLateralMagnitude &&
                fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) >= tolerance)
                step *= 2.0f * rates->deceleration;
            else
                step *= rates->deceleration;
        }
        else if (mp->stickLateralMagnitude &&
                 fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < tolerance)
        {
            step *= rates->acceleration;
            accelerate = true;
        }
        else if (inAir && mp->stickLateralMagnitude &&
                 fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 95.0f)
        {
            if (mp->xzSpeed)
            {
                if (mp->xzSpeedFactor < 480.0f &&
                    fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 30.0f)
                    step *= 0.5f * rates->acceleration;
                else
                {
                    step *= 0.5f * rates->acceleration;
                    steer = true;
                }
            }
            accelerate = true;
        }
        else if (mp->stickLateralMagnitude)
        {
            step *= 2.0f * rates->deceleration;
            if (inAir)
                step *= 0.75f;
        }
        else
        {
            step *= rates->deceleration;
            if (inAir)
                step *= 0.75f;
        }
    }
    else if (mp->stickLateralMagnitude &&
             fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 50.0f)
        step *= 0.5f * rates->deceleration;
    else
        step *= rates->deceleration;

    step *= fn_801213F4();
    if (accelerate)
    {
        mp->xzSpeedFactor += step;
        if (mp->xzSpeedFactor > limit)
            mp->xzSpeedFactor = limit;
        if (steer)
            mp->unknown_0x3c4 = mp->unknown_0x3c8;
    }
    else
    {
        if (!mp->stickLateralMagnitude &&
            (mp->motionId == MOT_BOUNCE || mp->prevMotionId == MOT_BOUNCE))
            step *= 0.45f;
        if (mp->motionId == MOT_SWIM)
        {
            // US0 tests the swim condition again after checking the stick.
            if (!mp->stickLateralMagnitude && mp->motionId == MOT_SWIM)
                step *= 0.45f;
        }
        else if (fn_80145A50())
            step *= 0.45f;
        if (inAir && mp->character == PLAYER_BOWSER)
            step *= 0.4f;

        mp->xzSpeedFactor -= step;
        if (mp->xzSpeedFactor < 0.0f)
            mp->xzSpeedFactor = 0.0f;
        else
            mp->unknown_0x3c4 = mp->unknown_0x3c8;
    }
    if (mp->hitObjInteract && mp->airTimer && accelerate &&
        fabsf(compAngle(mp->unknown_0x218, mp->directionView)) >= 170.0f)
        mp->xzSpeedFactor = 0.0f;

    if (steer)
    {
        // Unwrap the pair before interpolating across zero degrees.
        f32 previous, direction;
        if (mp->unknown_0x3c8 < 90.0f && mp->stickDirection > 270.0f)
        {
            previous = mp->unknown_0x3c8;
            direction = mp->stickDirection - 360.0f;
        }
        else if (mp->unknown_0x3c8 > 270.0f && mp->stickDirection < 90.0f)
        {
            previous = mp->unknown_0x3c8;
            direction = 360.0f + mp->stickDirection;
        }
        else
        {
            previous = mp->unknown_0x3c8;
            direction = mp->stickDirection;
        }
        mp->unknown_0x3c4 += 0.05f * (direction - previous);
        if (mp->unknown_0x3c4 < 0.0f)
            mp->unknown_0x3c4 += 360.0f;
        if (mp->unknown_0x3c4 >= 360.0f)
            mp->unknown_0x3c4 -= 360.0f;
    }
    if (mp->xzSpeedFactor > 0.0f)
        mp->directionView = mp->unknown_0x3c4;

    if (fn_80145A50())
        mp->xzSpeed = mp->xzSpeedFactor * fn_801132A0() / 1440.0f;
    else if ((mp->motionId == MOT_BOUNCE ||
              (mp->prevMotionId == MOT_BOUNCE && mp->motionId == MOT_FALL)) &&
             mp->unknown_0x15C > fn_801185A4())
    {
        mp->xzSpeed = mp->unknown_0x15C * mp->xzSpeedFactor / 1440.0f;
        if (mp->xzSpeed < fn_801185A4())
        {
            mp->unknown_0x15C = fn_801185A4();
            if (mp->xzSpeed > fn_80118564())
            {
                mp->xzSpeedFactor = 480.0f + 1440.0f * ((mp->xzSpeed - fn_80118564()) /
                                                         (fn_801185A4() - fn_80118564()));
                if (mp->xzSpeedFactor > 1440.0f)
                    mp->xzSpeedFactor = 1440.0f;
            }
            else
            {
                mp->xzSpeedFactor = 480.0f * (mp->xzSpeed / fn_80118564());
                if (mp->xzSpeedFactor > 480.0f)
                    mp->xzSpeedFactor = 480.0f;
            }
        }
    }
    else if ((mp->flags & 0x30000) && mp->lastGroundSpeed > fn_801185A4())
    {
        mp->xzSpeed = mp->lastGroundSpeed * mp->xzSpeedFactor / 1440.0f;
        if (mp->xzSpeed < fn_801185A4())
        {
            mp->lastGroundSpeed = fn_801185A4();
            mp->xzSpeedFactor = 1440.0f;
        }
    }
    else if (mp->xzSpeedFactor <= 480.0f)
        mp->xzSpeed = mp->xzSpeedFactor * marioGetWalkSpd() / 480.0f;
    else
        mp->xzSpeed = marioGetWalkSpd() + (mp->xzSpeedFactor - 480.0f) *
                                           (marioGetDashSpd() - marioGetWalkSpd()) / 960.0f;
}

void fn_801730C4();
void fn_80148BD8(Vec3 * pos);

BOOL fn_80148B8C();

BOOL fn_80148B8C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GUARD)
        return false;
    return mp->subMotionId < 30;
}

static inline f32 roundRecoilComponent(const f32 * value)
{
    return (s32) (1000.0f * *value + (*value >= 0.0f ? 0.5f : -0.5f)) / 1000.0f;
}

void fn_80148BD8(Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    if (!fn_80148B8C())
        return;

    Vec3 player, source;
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        Vec3 dir;
        PSVECSubtract(&mp->position, pos, &dir);
        if (0.0f != PSVecMag(&dir))
            PSVECNormalize(&dir, &dir);
        else
        {
            dir.x = -mp->unknown_0x1354;
            dir.y = -mp->unknown_0x1358;
            dir.z = -mp->unknown_0x135c;
            if (0.0f != PSVecMag(&dir))
                PSVECNormalize(&dir, &dir);
            else
            {
                sincosf(fn_8014F884(), &dir.x, &dir.z);
                dir.y = 0.0f;
            }
        }
        mp->unknown_0x1354 = roundRecoilComponent(&dir.x);
        mp->unknown_0x1358 = roundRecoilComponent(&dir.y);
        mp->unknown_0x135c = roundRecoilComponent(&dir.z);
        mp->xzSpeed = 1.6f;
        mp->motTempF[1] = 60.0f;
        mp->subMotionId = 25;
    }
    else
    {
        mp->trigFlags |= 0x10000;
        mp->flags |= 0x80;
        fn_801730C4();
        MarioJumpFallPara * jump = &marioGetPtr()->jumpFallPara;
        initJump(jump, 6.51f, -0.638f, 0.0f, 0.0f);
        jump->maxJumpFallPhase = marioCalcFramesToPeak(6.51f, -0.638f, 0.0f, 0.0f);
        mp->trigFlags &= ~0x10000;

        marioGravityDotProduct(&mp->position, &player);
        marioGravityDotProduct(pos, &source);
        if (!marioCheck3d())
            mp->directionView = angleABf(source.x, 0.0f, player.x, 0.0f);
        else
            mp->directionView = angleABf(source.x, source.z, player.x, player.z);
        mp->unknown_0x3cc = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        mp->miscFlags |= 0x10000000;
        mp->xzSpeed = 1.6f;
        mp->subMotionId = 20;
    }
}

// NOT_DECOMPILED mot_parasol_guard

void mot_75_post(MarioWork * mp)
{
    mp->flags &= ~0x80;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
    mp->miscFlags &= ~0x20;
    mp->miscFlags &= ~0x100000;
    mp->miscFlags &= ~0x10000000;
    mp->unknown_0x1490 = 0.0f;
    if (mp->motionId != MOT_SWIM && mp->motionId != MOT_JUMP && mp->motionId != MOT_FALL)
        mp->flags &= ~0x30000;
    if (mp->subMotionId < 30)
        fn_80151800();
}

// NOT_DECOMPILED fn_8014949C
// NOT_DECOMPILED fn_801495FC

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ u8 unknown_0x10[0x1c - 0x10];
/* 0x1C */ s32 unknown_0x1c;
/* 0x20 */ u8 unknown_0x20[0x38 - 0x20];
/* 0x38 */ s32 unknown_0x38;
/* 0x3C */ f32 scale;
/* 0x40 */ s16 unknown_0x40;
/* 0x42 */ u8 unknown_0x42[0x4c - 0x42];
/* 0x4C */ EffEntry * linkedEffect;
/* 0x50 */ u8 unknown_0x50[8];
} FireEffectPart;
SIZE_ASSERT(FireEffectPart, 0x58)

static inline FireEffectPart * fireParts(EffEntry * effect)
{
    return (FireEffectPart *) effect->userWork;
}

static inline CaseEntry * fireCase(HitObj * hit)
{
    CaseEntry * entry = caseCheckHitObj(hit);
    if (entry && entry->type != CASE_FIRE)
        return NULL;
    return entry;
}

void fn_801497C8()
{
    s32 i;
    MarioWork * mp;
    EffEntry * effect;
    BOOL flat;
    FireEffectPart * part;
    BOOL detached;

    mp = marioGetPtr();
    flat = !marioCheck3d();
    for (i = 0; i < 2; i++)
    {
        if (mp->fireEffectNames[i][0])
        {
            mp->hitObjs2[1] = NULL;
            break;
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (!mp->fireEffectNames[i][0])
            continue;
        effect = effNameToPtr(mp->fireEffectNames[i]);
        if (effect == NULL)
        {
            mp->fireEffectNames[i][0] = '\0';
            continue;
        }

        detached = false;
        if (fireParts(effect)->unknown_0x1c < 32)
            detached = true;
        Vec3 direction;
        fn_800C780C(effect, &direction);
        if (!detached)
        {
            Vec3 pos;
            fn_8014949C(&pos);
            fireParts(effect)->position.x = pos.x;
            fireParts(effect)->position.y = pos.y;
            fireParts(effect)->position.z = pos.z;
            if (fireParts(effect)->linkedEffect)
            {
                fireParts(fireParts(effect)->linkedEffect)->position.x = pos.x;
                fireParts(fireParts(effect)->linkedEffect)->position.y = pos.y;
                fireParts(fireParts(effect)->linkedEffect)->position.z = pos.z;
            }
        }

        part = fireParts(effect);
        Mtx34 base, mtx;
        fn_800C7940(effect, base);
        part++;
        for (s32 j = 1; j < effect->count; j++, part++)
        {
            if (part->unknown_0x40 != 0 || part->unknown_0x38 <= 32)
                continue;
            f32 radius = fn_800C7A44(effect, j, base, mtx);
            if (radius < 3.0f)
                continue;
            HitObj * hit = fn_80141364(&direction, true, flat, mtx[0][3], mtx[1][3], mtx[2][3], radius);
            if (hit && !fireCase(hit))
            {
                fn_800C77C4(effect, j);
                f32 scale = 1.0f;
                if (mp->flags & MARIO_FLAG_BG_MODE)
                    scale = 0.4f * scale;
                if (mp->miscFlags & 0x4000)
                    scale *= 0.1f;
                fn_8024E628(0, mtx[0][3], mtx[1][3], mtx[2][3], scale);
            }
            if (hit)
            {
                if (!detached)
                    mp->hitObjs2[1] = hit;
                break;
            }
            Vec3 pos = {mtx[0][3], mtx[1][3], mtx[2][3]};
            f32 distance;
            void * data = fn_80163634(&pos, &distance, radius);
            if (data)
                fn_80163928(data);
        }
    }
}

// NOT_DECOMPILED mot_fire

static inline void stopFireEffect()
{
    MarioWork * mp = marioGetPtr();
    if (mp->fireEffectIndex < 0)
        return;
    char * name = mp->fireEffectNames[mp->fireEffectIndex];
    if (name[0] == '\0')
        return;
    EffEntry * effect = effNameToPtr(name);
    if (effect)
        effSoftDelete(effect);
    mp->fireEffectIndex = -1;
}

static inline void stopFireSound()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motTempU[1] != 0xffffffff)
    {
        func_8023b38c(mp->motTempU[1], 1000);
        mp->motTempU[1] = 0xffffffff;
    }
}

void mot_fire_post(MarioWork * mp)
{
    if (mp->trigFlags & 1)
        return;
    mp->hitboxHeight = fn_801311A8();
    stopFireEffect();
    stopFireSound();
    mp->hitObjs2[1] = NULL;
    mp->miscFlags &= ~0x20;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
    mp->flags &= ~0x80;
    mp->miscFlags &= ~0x100000;
    if (mp->subMotionId < 30)
        fn_80151800();
}

// NOT_DECOMPILED fn_8014A074
// NOT_DECOMPILED fn_8014A104

f32 fn_8014A1C8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_FIRE)
        return 0.0f;
    if (mp->trigFlags & 1)
        return 0.0f;
    return mp->motTempF[4];
}

// NOT_DECOMPILED mot_talk
// NOT_DECOMPILED mot_29

void fn_8014AA24(Vec3 * direction, f32 speed);

void fn_8014AA24(Vec3 * direction, f32 speed)
{
    MarioWork * mp = marioGetPtr();
    if (!mp->suctionSpeed && !speed)
        return;

    if (mp->miscFlags & 0x400000)
    {
        if (mp->flags & 0x10000000)
            speed = 0.0f;
        else if (speed && mp->motionId != MOT_SPACE_SWIM)
            marioChgMotSub(MOT_SPACE_SWIM, 1);
    }
    if (speed)
    {
        if (!mp->suctionSpeed)
        {
            if (!(mp->miscFlags & 0x400000))
            {
                marioChgMotSub(MOT_SUCK_IN, 1);
                mp->flags |= 0x10000000;
            }
            else
                marioDropCatch();
        }
        if (PSVecMag(direction))
            PSVECNormalize(direction, &mp->suctionDir);
        else
            mp->suctionDir = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->suctionSpeed = speed / 60.0f;
    }
    else
    {
        mp->suctionSpeed = 0.0f;
        if (!(mp->miscFlags & 0x400000) && mp->motionId == MOT_SUCK_IN)
        {
            mp->flags &= ~0x10000000;
            if (mp->hitObjRide)
                marioChgMotSub(MOT_STAY, 1);
            else
            {
                marioSetFallPara();
                marioChgMotSub(MOT_FALL, 1);
            }
        }
    }
}

// NOT_DECOMPILED mot_28

void fn_8014AE84(MarioWork * mp)
{
    mp->dispFlags &= ~2;
    mp->miscFlags &= ~0x30000000;
    mp->miscFlags &= ~0x40000;
}

void mot_31(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        mp->flags |= 0x100;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        mp->flags |= 0x80;
        mp->miscFlags |= 0x10000000;
        mp->miscFlags |= MARIO_MISC_FLAG_SWIM;
        fn_80125BD0();
        mp->subMotionId = 0;
        mp->actionCommand.entry = NULL;
    }
    switch (mp->subMotionId)
    {
        case 0:
            mp->actionCommand.entry = acEntry(10);
            mp->subMotionId++;
            break;
        case 1:
            if (acReturnResults(mp->actionCommand.entry) >= 3)
            {
                acDelete(mp->actionCommand.entry);
                marioChgMotSub(MOT_STAY, 1);
            }
            break;
    }
}

void fn_8014AF7C(MarioWork * mp)
{
    mp->flags &= ~0x100;
    mp->miscFlags &= ~0x30000000;
    mp->flags &= ~0x80;
    fn_80125C2C();
}

// NOT_DECOMPILED mot_32

void mot_32_post(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
    {
        mp->flags &= ~0x80;
        mp->miscFlags &= ~0x30000000;
        AcEntry * entry = mp->actionCommand.entry;
        if (entry && (entry->flags & AC_FLAG_IN_USE))
            acDelete(entry);
    }
}

// NOT_DECOMPILED mot_33

void fn_8014B388(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
    {
        fn_80125C2C();
        mp->flags &= ~0x80;
        mp->miscFlags &= ~0x30000000;
        AcEntry * entry = mp->actionCommand.entry;
        if (entry && (entry->flags & AC_FLAG_IN_USE))
            acDelete(entry);
        if (mp->actionCommand.effect)
        {
            effSoftDelete(mp->actionCommand.effect);
            mp->actionCommand.effect = NULL;
        }
    }
}

// NOT_DECOMPILED mot_34
// NOT_DECOMPILED mot_34_post
}
