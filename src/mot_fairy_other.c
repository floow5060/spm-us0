#include <common.h>
#include <msl/math.h>
#include <spm/eff/eff_pansy_kirakira.h>
#include <spm/fairy.h>
#include <spm/item_data_ids.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/seqdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

void fn_8023AAE8(s32 player, s32 value);
s32 fn_8016CD1C();
void fn_8016D70C(MarioWork * mp);
s32 fn_8016D7E4();
s32 fn_8016D860();
void fn_8016D8A4();
s32 fn_8016CCC4(s32 itemId, s32 command);
void fn_8016CD00(MarioWork * mp);
void fn_8016CD7C(MarioWork * mp);
s32 fn_80147CBC();
bool fn_80150B78();
void fn_801556E0(s32 type, s32 level);
void fn_8023A9F4(s32 player, s32 volume, s32 msec);

s32 fn_8016CCC4(s32 itemId, s32 command)
{
    (void) itemId;
    (void) command;
    SPM_ASSERT_(433, 0, "なくなりました");
    return false;
}

void fn_8016CD00(MarioWork * mp)
{
    (void) mp;
    SPM_ASSERT_(438, 0, "なくなりました");
}

s32 fn_8016CD1C()
{
    MarioWork * mp = marioGetPtr();
    u16 motion = mp->motionId;
    if (motion != MOT_STAY && motion != MOT_WALK && motion != MOT_DASH &&
        motion != MOT_SWIM && motion != MOT_SPACE_SWIM)
        return false;
    marioChgMot(MOT_PICCOLO);
    return true;
}

static inline void piccoloDest(MarioWork * mp, Vec3 * start, Vec3 * dest,
                               const f32 & sine, const f32 & cosine)
{
    f32 distance;
    if (mp->character == PLAYER_BOWSER)
        distance = 0.6f * fn_80130D24();
    else
        distance = 0.4f * fn_80130D24();
    Vec3 pos, point;
    marioGravityDotProduct(&mp->position, &pos);
    point.x = pos.x + distance * sine;
    point.z = pos.z + distance * cosine;
    point.y = PSVECDotProduct(&mp->gravUnitUp, start);
    marioApplyGravity(&point, dest);
}

static inline void piccoloOffset(MarioWork * mp, FairyEntry * fairy, Vec3 * delta)
{
    PSVECSubtract(&fairy->position, &mp->position, delta);
    fairy->moveStart.x = PSVECDotProduct(&mp->gravUnitRight, delta);
    fairy->moveStart.y = PSVECDotProduct(&mp->gravUnitUp, delta);
    fairy->moveStart.z = PSVECDotProduct(&mp->gravUnitForward, delta);
}

static inline void followPlayer(MarioWork * mp, FairyEntry * fairy, Vec3 * delta)
{
    PSVECScale(&mp->gravUnitRight, delta, fairy->moveStart.x);
    PSVECAdd(&mp->position, delta, &fairy->position);
    PSVECScale(&mp->gravUnitUp, delta, fairy->moveStart.y);
    PSVECAdd(&fairy->position, delta, &fairy->position);
    PSVECScale(&mp->gravUnitForward, delta, fairy->moveStart.z);
    PSVECAdd(&fairy->position, delta, &fairy->position);
}

static inline void movePiccolo(FairyEntry * fairy, Vec3 * from, Vec3 * to, f32 t)
{
    fairy->position.x = from->x + t * (to->x - from->x);
    fairy->position.y = from->y + t * (to->y - from->y);
    fairy->position.z = from->z + t * (to->z - from->z);
}

void fn_8016CD7C(MarioWork * mp)
{
    Vec3 pos, delta, start, dest;
    f32 sine, cosine;

    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        if (mp->hitObjRide == NULL)
        {
            mp->flags |= 0x100;
            mp->flags &= ~0xf0000;
            mp->miscFlags &= ~1;
        }
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        marioChgPose("T_11");
        mp->subMotionId = 0;
        mp->motTempS[0] = 0;
        mp->motTempS[2] = -1;
        mp->motTime = 0.0f;
        mp->motTempS[3] = 0;
        mp->motTempS[4] = 0;
    }

    sincosf(fn_8014FB94(mp->dispDirectionTarget), &sine, &cosine);
    f32 distance = 0.4f * fn_80130D24();
    PSVECScale(&mp->gravUnitRight, &delta, -distance * sine);
    PSVECAdd(&mp->position, &delta, &pos);
    PSVECScale(&mp->gravUnitUp, &delta, 1.5f * marioGetHeight());
    PSVECAdd(&pos, &delta, &pos);
    PSVECScale(&mp->gravUnitForward, &delta, -distance * cosine);
    PSVECAdd(&pos, &delta, &start);
    sincosf(fn_8014FB94(mp->dispDirectionTarget), &sine, &cosine);
    piccoloDest(mp, &start, &dest, sine, cosine);

    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_PIKKYORO_A);
    switch (mp->subMotionId)
    {
        case 0:
            fairyEnterRunMode(fairy, 1);
            fairy->moveStart = fairy->position;
            fn_8023A9F4(0, 50, 500);
            fn_8023A9F4(1, 50, 500);
            mp->subMotionId++;
            break;
        case 1:
            mp->motTime += fn_801213F4();
            if (mp->motTime >= 10.0f)
            {
                fairy->position = start;
                mp->subMotionId++;
            }
            else
                movePiccolo(fairy, &fairy->moveStart, &start, mp->motTime / 10.0f);
            break;
        case 2:
            fairySetAnim(fairy, "A_1");
            fairy->position = start;
            mp->subMotionId++;
            break;
        case 3:
            fairy->position = start;
            if (fn_8011DFEC(fairy))
                mp->subMotionId = 10;
            break;
        case 10:
        {
            fairySetAnim(fairy, "A_2");
            fairy->moveStart = fairy->position;
            sincosf(fn_8014FB94(mp->dispDirectionTarget), &sine, &cosine);
            piccoloDest(mp, &fairy->moveStart, &fairy->moveDest, sine, cosine);
            mp->motTempS[0] = 1;
            mp->motTempF[1] = 0.0f;
            // Active characters range from Mario through Luigi.
            const char * sound;
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    mp->motTime = 290.0f;
                    sound = "SFX_F_PIKKYORON_MARIO1";
                    break;
                case PLAYER_PEACH:
                    mp->motTime = 290.0f;
                    sound = "SFX_F_PIKKYORON_PEACH1";
                    break;
                case PLAYER_BOWSER:
                    mp->motTime = 400.0f;
                    sound = "SFX_F_PIKKYORON_KUPPA1";
                    break;
                case PLAYER_LUIGI:
                    mp->motTime = 310.0f;
                    sound = "SFX_F_PIKKYORON_LUIGI1";
                    break;
            }
            if (seqGetSeq() == SEQ_GAME)
                mp->motTempS[2] = spsndSFXOn_3D(sound, &mp->position);
            mp->subMotionId++;
        }
        // fall through
        case 11:
        {
            s32 cancel = 0;
            if (fn_80147CBC())
                cancel = 2;
            else if (fn_80150B78() || mp->motTempS[3])
                cancel = 1;
            if (cancel > 0)
            {
                mp->motTempS[0] = 0;
                fairySetAnim(fairy, "A_3");
                spsndSFXOff(mp->motTempS[2]);
                mp->motTempS[2] = -1;
                mp->motTempS[4] = 1;
                mp->subMotionId = 30;
                piccoloOffset(mp, fairy, &delta);
                if (cancel == 2)
                    mp->trigFlags |= 0x800000;
                break;
            }
            mp->motTime -= fn_801213F4();
            if (mp->motTime > 0.0f && spsndSFX_chk(mp->motTempS[2]))
                break;
            piccoloOffset(mp, fairy, &delta);
            mp->motTempS[0] = 0;
            fairySetAnim(fairy, "A_3");
            mp->subMotionId = 20;
        }
        // fall through
        case 20:
            if (seqGetSeq() == SEQ_GAME)
            {
                effPansyKirakiraEntry(3);
                spsndSFXOn_3D("SFX_F_PIKKYORON_SHINE1", &mp->position);
            }
            mp->motTime = 60.0f;
            mp->subMotionId++;
            break;
        case 21:
            followPlayer(mp, fairy, &delta);
            mp->motTime -= fn_801213F4();
            if (mp->motTime > 0.0f)
                break;
            fn_801556E0(2, 8);
            fn_801556E0(8, 8);
            fn_801556E0(4, 8);
            fn_801556E0(16, 8);
            mp->subMotionId = 30;
            // fall through
        case 30:
            followPlayer(mp, fairy, &delta);
            if (!fn_8011DFEC(fairy))
                break;
            fairyEnterRunMode(fairy, 2);
            mp->flags &= ~0x100;
            if (mp->trigFlags & 0x100000)
            {
                mp->trigFlags &= ~0x100000;
                marioChgMot(MOT_CHAR_CHANGE);
                mp->flags |= 0x10000000;
            }
            else if (mp->trigFlags & 0x200000)
            {
                mp->trigFlags &= ~0x200000;
                marioChgMot(MOT_FAIRY_CHANGE);
                mp->flags |= 0x10000000;
            }
            else if (mp->trigFlags & 0x800000)
            {
                mp->trigFlags &= ~0x800000;
                marioChgMotCharAbility();
            }
            else
                marioChgMot(MOT_STAY);
            break;
    }

    if (mp->motTempS[0] > 0)
    {
        fairy->moveStart = start;
        fairy->moveDest = dest;
    }
    switch (mp->motTempS[0])
    {
        case 0:
            break;
        case 1:
            mp->motTempF[1] += fn_801213F4();
            if (mp->motTempF[1] >= 60.0f)
            {
                fairy->position = fairy->moveDest;
                mp->motTempS[0] = 2;
                mp->motTempF[1] = 60.0f;
            }
            else
                movePiccolo(fairy, &fairy->moveStart, &fairy->moveDest, mp->motTempF[1] / 60.0f);
            break;
        case 2:
            mp->motTempF[1] += fn_801213F4();
            if (mp->motTempF[1] >= 120.0f)
            {
                fairy->position = fairy->moveStart;
                mp->motTempS[0] = 1;
                mp->motTempF[1] = 0.0f;
            }
            else
                movePiccolo(fairy, &fairy->moveDest, &fairy->moveStart,
                            (mp->motTempF[1] - 60.0f) / 60.0f);
            break;
    }
}

void fn_8016D70C(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_PIKKYORO_A);
    mp->flags &= ~0x100;
    mp->trigFlags &= ~0x900000;
    if (fairy != NULL)
    {
        fairy->flag0 &= ~0x10;
        fairyEnterRunMode(fairy, 2);
    }
    if ((u32) mp->motTempS[2] != 0xffffffff)
    {
        spsndSFXOff(mp->motTempS[2]);
        mp->motTempS[2] = -1;
    }
    fn_8023AAE8(0, 250);
    fn_8023AAE8(1, 250);
    if ((mp->trigFlags & 0x200000) && mp->motionId != MOT_FAIRY_CHANGE)
    {
        mp->trigFlags &= ~0x200000;
        marioChgMotSub(MOT_FAIRY_CHANGE, 0);
        mp->flags |= 0x10000000;
    }
}

s32 fn_8016D7E4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_PICCOLO)
        return 0;
    if (mp->subMotionId < 10)
        return 1;
    if (mp->subMotionId < 20)
        return 2;
    if (mp->subMotionId < 30)
        return 3;
    return mp->motTempS[4] ? 5 : 4;
}

s32 fn_8016D860()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_PICCOLO)
        return false;
    return mp->subMotionId == 11;
}

void fn_8016D8A4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_PICCOLO)
        mp->motTempS[3] = 1;
}

}
