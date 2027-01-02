/*
    Luigi's Super Jump, ceiling impact and descent.
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evt_cam.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mario_sbr.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/mot_jump.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

void fn_80172CB4();
void fn_801712D8(BOOL enable);

typedef struct
{
    u32 flags;
    s16 charge;
    s16 jumpLevel;
    u8 unknown_0x8[0x10 - 0x8];
    f32 unknown_0x10;
    u8 unknown_0x14[4];
    s32 driftChanges;
    f32 drift;
    s32 holdFrames;
    s32 sfxIds[2];
} JabaraWork;
SIZE_ASSERT(JabaraWork, 0x2c)

#define getJabaraWork() ((JabaraWork *) marioGetPtr()->motTempPtr[3])

static inline void restoreJabaraDisplay()
{
    MarioWork * mp = marioGetPtr();
    mp->pivotPoint = (Vec3) {0};
    mp->modelTranslation = (Vec3) {0};
    mp->axisRotation = (Vec3) {0};
    mp->hitboxWidth = marioGetHitboxWidth();
    mp->hitboxHeight = fn_801311A8();
    marioAdjustMoveDir();
    mp->dispFlags &= ~4;
    mp->dispFlags &= ~0x100;
}

s32 fn_8017123C();
bool fn_80172C60();

s32 fn_8017123C()
{
    s32 state = 5;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_JABARA)
        state = 0;
    else if (mp->subMotionId == 20)
        state = 1;
    else if (mp->subMotionId >= 40 && mp->subMotionId <= 43)
        state = 2;
    else if (mp->subMotionId >= 50 && mp->subMotionId <= 52)
        state = 3;
    else if (mp->subMotionId >= 30 && mp->subMotionId <= 31)
        state = 4;
    return state;
}

void fn_801712D8(BOOL enable)
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_JABARA && !(mp->trigFlags & 1) && getJabaraWork() != NULL)
    {
        if (enable)
            getJabaraWork()->flags |= 4;
        else
            getJabaraWork()->flags &= ~4;
    }
}

void fn_80171360(MarioWork * mp);
void fn_80172E5C(MarioWork * mp);
void fn_80176200(MarioWork * mp);
void fn_801261AC();
void fn_801261C0();
void fn_80132B40();
s32 fn_801213BC(HitObj * hit);
s32 fn_801262A0();
f32 fn_80136524(s32 * result, f32 * distance);
HitObj * fn_80136EEC(Vec3 * pos, f32 * distance, f32 * height, f32 speed);
bool fn_80150D0C();
bool fn_8015153C();
void fn_801418D0();
EffEntry * fn_8024D1A8(s32 type);
void fn_8024D2B4(EffEntry * entry);
bool fn_801508B0();
void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir);
f32 fn_80135CB0();
void fn_80141A14();
void fn_8014F7C4();
HitObj * fn_80135730(Vec3 * pos, f32 speed);
BOOL fn_80151534();
void fn_801CF924();
bool fn_8012623C();
HitObj * fn_80135780(Vec3 * pos, f32 speed, f32 offsetY);
bool fn_80150B28();
bool fn_80150AB0();
void fn_80142200();
void fn_80151800();

static EVT_BEGIN(jabaraShake)
    USER_FUNC(evt_cam_shake, 5, FLOAT(0.0f), FLOAT(1.5f), FLOAT(0.0f), 300, 0)
    RETURN()
EVT_END()

static inline void restoreJabaraCamera(MarioWork * mp)
{
    if (getJabaraWork() == NULL || !(getJabaraWork()->flags & 4))
        camGetPtr(mp->camId)->flag &= ~0x400;
}

static inline void releaseJabaraWork()
{
    if (getJabaraWork() != NULL)
    {
        MarioWork * player = marioGetPtr();
        __memFree(HEAP_MAP, player->motTempPtr[3]);
        marioGetPtr()->motTempPtr[3] = NULL;
    }
}

static inline void stopJumpSound()
{
    spsndSFXOff(getJabaraWork()->sfxIds[0]);
    getJabaraWork()->sfxIds[0] = -1;
}

static inline void stopJumpVoice()
{
    if ((u32) getJabaraWork()->sfxIds[1] != 0xffffffff)
    {
        spsndSFXOff(getJabaraWork()->sfxIds[1]);
        getJabaraWork()->sfxIds[1] = -1;
    }
}

static inline void removeJumpEffects()
{
    EffEntry * effect = effNameToPtr("luijaba");
    if (effect != NULL)
        effSoftDelete(effect);
    effect = effNameToPtr("luijaba2");
    if (effect != NULL)
        effSoftDelete(effect);
}

static inline void cancelJabara(MarioWork * mp)
{
    mp->flags &= ~0x80;
    mp->flags &= ~0x400;
    marioPaperOff();
    fn_80172CB4();
}

static inline bool jabaraBlock(const char * name)
{
    if (strcmp(name, "MOBJ_r_block") == 0)
        return true;
    if (strcmp(name, "MOBJ_tik_r_block") == 0)
        return true;
    if (strcmp(name, "MOBJ_damar_block") == 0)
        return true;
    if (strcmp(name, "MOBJ_zyu_sui_a") == 0)
        return true;
    if (strcmp(name, "MOBJ_zyu_sui_b") == 0)
        return true;
    return false;
}

static inline void landJabara(HitObj * floor, Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    mp->airTimer = 0.0f;
    mp->jumpPeakAirTime = 0.0f;
    mp->hitObjRide = floor;
    mp->hitObjJumpFrom = NULL;
    mp->position.x = pos->x;
    mp->position.y = pos->y;
    mp->position.z = pos->z;
    mp->flags &= ~0xf0000;
    fn_80172CB4();
}

static inline void fallFromJabara(MarioWork * mp)
{
    mp->subMotionId = 61;
    mp->hitObjJumpFrom = mp->hitObjRide;
    mp->hitObjRide = NULL;
    mp->xzSpeed = 0.0f;
    mp->flags &= ~0x400;
}

static inline void updateDrift(f32 drift, bool & changed)
{
    if (drift != getJabaraWork()->drift)
    {
        getJabaraWork()->driftChanges++;
        changed = true;
    }
    getJabaraWork()->drift = drift;
}

void fn_80171360(MarioWork * mp)
{
    Vec3 landingPos, offset;
    bool changed;
    HitObj * floor;
    s32 i, result;
    f32 distance;

    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        for (i = 0; i < 7; i++)
            mp->motTempS[i] = 0;
        if (mp->dispFlags & 0x1000000)
            fn_80176200(mp);
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            mp->flags |= 0x100;
        mp->subMotionId = 0;
        marioGetPtr()->motTempPtr[3] = __memAlloc(HEAP_MAP, sizeof(JabaraWork));
        memset(getJabaraWork(), 0, sizeof(JabaraWork));
        getJabaraWork()->sfxIds[0] = -1;
        getJabaraWork()->sfxIds[1] = -1;
        mp->miscFlags &= ~0x800;
    }
    fn_80130B98();
    if (mp->subMotionId < 20 && mp->dispDirectionCurrent != mp->dispDirectionTarget)
    {
        f32 change = (mp->dispDirectionTarget - mp->dispDirectionCurrent) * 0.125f * fn_801213F4();
        if (fabsf(change) < 1.0f)
        {
            mp->dispDirectionCurrent = mp->dispDirectionTarget;
            if (mp->dispFlags & MARIO_DISP_FLAG_PAPER)
                fn_801261AC();
        }
        else
            mp->dispDirectionCurrent += change;
    }
    if (mp->subMotionId < 20 && marioEndMotIfJump())
        return;

    switch (mp->subMotionId)
    {
        case 0:
            mp->dispFlags |= 0x100;
            getJabaraWork()->charge = 1;
            getJabaraWork()->jumpLevel = 0;
            mp->airTimer = 0.0f;
            mp->jumpPeakAirTime = 0.0f;
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
            mp->subMotionId = 10;
            if (mp->trigFlags & 0x40)
            {
                marioChgPose("S_2");
                mp->trigFlags &= ~0x40;
            }
            else
                marioChgPose("T_8");
            marioPaperOn("p_jyabara");
            marioChgPaper2("PM_J_1B");
            if (mp->dispDirectionCurrent != mp->dispDirectionTarget)
                fn_801261C0();
            mp->lastJumpStartEndPos.x = mp->position.x;
            mp->lastJumpStartEndPos.y = mp->position.y;
            mp->lastJumpStartEndPos.z = mp->position.z;
            fn_80132B40();
            if (mp->motionId != MOT_JABARA)
            {
                mp->subMotionId = 100;
                break;
            }
            if (mp->hitObjRide && fn_801213BC(mp->hitObjRide) == 2)
                marioChgMot(MOT_BOTTOMLESS);
            break;

        case 10:
            if (mp->motionId != MOT_JABARA)
            {
                mp->subMotionId = 100;
                break;
            }
            spsndSFXOn_3D("SFX_P_LUIGI_SUPERJUMP_SET1", &mp->position);
            mp->hitboxHeight = 0.9f * fn_801311A8();
            mp->subMotionId = 11;
            mp->motTime = 20.0f;
            // fall through
        case 11:
            if (fn_801262A0() >= 8)
            {
                mp->subMotionId = 12;
                if (!(getJabaraWork()->flags & 0x10000))
                    getJabaraWork()->flags |= 0x10000;
            }
            // fall through
        case 12:
        {
            fn_80136524(&result, &distance);
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
            {
                mp->motTime = 20.0f;
                getJabaraWork()->charge++;
                if (getJabaraWork()->charge >= 20)
                    getJabaraWork()->charge = 20;
            }
            if (getJabaraWork()->charge == 3)
            {
                if (!(getJabaraWork()->flags & 0x40000))
                {
                    getJabaraWork()->flags |= 0x40000;
                    spsndSFXOn_3D("SFX_P_LUIGI_SUPERJUMP_SET3", &mp->position);
                }
                marioChgPaper2("PM_J_3B");
                getJabaraWork()->jumpLevel = 3;
                mp->hitboxHeight = 0.4f * fn_801311A8();
            }
            else if (getJabaraWork()->charge == 2)
            {
                if (!(getJabaraWork()->flags & 0x20000))
                {
                    getJabaraWork()->flags |= 0x20000;
                    spsndSFXOn_3D("SFX_P_LUIGI_SUPERJUMP_SET2", &mp->position);
                }
                marioChgPaper2("PM_J_2B");
                getJabaraWork()->jumpLevel = 2;
                mp->hitboxHeight = 0.65f * fn_801311A8();
            }
            if (mp->unknown_0x134.y && !(mp->flags & 0x30000))
            {
                mp->position.y += mp->unknown_0x134.y;
                mp->unknown_0x134.y = 0.0f;
            }
            fn_80132B40();
            if (mp->motionId != MOT_JABARA)
            {
                mp->subMotionId = 100;
                return;
            }
            if (mp->hitObjRide && fn_801213BC(mp->hitObjRide) == 2)
            {
                marioChgMot(MOT_BOTTOMLESS);
                return;
            }
            bool release = false;
            Vec3 pos;
            pos.x = mp->position.x;
            pos.y = mp->position.y;
            pos.z = mp->position.z;
            f32 reach = (mp->miscFlags & 0x4000) ? 5.0f : 25.0f;
            // Test headroom before the jump starts, while vertical speed is zero.
            f32 speedY = 0.0f;
            f32 height;
            if (fn_80136EEC(&pos, &reach, &height, speedY))
            {
                if (!fn_80150D0C())
                {
                    getJabaraWork()->holdFrames++;
                    if (getJabaraWork()->holdFrames > sysMsec2Frame(5000))
                        release = true;
                    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                        release = true;
                }
                if (!release)
                    break;
            }
            if (!release && fn_8015153C())
                break;

            marioChgPose("J_1B");
            marioChgPaper("PM_J_1C");
            stopJumpSound();
            if (getJabaraWork()->jumpLevel == 3)
                getJabaraWork()->sfxIds[0] = spsndSFXOn_3D("SFX_P_LUIGI_SUPERJUMP1", &mp->position);
            else
                motJumpPlaySfx();
            if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
                getJabaraWork()->sfxIds[1] = spsndSFXOn_3D("SFX_P_V_LUIGI_SJUMP1", &mp->position);
            if (mp->statusFlags & 8)
                getJabaraWork()->jumpLevel = 0;

            f32 speed, accel, param3, param4;
            if (getJabaraWork()->jumpLevel == 3)
            {
                speed = 10.45f;
                accel = 0.278f;
                param3 = -0.031f;
                param4 = 0.0f;
            }
            else if (getJabaraWork()->jumpLevel == 2)
            {
                speed = 8.0f;
                accel = -0.84f;
                param3 = 0.08f;
                param4 = -0.015f;
            }
            else
            {
                speed = 4.3f;
                accel = -0.84f;
                param3 = 0.08f;
                param4 = -0.015f;
            }
            if (mp->flags & MARIO_FLAG_BG_MODE)
                fn_80142AD4(&speed, &accel, &param3, &param4);
            marioSetJumpParaDirect(speed, accel, param3, param4);
            if (getJabaraWork()->jumpLevel == 3)
                fn_801418D0();
            mp->lastJumpStartEndPos.x = mp->position.x;
            mp->lastJumpStartEndPos.y = mp->position.y;
            mp->lastJumpStartEndPos.z = mp->position.z;
            mp->hitObjJumpFrom = mp->hitObjRide;
            clear_hitobj_ride();
            mp->motTempF[1] = mp->dispDirectionCurrent = mp->dispDirectionTarget;
            mp->hitboxHeight = fn_801311A8();
            fn_801261AC();
            if (mp->miscFlags & 0x800000)
                fn_801302E8(3, 11);
            mp->flags &= ~0x100;
            camGetPtr(mp->camId)->flag |= 0x400;

            if (getJabaraWork()->jumpLevel == 3)
            {
                EffEntry * effect = fn_8024D1A8(0);
                fn_8024D2B4(effect);
                effSetName(effect, "luijaba");
                effect = fn_8024D1A8(0);
                fn_8024D2B4(effect);
                effSetName(effect, "luijaba2");
            }
            mp->subMotionId = 20;
            break;
        }

        // Ascend until the jump peaks or Luigi hits a ceiling.
        case 20:
        {
            fn_80143A04(&mp->jumpFallPara);
            if ((!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & MARIO_FLAG_MOVE_POS))
                fn_80148134(mp, fn_801508B0() ? 2 : 1, true);
            f32 ceiling;
            if (getJabaraWork()->jumpLevel == 3)
                ceiling = fn_80136524(&result, &distance);
            else
                ceiling = fn_80135CB0();
            if (mp->hitObjHead == NULL)
            {
                PSVECScale(&mp->gravUnitUp, &offset, mp->jumpFallPara.speedY);
                PSVECAdd(&mp->position, &offset, &mp->position);
                fn_801329FC();
                if (mp->unknown_0x208 && (hitGetAttr(mp->unknown_0x208) & 0x100000))
                    fn_80141A14();
                if (mp->jumpFallPara.jumpFallPhase >= mp->jumpFallPara.maxJumpFallPhase)
                {
                    removeJumpEffects();
                    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                    {
                        cancelJabara(mp);
                        return;
                    }
                    mp->subMotionId = 30;
                    fn_8014F7C4();
                }
                break;
            }
            if (mp->motionId != MOT_JABARA)
                return;
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
            stopJumpSound();
            stopJumpVoice();
            removeJumpEffects();
            f32 startHeight = PSVECDotProduct(&mp->gravUnitUp, &mp->lastJumpStartEndPos);
            if (ceiling < startHeight)
            {
                marioPaperOff();
                floor = mp->hitObjRide;
                offset.x = PSVECDotProduct(&mp->gravUnitRight, &mp->position);
                offset.z = PSVECDotProduct(&mp->gravUnitForward, &mp->position);
                offset.y = startHeight;
                Vec3 pos;
                marioApplyGravity(&offset, &pos);
                landJabara(floor, &pos);
                return;
            }
            PSVECScale(&mp->gravUnitUp, &offset, ceiling - PSVECDotProduct(&mp->gravUnitUp, &mp->position));
            PSVECAdd(&mp->position, &offset, &mp->position);
            if (getJabaraWork()->jumpLevel <= 2)
            {
                if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                {
                    cancelJabara(mp);
                    return;
                }
                mp->subMotionId = 30;
                break;
            }
            mp->subMotionId = 30;
            for (i = 0; i < mp->numHitObjHeadArray; i++)
            {
                if (mp->hitObjHeadArray[i] == NULL)
                    continue;
                if (!(hitGetAttr(mp->hitObjHeadArray[i]) & 0x80000000))
                {
                    mp->subMotionId = 40;
                    break;
                }
                if (!jabaraBlock(mobjGetModelName(mp->hitObjHeadArray[i]->owner.mobj)))
                {
                    mp->subMotionId = 40;
                    break;
                }
            }
            break;
        }

        case 30:
            marioChgPose("J_1C");
            marioChgPaper("PM_J_1D");
            marioSetFallPara();
            mp->subMotionId = 31;
            // fall through
        case 31:
        {
            fn_801437E8(&mp->jumpFallPara);
            f32 speed = mp->jumpFallPara.speedY;
            if ((!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & MARIO_FLAG_MOVE_POS))
                fn_80148134(mp, fn_801508B0() ? 2 : 1, true);
            f32 start = PSVECDotProduct(&mp->gravUnitUp, &mp->lastJumpStartEndPos);
            if (PSVECDotProduct(&mp->gravUnitUp, &mp->position) <= start)
                restoreJabaraCamera(mp);
            floor = fn_80135730(&landingPos, speed);
            if (floor == NULL)
            {
                PSVECScale(&mp->gravUnitUp, &offset, mp->jumpFallPara.speedY);
                PSVECAdd(&mp->position, &offset, &mp->position);
                break;
            }
            if (fn_80151534())
                getJabaraWork()->flags |= 2;
            marioPaperOff();
            landJabara(floor, &landingPos);
            return;
        }
    }

    // The impact can begin in the same frame as the ceiling collision.
    switch (mp->subMotionId)
    {
        // Flatten against the ceiling, then drift back down.
        case 40:
            spsndSFXOn_3D("SFX_P_LUIGI_GEKITOTU1", &mp->position);
            spsndSFXOn_3D("SFX_P_V_LUIGI_DAMEGE3", &mp->position);
            evtEntryType(jabaraShake, 0, 0, 0);
            fn_801CF924();
            marioClearJumpPara(&mp->jumpFallPara);
            marioChgPose("J_1B");
            marioChgPaper("PM_J_1F");
            mp->motTempByte[27] = 1;
            mp->poseTime = 1;
            mp->modelTranslation = (Vec3) {0};
            mp->motTime = 50.0f;
            mp->subMotionId = 41;
            break;

        case 41:
            animPoseSetLocalTime(mp->animPoseIds[fn_80125BBC()], mp->motTempByte[27]);
            mp->motTempByte[27]++;
            if (mp->motTempByte[27] <= 8)
            {
                PSVECScale(&mp->gravUnitUp, &offset, -1.0f);
                PSVECAdd(&mp->modelTranslation, &offset, &mp->modelTranslation);
            }
            if (mp->motTempByte[27] >= 8)
            {
                mp->motTempByte[27] = 8;
                mp->hitboxHeight = 4.0f;
            }
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
                mp->subMotionId = 42;
            break;

        case 42:
            PSVECScale(&mp->gravUnitUp, &offset, 2.0f);
            PSVECAdd(&mp->modelTranslation, &offset, &mp->modelTranslation);
            if (fabsf(PSVECDotProduct(&mp->gravUnitUp, &mp->modelTranslation)) <= 2.0f)
                mp->modelTranslation = (Vec3) {0};
            animPoseSetLocalTime(mp->animPoseIds[fn_80125BBC()], mp->motTempByte[27]);
            if (++mp->motTempByte[27] >= 16)
            {
                mp->motTempByte[27] = 16;
                if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                {
                    cancelJabara(mp);
                    return;
                }
                marioChgPaper("PM_J_1G");
                fn_801261C0();
                if (mp->dispDirectionTarget >= 90.0f && mp->dispDirectionTarget <= 270.0f)
                    mp->axisRotation = (Vec3) {0.0f, -3.0f, 0.0f};
                else
                    mp->axisRotation = (Vec3) {0.0f, 3.0f, 0.0f};
                mp->motTime = 24.0f;
                mp->subMotionId = 43;
            }
            break;

        case 43:
            if (!fn_8012623C())
                break;
            marioChgPose("S_1");
            marioChgPaper("PM_J_1H");
            fn_801261C0();
            mp->subMotionId = 50;
            mp->motTempByte[27] = 0;
            getJabaraWork()->unknown_0x10 = 0.0f;
            mp->axisRotation = (Vec3) {3.0f, 0.0f, 0.0f};
            // fall through
        case 50:
        {
            animPoseSetLocalTime(mp->animPoseIds[fn_80125BBC()], mp->motTempByte[27]);
            f32 drift;
            changed = false;
            if (mp->motTempByte[27] >= 35 && mp->motTempByte[27] <= 98)
            {
                drift = mp->dispDirectionTarget == 180.0f ? 0.6f : -0.6f;
                updateDrift(drift, changed);
            }
            else
            {
                drift = mp->dispDirectionTarget == 180.0f ? -0.6f : 0.6f;
                updateDrift(drift, changed);
            }
            if (changed)
                spsndSFXOn_3D("SFX_P_LUIGI_HIRAHIRA1", &mp->position);
            PSVECScale(&mp->gravUnitRight, &offset, drift * cosf(PI * mp->unknown_0x170 / 180.0f));
            PSVECAdd(&mp->modelTranslation, &offset, &mp->modelTranslation);
            PSVECScale(&mp->gravUnitForward, &offset, drift * sinf(PI * mp->unknown_0x170 / 180.0f));
            PSVECAdd(&mp->modelTranslation, &offset, &mp->modelTranslation);
            if ((!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & MARIO_FLAG_MOVE_POS))
                fn_80148134(mp, 1, true);

            // US0 evaluates the vertical projection even at this fixed angle.
            f32 vertical = sinf(PI / 2.0f);
            f32 speed = -1.0f * vertical * fn_801213F4();
            f32 height = PSVECDotProduct(&mp->gravUnitUp, &mp->modelTranslation);
            floor = fn_80135780(&landingPos, speed, height);
            if (floor == NULL)
            {
                PSVECScale(&mp->gravUnitUp, &offset, speed);
                PSVECAdd(&mp->position, &offset, &mp->position);
                f32 start = PSVECDotProduct(&mp->gravUnitUp, &mp->lastJumpStartEndPos);
                if (PSVECDotProduct(&mp->gravUnitUp, &mp->position) <= start)
                    restoreJabaraCamera(mp);
                if (++mp->motTempByte[27] > 120)
                    mp->motTempByte[27] = 0;
                if (fn_80150B28())
                {
                    stopJumpSound();
                    cancelJabara(mp);
                    return;
                }
                if (fn_80150AB0())
                {
                    stopJumpSound();
                    mp->axisRotation = (Vec3) {0};
                    fallFromJabara(mp);
                    restoreJabaraDisplay();
                    releaseJabaraWork();
                    marioPaperOff();
                    fn_80142200();
                    mp->xzSpeed = 0.0f;
                    return;
                }
            }
            else
            {
                stopJumpSound();
                mp->hitObjRide = floor;
                mp->hitObjJumpFrom = NULL;
                mp->position.x = landingPos.x;
                mp->position.y = landingPos.y;
                mp->position.z = landingPos.z;
                mp->subMotionId = 52;
                mp->motTempByte[27] = 0;
                mp->motTime = 20.0f;
                mp->xzSpeed = 0.0f;
                mp->xzSpeedFactor = 0.0f;
                if (hitGetAttr(floor) & 0x2000)
                {
                    mp->axisRotation = (Vec3) {0};
                    mp->subMotionId = 61;
                    mp->flags &= ~0x400;
                    restoreJabaraDisplay();
                    releaseJabaraWork();
                    marioPaperOff();
                    mp->xzSpeed = 0.0f;
                    marioChgMot(MOT_STAY);
                }
            }
            break;
        }

        case 52:
            animPoseSetLocalTime(mp->animPoseIds[fn_80125BBC()], mp->motTempByte[27]);
            mp->hitObjRide = fn_80135730(&landingPos, 10.0f * fn_801213F4());
            if (mp->hitObjRide)
            {
                mp->position.x = landingPos.x;
                mp->position.y = landingPos.y;
                mp->position.z = landingPos.z;
            }
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
                mp->subMotionId = 60;
            break;
    }

    switch (mp->subMotionId)
    {
        case 60:
            mp->axisRotation = (Vec3) {0};
            fallFromJabara(mp);
            restoreJabaraDisplay();
            releaseJabaraWork();
            marioPaperOff();
            fn_80142200();
            mp->xzSpeed = 0.0f;
            break;
    }
}

bool fn_80172C60()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_JABARA)
        return false;
    if (mp->subMotionId >= 40 && mp->subMotionId < 50)
        return true;
    return false;
}

void fn_80172CB4()
{
    MarioWork * mp = marioGetPtr();
    bool jabara = false;
    restoreJabaraDisplay();
    if (getJabaraWork() != NULL && (getJabaraWork()->flags & 2) &&
        mp->hitObjRide != NULL && !(hitGetAttr(mp->hitObjRide) & 0x2006))
        jabara = true;

    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
        marioChgMot(MOT_SPACE_SWIM);
    else if (jabara)
        marioChgMot(MOT_JABARA);
    else if (mp->xzSpeedFactor <= 0.0f)
        marioChgMotSub(MOT_STAY, 0);
    else
        marioChgMotSub(MOT_WALK, 0);

    releaseJabaraWork();
}

void fn_80172E5C(MarioWork * mp)
{
    mp->trigFlags &= ~0x40;
    if (mp->trigFlags & 1)
        return;

    mp->flags &= ~0x80;
    mp->flags &= ~0x400;
    mp->flags &= ~0x100;
    restoreJabaraCamera(mp);
    if (mp->dispFlags & MARIO_DISP_FLAG_PAPER)
        marioPaperOff();
    restoreJabaraDisplay();
    if (mp->subMotionId < 20)
        fn_80151800();
    if (getJabaraWork() != NULL)
    {
        if ((u32) getJabaraWork()->sfxIds[0] != 0xffffffff)
            stopJumpSound();
        stopJumpVoice();
        MarioWork * player = marioGetPtr();
        __memFree(HEAP_MAP, player->motTempPtr[3]);
        marioGetPtr()->motTempPtr[3] = NULL;
    }
    removeJumpEffects();
    switch (mp->motionId)
    {
        case MOT_JUMP:
        case MOT_JUMP_EVT:
        case MOT_SPRING:
        case MOT_FALL:
        case MOT_11:
            return;
        default:
            marioClearJumpPara(&mp->jumpFallPara);
            break;
    }
}

}
