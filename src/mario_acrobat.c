#include <common.h>
#include <msl/string.h>
#include <spm/mario_hit.h>
#include <spm/mario_sbr.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/spmario.h>
#include <spm/eff/eff_nice.h>
#include <msl/math.h>
#include <spm/effdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/mario.h>

extern "C" {

s32 fn_8012D944();
void fn_8012AD7C(Vec3 * pos, f32 x, f32 y);
EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z);
EffEntry * fn_800CF5C0(s32 level, s32 duration, f32 x, f32 y, f32 z);
void fn_800D0070(EffEntry * effect, s32 change);
EffEntry * fn_800B4468(s32 type, s32 duration, f32 x, f32 y, f32 z);
BOOL fn_8012EE90(s32 command);
BOOL fn_8012EF90(s32 command);
BOOL fn_8012F090(s32 command);
BOOL fn_8012F238(s32 command);
BOOL fn_8012F3E0(s32 command);
BOOL fn_8012F564(s32 command);
BOOL fn_8012F6E8(s32 command);
BOOL fn_8012F86C(s32 command);
BOOL fn_8012FBBC(s32 command);
BOOL fn_8012FCE0(s32 command);
BOOL fn_8012EB08(s32 direction, s32 turns, f32 frames);
BOOL fn_8012F9F0(s32 command);
BOOL fn_8012FE08(s32 command);

static inline void rotateForward(f32 * angle, f32 step, f32 total, BOOL & done)
{
    *angle += step;
    if (*angle >= total)
    {
        *angle = 0.0f;
        done = true;
    }
}

static inline void rotateBack(f32 * angle, f32 step, f32 total, BOOL & done)
{
    *angle -= step;
    if (*angle <= -total)
    {
        *angle = 0.0f;
        done = true;
    }
}

static inline void startMove(MarioWork * mp, f32 frames)
{
    mp->posLockTimer = frames;
    marioEffectFlagOn(2);
}

static inline void endMove(MarioWork * mp)
{
    mp->posLockTimer = 0.0f;
    marioEffectFlagOff(2);
}

typedef struct
{
    u32 input;
    s32 length;
    f32 bonus;
    MarioAcrobatCallback * callback;
} StylishMove;
SIZE_ASSERT(StylishMove, 0x10)

typedef struct
{
/* 0x00 */ u8 unknown_0x0[4];
/* 0x04 */ f32 x;
/* 0x08 */ f32 y;
/* 0x0C */ u8 unknown_0xc[0x30 - 0xc];
/* 0x30 */ s32 poseId;
} StylishEffect;

extern StylishMove lbl_803E6E60[9];
extern StylishMove lbl_803E6EF0[3];
extern StylishMove lbl_803E6F20[3];
extern StylishMove lbl_803E6F50[3];
extern StylishMove lbl_803E6F80[3];

static StylishMove * moves[][3] = {
    {lbl_803E6E60, lbl_803E6EF0, NULL},
    {lbl_803E6E60, lbl_803E6F20, NULL},
    {lbl_803E6E60, lbl_803E6F50, NULL},
    {lbl_803E6E60, lbl_803E6F80, NULL}
};

static const char * comboSounds[] = {
    "SFX_P_ACROBAT_RENZOKU1", "SFX_P_ACROBAT_RENZOKU2", "SFX_P_ACROBAT_RENZOKU3",
    "SFX_P_ACROBAT_RENZOKU4", "SFX_P_ACROBAT_RENZOKU5", "SFX_P_ACROBAT_RENZOKU6",
    "SFX_P_ACROBAT_RENZOKU7", "SFX_P_ACROBAT_RENZOKU8", "SFX_P_ACROBAT_RENZOKU9",
    "SFX_P_ACROBAT_RENZOKU10"
};
static const char * levelSounds[] = {
    "SFX_P_ACROBAT_LEVEL1_2", "SFX_P_ACROBAT_LEVEL3_4", "SFX_P_ACROBAT_LEVEL5_6",
    "SFX_P_ACROBAT_LEVEL7_8", "SFX_P_ACROBAT_LEVEL9", "SFX_P_ACROBAT_LEVEL10"
};
static s32 soundIndices[] = {0, 0, 1, 1, 2, 2, 3, 3, 4, 5};
static s32 niceTypes[] = {0, 1, 2, 3, 4};
static const char * niceName = "acro_nice";

extern const char * lbl_803E7048[4][4];
void fn_8012D0F8();
void fn_8012D048();
void fn_8012E944();
void fn_8012E99C();
void fn_8012EA44();

static const char * audienceName = "acro_audience";

void fn_8012D048()
{
    MarioWork * mp = marioGetPtr();
    s32 roll = irand(10000);
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        s32 voice;
        if (roll < 2500)
            voice = 0;
        else if (roll < 5000)
            voice = 1;
        else if (roll < 7500)
            voice = 2;
        else
            voice = 3;
        spsndSFXOn_3D(lbl_803E7048[mp->character][voice], &mp->position);
    }
}

// Stylish input recognition, score and effects. The compiler output still differs.
void fn_8012D0F8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->acrobatFlags & 1)
    {
        bool cancel = false;
        if (mp->hitObjRide != NULL || (mp->miscFlags & 0x100))
            cancel = true;
        else if (mp->motionId == MOT_GRAB || mp->motionId == MOT_THUDLEY_AIR ||
                 mp->motionId == MOT_BARRY)
        {
            mp->acrobatInput = 0;
            mp->acrobatInputCount = 0;
            mp->acrobatFlags |= 4;
            return;
        }
        else if (mp->motionId != MOT_BOUNCE && mp->motionId != MOT_FALL &&
                 mp->motionId != MOT_GLIDE)
            cancel = true;
        if (cancel)
        {
            fn_8012EA44();
            return;
        }
        if (mp->acrobatFlags & 4)
            return;

        if (mp->acrobatInputCount > 0)
        {
            mp->acrobatInputTimer -= fn_801213F4();
            if (mp->acrobatInputTimer <= 0.0f)
            {
                mp->acrobatInput = 0;
                mp->acrobatInputCount = 0;
            }
        }

        switch (fn_8012D944())
        {
            case 0:
                mp->acrobatInput = 0;
                mp->acrobatDirection = 16;
                mp->acrobatInputCount = 2;
                break;
            case 1:
                mp->acrobatInput = 18;
                mp->acrobatDirection = 32;
                mp->acrobatInputCount = 2;
                break;
            case 2:
                mp->acrobatInput = 16;
                mp->acrobatDirection = 32;
                mp->acrobatInputCount = 2;
                break;
            case 3:
                mp->acrobatInput = 2;
                mp->acrobatDirection = 16;
                mp->acrobatInputCount = 2;
                break;
            case 4:
                mp->acrobatInput = 73;
                mp->acrobatDirection = 128;
                mp->acrobatInputCount = 3;
                break;
            case 5:
                mp->acrobatInput = 219;
                mp->acrobatDirection = 64;
                mp->acrobatInputCount = 3;
                break;
            case 6:
                mp->acrobatInput = 4;
                mp->acrobatDirection = 0;
                mp->acrobatInputCount = 1;
                break;
            case 7:
                mp->acrobatInput = 5;
                mp->acrobatDirection = 0;
                mp->acrobatInputCount = 1;
                break;
            case 8:
                mp->acrobatInput = 1625;
                mp->acrobatDirection = 64;
                mp->acrobatInputCount = 4;
                break;
            case 9:
                mp->acrobatInput = 715;
                mp->acrobatDirection = 128;
                mp->acrobatInputCount = 4;
                break;
            default:
                mp->acrobatDirection = 0;
                break;
        }

        StylishMove ** list;
        switch (mp->character)
        {
            case PLAYER_MARIO: list = moves[0]; break;
            case PLAYER_PEACH: list = moves[1]; break;
            case PLAYER_BOWSER: list = moves[2]; break;
            case PLAYER_LUIGI:
        default: list = moves[3]; break;
        }

        for (; *list != NULL; list++)
        {
            for (StylishMove * move = *list; move->length != 0; move++)
            {
                if (mp->acrobatInputCount < move->length)
                    continue;
                // Each input occupies three bits. Match the first move in the sequence.
                s32 shift = 3 * (mp->acrobatInputCount - move->length);
                if ((mp->acrobatInput >> shift) != move->input)
                    continue;

                if (mp->acrobatCb != NULL)
                    mp->acrobatCb(2);
                mp->acrobatCb = move->callback;
                if (mp->acrobatCb(0))
                    mp->acrobatCb = NULL;
                mp->acrobatFlags |= 4;
                mp->acrobatInput = 0;
                mp->acrobatInputCount = 0;
                pouchRegisterStylishCombo(++mp->stylishCombo);

                s32 multiplier = 1;
                if (mp->statusFlags & 0xc00)
                    multiplier = 3;
                mp->lastStylishXp = (s32) (mp->curStylishXp * move->bonus + mp->lastStylishXp);
                pouchAddXp(mp->lastStylishXp * multiplier);
                s32 oldLv = (s32) (mp->stylishLevel - 1.0f);
                mp->stylishLevel += move->bonus;
                if (mp->stylishLevel >= 5.0f)
                    mp->stylishLevel = 5.0f;
                s32 lv = (s32) (mp->stylishLevel - 1.0f);
                SPM_ASSERT_(957, lv >= 0 && lv < 5, "アクロバットのレベルの計算がおかしい")

                EffEntry * effect = effNameToPtr(niceName);
                if (effect != NULL)
                    effDelete(effect);
                effect = effNiceEntry(0.0f, 0.0f, 0.0f, 1.3f, niceTypes[lv]);
                effSetName(effect, niceName);
                StylishEffect * nice = (StylishEffect *) effect->userWork;
                if (nice->poseId != -1)
                {
                    AnimPoseData * data = animPoseGetAnimBaseDataPtr(nice->poseId);
                    f32 width = 8.0f * (1.3f * fabsf(data->bboxMin[0] - data->bboxMax[0]));
                    f32 height = 8.0f * (1.3f * fabsf(data->bboxMin[1] - data->bboxMax[1]));
                    nice->x -= 0.5f * width;
                    nice->y -= 0.5f * height;
                }
                s32 digits = 1;
                for (s32 limit = 10; mp->lastStylishXp >= limit; limit *= 10)
                    digits++;
                Vec3 pos;
                fn_8012AD7C(&pos, -(0.5f * (16.0f * digits)), 48.0f + nice->y);
                fn_800D19C4(1, mp->lastStylishXp, multiplier, pos.x, pos.y, pos.z);

                EffEntry * audience = effNameToPtr(audienceName);
                if (audience == NULL)
                {
                    audience = fn_800CF5C0(lv, 1000, 0.0f, 0.0f, 0.0f);
                    effSetName(audience, audienceName);
                }
                else
                    fn_800D0070(audience, lv - oldLv);

                s32 type = lv < 2 ? 2 : (lv < 4 ? 3 : 4);
                for (s32 i = 0; i < lv / 2 + 1; i++)
                {
                    camGetPtr(5);
                    Vec3 point;
                    if (i == 0)
                        point = mp->position;
                    else
                    {
                        f32 sine, cosine, sinAngle, cosAngle;
                        sincosf(reviseAngle(mp->unknown_0x170 + 90.0f), &sine, &cosine);
                        if ((gp->frameCounter + i) & 1)
                            sincosf(210.0f + 10.0f * frand(12.0f), &sinAngle, &cosAngle);
                        else
                            sincosf(30.0f + 10.0f * frand(12.0f), &sinAngle, &cosAngle);
                        f32 r = 50.0f + frand(50.0f);
                        point.x = mp->position.x + sinAngle * (sine * r);
                        point.y = mp->position.y * cosAngle;
                        point.z = mp->position.z + sinAngle * (cosine * r);
                    }
                    fn_800B4468(type, 10, point.x, point.y, point.z);
                }

                MarioWork * player = marioGetPtr();
                spsndSFXOn_3D(comboSounds[lv], &player->position);
                if (player->stylishSfxId == 0xffffffff)
                    player->stylishSfxId = spsndSFXOn(levelSounds[soundIndices[lv]]);
                else if (soundIndices[lv] != soundIndices[oldLv])
                {
                    func_8023b38c((u32) player->stylishSfxId, 750);
                    player->stylishSfxId = spsndSFXOn_UnkEffect(levelSounds[soundIndices[lv]], 750);
                }
                fn_8012D048();
                break;
            }
        }
        if (++mp->acrobatFrames > 1000)
            mp->acrobatFrames = 1000;
    }
}

// NOT_DECOMPILED fn_8012D944

void fn_8012E944()
{
    MarioWork * mp = marioGetPtr();
    if (mp->acrobatCb != NULL && mp->acrobatCb(1))
        mp->acrobatCb = NULL;
    fn_8012D0F8();
}

void fn_8012E99C()
{
    MarioWork * mp = marioGetPtr();
    mp->acrobatInput = 0;
    mp->acrobatInputCount = 0;
    mp->acrobatFlags = (u16) ((mp->acrobatFlags & ~4) | 1);
    if (mp->pseudoJoystickY < -60)
        mp->acrobatJoystickFlags = 0x10;
    else if (mp->pseudoJoystickY > 60)
        mp->acrobatJoystickFlags = 0x20;
    else if (mp->pseudoJoystickX < -60)
        mp->acrobatJoystickFlags = 0x40;
    else if (mp->pseudoJoystickX > 60)
        mp->acrobatJoystickFlags = 0x80;
    else
        mp->acrobatJoystickFlags = 0;
    mp->acrobatFrames = 0;
}

void fn_8012EA44()
{
    MarioWork * mp = marioGetPtr();
    if (mp->acrobatCb != NULL)
    {
        mp->acrobatCb(2);
        mp->acrobatCb = NULL;
    }
    EffEntry * audience = effNameToPtr(audienceName);
    if (audience != NULL)
        effSoftDelete(audience);

    MarioWork * player = marioGetPtr();
    if ((u32) player->stylishSfxId != 0xffffffffu)
    {
        func_8023b38c((u32) player->stylishSfxId, 300);
        player->stylishSfxId = -1;
    }

    mp->acrobatInput = 0;
    mp->acrobatInputCount = 0;
    mp->acrobatFlags = 0;
    mp->stylishLevel = 0.0f;
    mp->curStylishXp = 0;
    mp->lastStylishXp = 0;
    mp->stylishCombo = 0;
    mp->posLockTimer = 0.0f;
    marioEffectFlagOff(2);
}

BOOL fn_8012EB08(s32 direction, s32 turns, f32 frames)
{
    MarioWork * mp = marioGetPtr();
    f32 total = 360.0f * turns;
    f32 step = (total / frames) * fn_801213F4();
    f32 height;
    if (mp->character == PLAYER_BOWSER && strcmp(mp->curPoseName, "AC_4") == 0)
        height = 0.6f * marioGetHeight();
    else if (mp->character == PLAYER_MARIO && strcmp(mp->curPoseName, "AC_2") == 0)
        height = 0.57f * fn_80130E40();
    else
        height = 0.5f * fn_80130E40();

    BOOL done = false;
    switch (direction)
    {
        case 0:
            if (0.0f == mp->dispDirectionTarget)
                rotateForward(&mp->axisRotation.x, step, total, done);
            else
                rotateBack(&mp->axisRotation.x, step, total, done);
            PSVECScale(&mp->gravUnitUp, &mp->pivotPoint, height);
            break;
        case 1:
            if (0.0f == mp->dispDirectionTarget)
                rotateBack(&mp->axisRotation.x, step, total, done);
            else
                rotateForward(&mp->axisRotation.x, step, total, done);
            PSVECScale(&mp->gravUnitUp, &mp->pivotPoint, height);
            break;
        case 2:
            rotateForward(&mp->axisRotation.y, step, total, done);
            break;
        case 3:
            rotateBack(&mp->axisRotation.y, step, total, done);
            break;
        case 4:
            if (0.0f == mp->dispDirectionTarget)
                rotateBack(&mp->axisRotation.y, step, total, done);
            else
                rotateForward(&mp->axisRotation.y, step, total, done);
            break;
        case 5:
            if (0.0f == mp->dispDirectionTarget)
                rotateBack(&mp->axisRotation.z, step, total, done);
            else
                rotateForward(&mp->axisRotation.z, step, total, done);
            PSVECScale(&mp->gravUnitUp, &mp->pivotPoint, height);
            break;
        case 6:
            if (0.0f == mp->dispDirectionTarget)
                rotateForward(&mp->axisRotation.z, step, total, done);
            else
                rotateBack(&mp->axisRotation.z, step, total, done);
            PSVECScale(&mp->gravUnitUp, &mp->pivotPoint, height);
            break;
    }
    return done;
}

// Motion callbacks receive 0 on entry, 1 on update and 2 on exit.
BOOL fn_8012EE90(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_7");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_4");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("AC_1");
                    break;
            }
            startMove(mp, 36.0f);
            break;
        case 1:
            break;
        case 2:
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012EF90(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("AC_7");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_5");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_5");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("AC_6");
                    break;
            }
            startMove(mp, 36.0f);
            break;
        case 1:
            break;
        case 2:
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012F090(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("O_2C");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("O_2A");
                    break;
            }
            if (0.0f == mp->dispDirectionTarget)
                mp->axisRotation = (Vec3) {0.0f, 180.0f, 0.0f};
            startMove(mp, 30.0f);
            break;
        case 1:
            if (0.0f == mp->posLockTimer)
                mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012F238(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("O_2C");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("O_2A");
                    break;
            }
            if (180.0f == mp->dispDirectionTarget)
                mp->axisRotation = (Vec3) {0.0f, 180.0f, 0.0f};
            startMove(mp, 30.0f);
            break;
        case 1:
            if (0.0f == mp->posLockTimer)
                mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012F3E0(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("AC_3");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_2");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("AC_5");
                    break;
            }
            mp->acrobatStage = 0;
            startMove(mp, 36.0f);
            break;
        case 1:
            if (mp->acrobatStage == 0 && fn_8012EB08(2, 1, 24.0f))
                mp->acrobatStage = 1;
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012F564(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("AC_3");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_2");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("AC_5");
                    break;
            }
            mp->acrobatStage = 0;
            startMove(mp, 36.0f);
            break;
        case 1:
            if (mp->acrobatStage == 0 && fn_8012EB08(3, 1, 24.0f))
                mp->acrobatStage = 1;
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012F6E8(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("AC_5");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_5");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_3");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("AC_4");
                    break;
            }
            mp->acrobatStage = 0;
            startMove(mp, 36.0f);
            break;
        case 1:
            if (mp->acrobatStage != 99 && fn_8012EB08(5, 1, 24.0f))
                mp->acrobatStage = 99;
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012F86C(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    marioChgPose("AC_6");
                    break;
                case PLAYER_PEACH:
                    marioChgPose("AC_6");
                    break;
                case PLAYER_BOWSER:
                    marioChgPose("AC_1");
                    break;
                case PLAYER_LUIGI:
                    marioChgPose("AC_3");
                    break;
            }
            mp->acrobatStage = 0;
            startMove(mp, 36.0f);
            break;
        case 1:
            if (mp->acrobatStage != 99 && fn_8012EB08(6, 1, 24.0f))
                mp->acrobatStage = 99;
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

static inline s32 comboDirection(s32 stage, s32 line)
{
    s32 direction;
    switch (stage)
    {
        case 0: direction = 2; break;
        case 1: direction = 0; break;
        case 2: direction = 3; break;
        case 3: direction = 1; break;
        case 10: direction = 3; break;
        case 11: direction = 0; break;
        case 12: direction = 2; break;
        case 13: direction = 1; break;
        default:
            // US0 calls OSPanic here, so an invalid stage never returns.
            SPM_ASSERT_(line, 0, "？")
            break;
    }
    return direction;
}

BOOL fn_8012F9F0(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            marioChgPose("AC_7");
            if (mp->acrobatDirection == 128)
                mp->acrobatStage = 0;
            else
                mp->acrobatStage = 10;
            startMove(mp, 102.0f);
            break;
        case 1:
            if (mp->acrobatStage != 99)
            {
                s32 direction = comboDirection(mp->acrobatStage, 2623);
                if (fn_8012EB08(direction, 1, 22.5f))
                {
                    if (mp->acrobatStage == 3 || mp->acrobatStage == 13)
                        mp->acrobatStage = 99;
                    else
                        mp->acrobatStage++;
                }
            }
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012FBBC(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            marioChgPose("AC_7");
            mp->acrobatStage = mp->acrobatDirection;
            startMove(mp, 102.0f);
            break;
        case 1:
            if (mp->acrobatStage != 99 &&
                fn_8012EB08(mp->acrobatStage == 64 ? 3 : 2, 4, 90.0f))
                mp->acrobatStage = 99;
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012FCE0(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            marioChgPose("AC_7");
            mp->acrobatStage = mp->acrobatDirection;
            startMove(mp, 102.0f);
            break;
        case 1:
            if (mp->acrobatStage != 99 &&
                fn_8012EB08(mp->acrobatStage == 64 ? 2 : 3, 4, 90.0f))
                mp->acrobatStage = 99;
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

BOOL fn_8012FE08(s32 command)
{
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            marioChgPose("AC_6");
            if (mp->acrobatDirection == 128)
                mp->acrobatStage = 0;
            else
                mp->acrobatStage = 10;
            startMove(mp, 102.0f);
            break;
        case 1:
            if (mp->acrobatStage != 99)
            {
                s32 direction = comboDirection(mp->acrobatStage, 2783);
                if (fn_8012EB08(direction, 1, 22.5f))
                {
                    if (mp->acrobatStage == 3 || mp->acrobatStage == 13)
                        mp->acrobatStage = 99;
                    else
                        mp->acrobatStage++;
                }
            }
            break;
        case 2:
            mp->axisRotation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
            endMove(mp);
            break;
    }
    return 0;
}

}
