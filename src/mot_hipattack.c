#include <common.h>
#include <spm/evtmgr.h>
#include <spm/fairy.h>
#include <spm/mario_hit.h>
#include <spm/mario_sbr.h>
#include <spm/mot_jump.h>
#include <spm/item_data_ids.h>
#include <spm/mario_motion.h>
#include <spm/spmario_snd.h>
#include <spm/mot_fairy_mario.h>
#include <spm/system.h>

extern "C" {

HitObj * fn_80135730(Vec3 * pos, f32 speed);
s32 fn_8012A79C(s32 id);
void fn_8015FDA8(f32 y);
s32 fn_8016FB08(s32 itemId, u32 arg);
bool fn_8016FBD4();
s32 fn_80170F68(bool checkOnly);
void fn_801710D0(MarioWork * mp);
s32 fn_801711F0();

// Both US0 callers pass 224 and 0x400. The routine checks the motion state only.
s32 fn_8016FB08(s32 itemId, u32 arg)
{
    (void) itemId;
    (void) arg;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_JUMP && mp->motionId != MOT_FALL && mp->motionId != MOT_SWIM &&
        mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->flags & 0x100000)
        return false;
    if (mp->motionId == MOT_JUMP || mp->motionId == MOT_FALL ||
        (mp->motionId <= MOT_DASH && (mp->flags & 0x30000)))
    {
        if (!(mp->flags & 0x80000))
            return false;
        if (mp->airTimer < 10.0f)
            return false;
    }
    marioChgMot(MOT_THUDLEY_AIR);
    return true;
}

bool fn_8016FBD4()
{
    return marioGetPtr()->motionId == MOT_THUDLEY_LAND;
}

void fn_8016FC04(MarioWork * mp);
void fn_801730C4();
bool fn_801508B0();
bool fn_80150B00();
bool fn_80150B28();
void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir);
f32 fn_80135CB0();
void fn_801CF904();
extern EvtScriptCode lbl_803E87F0[];
extern EvtScriptCode lbl_803E8858[];

static inline void stopHipDropSounds()
{
    MarioWork * player = marioGetPtr();
    if ((u32) player->sfxIds[2] != 0xffffffff)
    {
        spsndSFXOff(player->sfxIds[2]);
        player->sfxIds[2] = -1;
    }
    if ((u32) player->sfxIds[3] != 0xffffffff)
    {
        spsndSFXOff(player->sfxIds[3]);
        player->sfxIds[3] = -1;
    }
}

static inline void startHipDrop()
{
    MarioWork * mp = marioGetPtr();
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->flags |= 0x80;
    mp->miscFlags |= 0x20000000;
    marioAdjustMoveDir();
    bool left = mp->dispDirectionTarget >= 90.0f && mp->dispDirectionTarget <= 270.0f;
    mp->directionWorld = fn_8014FA28(left ? 180.0f : 0.0f);
    mp->directionView = mp->directionWorld;
}

static inline void playRollSound()
{
    MarioWork * mp = marioGetPtr();
    if ((u32) mp->sfxIds[2] == 0xffffffff)
    {
        const char * sound;
        switch (mp->character)
        {
            case PLAYER_MARIO: sound = "SFX_P_MARIO_HIPDROP_ROLL1"; break;
            case PLAYER_PEACH: sound = "SFX_P_PEACH_HIPDROP_ROLL1"; break;
            case PLAYER_BOWSER: sound = "SFX_P_KOOPA_HIPDROP_ROLL1"; break;
            case PLAYER_LUIGI: sound = "SFX_P_LUIGI_HIPDROP_ROLL1"; break;
        }
        mp->sfxIds[2] = spsndSFXOn_3D(sound, &mp->position);
    }
}

static inline void hipDropPivot(MarioWork * mp, Vec3 * offset)
{
    f32 height;
    if (mp->character == PLAYER_BOWSER)
        height = 22.0f * marioGetScale() / 2.0f;
    else
        height = 14.0f * marioGetScale() / 2.0f;
    PSVECScale(&mp->gravUnitUp, offset, height * mp->scale.y);
}

// While rolling, the jump curve moves only the model offset.
static inline void advanceRoll(MarioWork * mp, MarioJumpFallPara * jump, Vec3 * delta)
{
    f32 previous = jump->jumpFallYDifference;
    jump->jumpFallPhase += fn_801213F4();
    f32 phase = jump->jumpFallPhase;
    jump->jumpFallYDifference = jump->initJumpSpeed * phase +
        0.5f * ((1.0f + phase) * (jump->jumpAccel * phase));
    jump->speedY = jump->jumpFallYDifference - previous;
    if (mp->hitObjHead == NULL)
    {
        PSVECScale(&mp->gravUnitUp, delta, jump->speedY);
        PSVECAdd(&mp->unknown_0x98, delta, &mp->unknown_0x98);
    }
}

static inline void finishHipDrop()
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        marioClearJumpPara(&mp->jumpFallPara);
        marioChgMot(MOT_SPACE_SWIM);
    }
    else
    {
        marioChgMotSub(MOT_STAY, 0);
        fn_801710D0(mp);
    }
}

void fn_8016FC04(MarioWork * mp)
{
    MarioJumpFallPara * jump = &mp->jumpFallPara;
    Vec3 pos, delta;
    f32 out1, out2;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        startHipDrop();
        MarioWork * player = marioGetPtr();
        player->sfxIds[2] = -1;
        player->sfxIds[3] = -1;
        if (mp->prevMotionId == MOT_SPACE_SWIM)
        {
            // Probe for a floor only if the player is not already standing on one.
            if (mp->hitObjRide != NULL)
                mp->subMotionId = 40;
            else if (fn_80170F68(true))
                mp->subMotionId = 40;
            else
                mp->subMotionId = 10;
        }
        else if (mp->prevMotionId == MOT_SWIM)
            mp->subMotionId = 10;
        else if (mp->hitObjRide != NULL || mp->ridePart != NULL)
            mp->subMotionId = 0;
        else
            mp->subMotionId = 10;
    }

    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_HIPATTACK);
    switch (mp->subMotionId)
    {
        case 0:
            mp->flags &= ~0x80;
            fn_801730C4();
            marioChgPose("J_1B");
            motJumpPlaySfx();
            mp->subMotionId++;
            // fall through
        case 1:
            if ((!marioKeyOffChk() || !marioCtrlOffChk()) && !(mp->flags & MARIO_FLAG_MOVE_POS))
                fn_80148134(mp, fn_801508B0() ? 2 : 1, true);
            fn_80143A04(jump);
            mp->airTimer += fn_801213F4();
            fn_80135CB0();
            if (jump->jumpFallPhase >= jump->maxJumpFallPhase ||
                jump->jumpFallYDifference >= 75.0f || mp->hitObjHead != NULL)
            {
                PSVECScale(&mp->gravUnitUp, &delta, jump->speedY);
                PSVECAdd(&mp->position, &delta, &mp->position);
                mp->flags |= 0x80;
                mp->miscFlags &= ~1;
                mp->subMotionId = 10;
                mp->flags &= ~0xf0000;
                mp->flags |= 0x20000;
            }
            else
            {
                PSVECScale(&mp->gravUnitUp, &delta, jump->speedY);
                PSVECAdd(&mp->position, &delta, &mp->position);
            }
            break;
        case 10:
        {
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
            f32 speed = 5.2f * mp->scale.y;
            f32 accel = -0.42f * mp->scale.y;
            if (mp->flags & MARIO_FLAG_BG_MODE)
            {
                speed = 0.4f * speed;
                accel = 0.4f * accel;
            }
            marioSetJumpParaDirect(speed, accel, 0.0f, 0.0f);
            if (!(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
            {
                f32 height = -2.0f * marioGetScale() / 2.0f;
                PSVECScale(&mp->gravUnitUp, &delta, height * mp->scale.y);
                PSVECAdd(&mp->position, &delta, &mp->position);
            }
            hipDropPivot(mp, &delta);
            mp->pivotPoint = delta;
            mp->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->motTempF[0] = 0.0f;
            playRollSound();
            marioChgPose("KJ_1A");
            mp->flags |= 0x20000;
            fairySetAnim(fairy, "A_1");
            fairy->flag0 |= 0x10;
            mp->subMotionId++;
            break;
        }
        case 11:
            mp->motTempF[0] += 20.0f * fn_801213F4();
            if (mp->motTempF[0] >= 360.0f)
                mp->motTempF[0] = 360.0f;
            advanceRoll(mp, jump, &delta);
            if (mp->motTempF[0] == 360.0f && jump->jumpFallPhase >= jump->maxJumpFallPhase)
            {
                marioSetJumpParaDirect(2.0f, -1.4f, 0.0f, 0.0f);
                mp->motTime = 5.0f;
                mp->subMotionId++;
            }
            // In each roll phase, 1 starts a hazard respawn and 2 ends the move on solid ground.
            switch (fn_80170F68(false))
            {
                case 1:
                    return;
                case 2:
                    finishHipDrop();
                    return;
            }
            break;
        case 12:
            if (jump->jumpFallPhase <= jump->maxJumpFallPhase)
                advanceRoll(mp, jump, &delta);
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
                mp->subMotionId = 20;
            switch (fn_80170F68(false))
            {
                case 1:
                    return;
                case 2:
                    finishHipDrop();
                    return;
            }
            break;
        case 20:
            mp->motTempF[0] += 22.5f * fn_801213F4();
            if (mp->motTempF[0] >= 360.0f)
            {
                mp->flags &= ~0x10000;
                mp->flags |= 0x20000;
                marioSetJumpParaDirect(-3.4744f, -3.4744f, 0.4704f, -1.1904f);
                mp->subMotionId = 30;
                mp->motTempF[0] = 0.0f;
            }
            switch (fn_80170F68(false))
            {
                case 1:
                    return;
                case 2:
                    finishHipDrop();
                    return;
            }
            break;
        case 30:
            mp->motTime = 12.0f;
            fairyEnterRunMode(fairy, 1);
            fairy->flag0 &= ~0x10;
            fairySetAnim(fairy, "A_2");
            fairy->flag0 |= 0x10;
            mp->subMotionId++;
            // fall through
        case 31:
        {
            mp->motTime -= fn_801213F4();
            if (mp->motTime > 0.0f)
                break;
            fn_801437E8(jump);
            HitObj * hit = fn_8013435C(&pos, &out1, &out2, jump->speedY, jump->speedY);
            if (hit != NULL)
            {
                mp->motionId = MOT_THUDLEY_LAND;
                mp->hitObjRide = hit;
                mp->hitObjJumpFrom = NULL;
                mp->position = pos;
                mp->motTempF[0] = 0.0f;
                mp->airTimer = 0.0f;
                mp->jumpPeakAirTime = 0.0f;
                mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
                mp->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
                marioChgPose("KJ_1B");
                u32 attr = hitGetAttr(hit);
                if (attr & 2)
                {
                    if (fn_8012A79C(1) == 2)
                    {
                        fn_8015FDA8(mp->position.y);
                        marioChgMot(MOT_HAZARD_RESPAWN);
                        return;
                    }
                }
                else if (attr & 4)
                {
                    if (fn_8012A79C(0) == 2)
                    {
                        fn_8015FDA8(mp->position.y);
                        marioChgMot(MOT_HAZARD_RESPAWN);
                        return;
                    }
                }
                else if (!(attr & 0x2000) && !(hit->flags & 2))
                {
                    const char * sound;
                    switch (mp->character)
                    {
                        case PLAYER_MARIO: sound = "SFX_P_MARIO_HIPDROP1"; break;
                        case PLAYER_PEACH: sound = "SFX_P_PEACH_HIPDROP1"; break;
                        case PLAYER_BOWSER: sound = "SFX_P_KOOPA_HIPDROP1"; break;
                        case PLAYER_LUIGI: sound = "SFX_P_LUIGI_HIPDROP1"; break;
                    }
                    spsndSFXOn_3D(sound, &mp->position);
                    MarioWork * player = marioGetPtr();
                    EvtScriptCode * script = lbl_803E87F0;
                    if (player->flags & MARIO_FLAG_BG_MODE)
                        script = lbl_803E8858;
                    EvtEntry * entry = evtEntryType(script, 0, 0, 0);
                    entry->lw[0] = 5;
                    fn_801CF904();
                }
                fairy->flag0 &= ~0x10;
                fairySetAnim(fairy, "A_3");
                fairy->flag0 |= 0x10;
                mp->motTime = 20.0f;
                mp->subMotionId++;
            }
            else if (fn_80150B28())
            {
                mp->motTime = 0.0f;
                mp->subMotionId++;
            }
            else
            {
                PSVECScale(&mp->gravUnitUp, &delta, jump->speedY);
                PSVECAdd(&mp->position, &delta, &mp->position);
                PSVECAdd(&fairy->position, &delta, &fairy->position);
            }
            break;
        }
        case 32:
            if (fn_80170F68(false) == 1)
                return;
            mp->motTime -= fn_801213F4();
            if (mp->motTime > 0.0f)
                break;
            mp->dispFlags &= ~4;
            mp->flags &= ~0x80;
            finishHipDrop();
            fairy->flag0 &= ~0x10;
            fairyEnterRunMode(fairy, 2);
            if (!(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM) && mp->hitObjRide != NULL &&
                fn_80150B00())
                fn_8016FB08(ITEM_ID_FAIRY_HIPATTACK, 0x400);
            break;
        case 40:
            hipDropPivot(mp, &delta);
            PSVECAdd(&mp->pivotPoint, &delta, &mp->pivotPoint);
            switch (mp->character)
            {
                case PLAYER_MARIO: PSVECScale(&mp->gravUnitUp, &mp->unknown_0x98, 6.0f); break;
                case PLAYER_PEACH: PSVECScale(&mp->gravUnitUp, &mp->unknown_0x98, 0.0f); break;
                case PLAYER_BOWSER: PSVECScale(&mp->gravUnitUp, &mp->unknown_0x98, 8.0f); break;
                case PLAYER_LUIGI: PSVECScale(&mp->gravUnitUp, &mp->unknown_0x98, 5.0f); break;
            }
            mp->motTempF[0] = 0.0f;
            playRollSound();
            marioChgPose("KJ_1A");
            fairySetAnim(fairy, "A_1");
            fairy->flag0 |= 0x10;
            mp->subMotionId++;
            break;
        case 41:
            mp->motTempF[0] += 20.0f * fn_801213F4();
            if (mp->motTempF[0] >= 360.0f)
            {
                mp->motTempF[0] = 360.0f;
                mp->motTime = 5.0f;
                mp->subMotionId++;
            }
            break;
        case 42:
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
            {
                mp->dispFlags &= ~4;
                mp->flags &= ~0x80;
                finishHipDrop();
                fairy->flag0 &= ~0x10;
            }
            break;
    }

    if (mp->subMotionId > 10)
    {
        if (mp->character != PLAYER_PEACH)
        {
            if (mp->gravityType == MARIO_GRAVITY_UP || mp->gravityType == MARIO_GRAVITY_LEFT)
                mp->axisRotation.z = -mp->motTempF[0];
            else
                mp->axisRotation.z = mp->motTempF[0];
        }
        else
            mp->axisRotation.y = mp->motTempF[0];
        f32 height = 12.0f;
        if (mp->flags & MARIO_FLAG_BG_MODE)
            height = 0.4f * height;
        fairy->unknown_0x8c.z = mp->motTempF[0];
        PSVECScale(&mp->gravUnitUp, &fairy->unknown_0x98, height);
    }
    if (mp->airTimer)
    {
        mp->unknown_0x134.x = 0.0f;
        mp->unknown_0x134.y = 0.0f;
        mp->unknown_0x134.z = 0.0f;
    }
}

s32 fn_80170F68(bool checkOnly)
{
    MarioWork * mp = marioGetPtr();
    Vec3 pos;
    HitObj * hit = fn_80135730(&pos, 1.0f);
    if (hit != NULL)
    {
        mp->hitObjRide = hit;
        mp->hitObjJumpFrom = NULL;
        if (checkOnly)
            return 2;
        mp->position.x = pos.x;
        mp->position.y = pos.y;
        mp->position.z = pos.z;
        mp->motTempF[0] = 0.0f;
        mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->airTimer = 0.0f;
        mp->jumpPeakAirTime = 0.0f;
        mp->dispFlags &= ~4;
        mp->flags &= ~0x80;

        u32 attr = hitGetAttr(hit);
        bool respawn = false;
        if ((attr & 4) && fn_8012A79C(0) == 2)
            respawn = true;
        if ((attr & 2) && fn_8012A79C(1) == 2)
            respawn = true;
        if (respawn)
        {
            fn_8015FDA8(mp->position.y);
            marioChgMot(MOT_HAZARD_RESPAWN);
            return 1;
        }
        return 2;
    }
    return 0;
}

void fn_801710D0(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_HIPATTACK);
    marioOfsRotReset();
    mp->airTimer = 0.0f;
    mp->jumpPeakAirTime = 0.0f;
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    marioClearJumpPara(&mp->jumpFallPara);
    mp->flags &= ~0x80;
    stopHipDropSounds();
    fairy->flag0 &= ~0x10;
    fairy->unknown_0x8c = (Vec3) {0.0f, 0.0f, 0.0f};
    fairy->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
    fairyEnterRunMode(fairy, 2);
}

s32 fn_801711F0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_THUDLEY_AIR)
        return false;
    return mp->subMotionId < 10;
}

}
