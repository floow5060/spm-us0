#include <common.h>
#include <spm/bgdrv.h>
#include <spm/mapdrv.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/mot_walk.h>
#include <spm/mario_sbr.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_pouch.h>
#include <spm/itemdrv.h>
#include <spm/evt_img.h>
#include <spm/evt_mario.h>
#include <spm/evt_offscreen.h>
#include <spm/evt_paper.h>
#include <spm/evt_snd.h>
#include <spm/evtmgr.h>
#include <spm/fontmgr.h>
#include <spm/framedrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <evt_cmd.h>
#include <spm/seqdrv.h>
#include <spm/camdrv.h>
#include <spm/mario_motion.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/hitdrv.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/item_data_ids.h>
#include <spm/fairy.h>
#include <wii/wpad.h>
#include <spm/mario_status.h>

extern "C" {


typedef MotionEntry PalPill;
SIZE_ASSERT(PalPill, 0xb8)

typedef MotionGroup PalPillsWork;
SIZE_ASSERT(PalPillsWork, 0xd0)

void fn_80157528(s32 first, s32 second, u32 hue);
void fn_801576B0(s32 cameraId, void * param);
void fn_80157B50();
void fn_80157B54(s32 cameraId, void * param);
BOOL fn_80157E3C();
void fn_80158998(s32 id);
void fn_80158D18();
void fn_80158E28(s32 cameraId, void * param);
void fn_80158F04();
MarioExtPose * fn_801585E0(PlayerCharacter character);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_801213BC(HitObj * hit);
void fn_8013DB34(MotionGroup * group);
void fn_8013E140(MotionGroup * group);
void fn_801446A8(MotionGroup * group);
void fn_80158F20(PalPillsWork * work);
void fn_80159150(PalPillsWork * work);
#define MARIO_BUNSHIN_POSE_MAX 6

HitObj * fn_8013E554(PalPill * pal, Vec3 * pos, f32 speed, f32 direction);
void fn_801592B0(PalPillsWork * work);
void fn_8015A20C(PalPill * pal, s32 pose);
void fn_80144478(MotionEntry * entry);
void fn_8014463C(MotionEntry * entry);
void fn_801596F4(PalPillsWork * work);
s32 fn_8015A298(PalPill * pal);
void fn_80159604(PalPillsWork * work);

EffEntry * fn_800C5BC4(s32 type, f32 x, f32 y, f32 z);
void fn_800C5CF4(EffEntry * effect, f32 x, f32 y, f32 z);
EffEntry * fn_800AFBD4(s32 type);
void fn_800AFCD0(EffEntry * effect);
EffEntry * fn_800A84BC(s32 type);
EffEntry * fn_800A8314();
EffEntry * fn_800918E8(s32 amount, f32 x, f32 y, f32 z);
void fn_80091A1C(EffEntry * effect);
void fn_8012C084();
void fn_8012C0F0();
s32 fn_80113254();
s32 fn_80116D88();
s32 fn_80175B84();
void fn_800A895C(EffEntry * effect, s32 enable);
void fn_80157BE8(MarioStatus * status);
bool fn_801566F4(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80159800(MarioStatus * status, Vec3 * iconPos, s32 command);
void fn_8015A0B4(MarioStatus * status);
bool fn_8015D258(MarioStatus * status, Vec3 * iconPos, s32 command);
void fn_8015DAA4(MarioStatus * status);
void fn_8012A2C0(Vec3 * position);
void fn_801524F8(s32 id);
s32 fn_80165D30();
void fn_80154194();
void fn_801541F4();
void fn_80154448(u32 types, s32 lv);
void fn_80155528(u32 type, u32 flags, void * work, MarioStatusMainFunc * mainFunc,
                 MarioStatusDeleteFunc * deleteFunc, MarioStatusMapChangeFunc * mapChangeFunc);
void fn_801555FC(s32 level);
void fn_801556E0(s32 type, s32 level);
bool fn_801557B4();
bool fn_8015584C();
bool fn_80155918(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80155ADC(MarioStatus * status, s32 level);
void fn_80155B6C(MarioStatus * status);
bool fn_80155BC8(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80155D10(MarioStatus * status, s32 level);
void fn_80155DA0(MarioStatus * status);
bool fn_80155DFC(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80155F44(MarioStatus * status, s32 level);
void fn_80155FD4(MarioStatus * status);
bool fn_80156030(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80156178(MarioStatus * status, s32 level);
void fn_80156208(MarioStatus * status);
bool fn_80156264(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_801563AC(MarioStatus * status, s32 level);
void fn_8015643C(MarioStatus * status);
bool fn_80156498(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80156668(MarioStatus * status, s32 level);
void fn_801566C8(MarioStatus * status);
bool fn_801568CC(MarioStatus * status, s32 level);
void fn_8015692C(MarioStatus * status);
bool fn_80156958(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80156B3C(MarioStatus * status, s32 level);
void fn_80156BC0(MarioStatus * status);
void fn_80156C14(bool enable);
bool fn_80156C98(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80156F3C(MarioStatus * status, s32 level);
void fn_80156FC0(MarioStatus * status);
void fn_80157010(f32 duration);
s32 fn_80157074(EvtEntry * script, bool isFirstCall);
s32 fn_801570F8(EvtEntry * script, bool isFirstCall);
s32 fn_80157158(EvtEntry * script, bool isFirstCall);
s32 fn_801571B8(EvtEntry * script, bool isFirstCall);
bool fn_801571E8(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80157438(MarioStatus * status, s32 level);
void fn_801574FC(MarioStatus * status);
f32 fn_80157D20();
f32 fn_80157D94();
s32 fn_80157E64();
void fn_80157EFC(bool enable);
bool fn_80157F70(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_80158090(MarioStatus * status, s32 level);
void fn_80158148(MarioStatus * status);
bool fn_801581A4(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_801582C4(MarioStatus * status, s32 level);
void fn_8015837C(MarioStatus * status);
bool fn_801583D8(MarioStatus * status, Vec3 * iconPos, s32 command);
bool fn_801584E0(MarioStatus * status, s32 level);
void fn_8015857C(MarioStatus * status);
bool fn_80159FAC(MarioStatus * status, s32 level);
PalPill * fn_8015A314(s32 * count);
void fn_8015A3A0(PalPill * pal);
void fn_8015A488();
void fn_8015A508(f32 x, f32 y, f32 z);
void fn_8015A5C8(BOOL enable);
void C_QUATMtx(f32 rotation[4], const Mtx34 mtx);
void fn_8015A690(GhostShroomWork * work, s32 state);
void fn_8015A770(GhostShroomWork * work, Vec3 * normal);
void fn_8015AD84(GhostShroomWork * work, Vec3 * position, Vec3 * normal);
HitObj * fn_8013F07C(GhostShroomWork * work, Vec3 * pos, f32 * distance, f32 above, f32 below);
void fn_8015AEA8(GhostShroomWork * work);
void fn_8015B298(GhostShroomWork * work);
void fn_8015B81C(GhostShroomWork * work);
bool fn_801BD0CC(MarioWork * mp, NPCEntry * npc);
void fn_8015C930(GhostShroomWork * work);
void fn_8015CF2C(GhostShroomWork * work);
void fn_8015DB10(s32 cameraId, void * data);
void fn_8015DE2C(MarioStatus * status);
void fn_8015E350();
bool fn_80057DAC(s32 id);
void fn_8015B10C(GhostShroomWork * work, HitObj * hit);
void fn_8015B228();
void fn_8015C15C(GhostShroomWork * work);
void fn_8015C33C(GhostShroomWork * work);
void fn_8015C500(GhostShroomWork * work);
f32 fn_8011C9E4();
void fn_8015C774(GhostShroomWork * work);
bool fn_8015D9FC(MarioStatus * status, s32 level);
GhostShroomWork * fn_8015DF28();
f32 fn_8015DF84(s32 index);
f32 fn_8015DFC4(s32 index);
f32 fn_8015E00C(s32 index);
void fn_8015E054(s32 index, Vec3 * pos);
void fn_8015E28C(HitObj * hit, f32 x, f32 y, f32 z);
void fn_8015E488();

enum
{
    STATUS_ACTIVE = 1,
    STATUS_ICON = 4,
    STATUS_SILENT = 8,
    STATUS_START = 0x40000000,
    STATUS_RESTART = 0x80000000
};

typedef struct
{
    s32 level;
    EffEntry * effect;
} StatusEffectWork;
SIZE_ASSERT(StatusEffectWork, 8)

typedef struct
{
    s32 level;
    EffEntry * effect;
    f32 duration;
} RegenWork;
SIZE_ASSERT(RegenWork, 12)

static inline MarioStatus * findStatus(u32 type)
{
    for (MarioStatus * status = marioGetPtr()->firstStatus; status != NULL; status = status->next)
    {
        if (status->type == type)
            return status;
    }
    return NULL;
}

static inline void removeStatus(MarioStatus * status, MarioStatus * prev)
{
    if (status->userWork != NULL)
    {
        __memFree(HEAP_MAIN, status->userWork);
        status->userWork = NULL;
    }
    status->flags &= ~STATUS_ACTIVE;
    MarioWork * mp = marioGetPtr();
    // The removed entry stays in the fixed table. US0 writes its prev field.
    if (status == mp->lastStatus)
        mp->lastStatus = prev;
    if (prev != NULL)
    {
        prev->next = status->next;
        status->prev = prev;
    }
    else
    {
        mp->firstStatus = status->next;
        status->prev = NULL;
    }
}

typedef struct
{
    s32 level;
    f32 angle;
    s32 state;
    s32 eventId;
    s32 offscreenId;
    s32 unknown_0x14;
    s32 unknown_0x18;
} BarrierWork;
SIZE_ASSERT(BarrierWork, 0x1c)

static inline void setBoostDuration(MarioStatus * status, s32 level)
{
    switch (level)
    {
        case 0:
            status->timer = 1500.0f;
            break;
        case 1:
            status->timer = 1680.0f;
            break;
        case 2:
            status->timer = 1860.0f;
            break;
        case 3:
            status->timer = 2040.0f;
            break;
        case 4:
            status->timer = 2220.0f;
            break;
        case 5:
        default:
            status->timer = 2400.0f;
            break;
    }
}

static inline void setRegenDuration(MarioStatus * status, s32 level)
{
    switch (level)
    {
        case 0:
            status->timer = 1860.0f;
            break;
        case 1:
            status->timer = 2400.0f;
            break;
        case 2:
            status->timer = 2940.0f;
            break;
        case 3:
            status->timer = 3300.0f;
            break;
        case 4:
            status->timer = 3480.0f;
            break;
        case 5:
        default:
            status->timer = 3660.0f;
            break;
    }
}

static inline void setBarrierDuration(MarioStatus * status, s32 level)
{
    switch (level)
    {
        case 0:
            status->timer = 840.0f;
            break;
        case 1:
            status->timer = 960.0f;
            break;
        case 2:
            status->timer = 1080.0f;
            break;
        case 3:
        default:
            status->timer = 1200.0f;
            break;
    }
}

enum { AC_STATUS_RESULT = 2 };

static inline bool statusActiveOrStarting(u32 type)
{
    if (marioGetPtr()->statusFlags & type)
        return true;
    MarioStatus * status = findStatus(type);
    if (status != NULL && (status->flags & STATUS_START))
        return true;
    return false;
}

static inline PalPillsWork * getPalPillsWork()
{
    MarioStatus * status = findStatus(STATUS_PAL_PILLS);
    if (status != NULL)
        return (PalPillsWork *) status->userWork;
    return NULL;
}

// NOT_DECOMPILED fn_8015418C
// NOT_DECOMPILED fn_80154190

void fn_80154194()
{
    for (MarioStatus * status = marioGetPtr()->firstStatus; status != NULL; status = status->next)
    {
        if ((status->flags & STATUS_ACTIVE) && !(status->flags & STATUS_START))
            status->mapChangeFunc(status);
    }
}

void fn_801541F4()
{
    MarioWork * mp = marioGetPtr();
    MarioStatus * status = mp->firstStatus;
    MarioStatus * prev = NULL;
    if (seqGetSeq() != SEQ_GAME)
        return;

    Vec3 * view = (Vec3 *) camGetPtr(mp->camId)->viewMtx[2];
    Vec3 pos, offset;
    f32 height = (mp->flags & MARIO_FLAG_BG_MODE) ? 3.0f : 10.0f;
    if (mp->caught.npc != NULL)
    {
        fn_8012A2C0(&pos);
        PSVECScale(&mp->gravUnitUp, &offset, height);
        PSVECAdd(&pos, &offset, &pos);
    }
    else
    {
        PSVECScale(&mp->gravUnitUp, &offset, height + fn_80130E40());
        PSVECAdd(&mp->position, &offset, &pos);
    }
    PSVECAdd(&pos, view, &pos);

    while (status != NULL)
    {
        s32 command;
        if (status->flags & STATUS_START)
        {
            status->flags &= ~STATUS_START;
            command = 1;
        }
        else if (status->flags & STATUS_RESTART)
        {
            status->flags &= ~STATUS_RESTART;
            command = 2;
        }
        else
            command = 0;

        if (marioKeyOffChk() || marioCtrlOffChk() || mp->motionId == MOT_BOTTOMLESS)
            pos = (Vec3) {0.0f, -5000.0f, 0.0f};
        if (status->mainFunc(status, &pos, command))
        {
            removeStatus(status, prev);
            status = status->next;
            continue;
        }
        if (status->flags & STATUS_ICON)
        {
            PSVECScale(&mp->gravUnitUp, &offset, 25.0f);
            PSVECAdd(&pos, &offset, &pos);
            PSVECAdd(&pos, view, &pos);
        }
        prev = status;
        status = status->next;
    }
}

void fn_801556E0(s32 type, s32 level)
{
    MarioStatus * status = marioGetPtr()->firstStatus;
    MarioStatus * prev = NULL;
    while (status != NULL)
    {
        if (status->type == (u32) type)
        {
            status->deleteFunc(status, level);
            removeStatus(status, prev);
            status = status->next;
            continue;
        }
        prev = status;
        status = status->next;
    }
}

void fn_80154448(u32 types, s32 lv)
{
    MarioWork * mp = marioGetPtr();
    SPM_ASSERT_NM_(361, lv >= AC_STATUS_RESULT)

    if (types & STATUS_POISION)
    {
        if (statusActiveOrStarting(STATUS_POISION))
        {
            findStatus(STATUS_POISION)->flags |= STATUS_RESTART;
        }
        else
        {
            fn_80155528(STATUS_POISION, STATUS_ICON, NULL, fn_80155918, fn_80155ADC, fn_80155B6C);
        }
    }

    if (types & (STATUS_SLOW | STATUS_DANGEROUS_DELIGHT))
    {
        if (statusActiveOrStarting(STATUS_SLOW))
        {
            findStatus(STATUS_SLOW)->flags |= STATUS_RESTART;
        }
        else
        {
            fn_80155528(STATUS_SLOW, STATUS_ICON, NULL, fn_80155BC8, fn_80155D10, fn_80155DA0);
        }
    }

    if (types & (STATUS_NO_SKILLS | STATUS_DANGEROUS_DELIGHT))
    {
        if (statusActiveOrStarting(STATUS_NO_SKILLS))
        {
            findStatus(STATUS_NO_SKILLS)->flags |= STATUS_RESTART;
        }
        else
        {
            u32 flags = STATUS_ICON;
            if (types & STATUS_DANGEROUS_DELIGHT)
                flags |= STATUS_SILENT;
            fn_80155528(STATUS_NO_SKILLS, flags, NULL, fn_80155DFC, fn_80155F44, fn_80155FD4);
        }
    }

    if (types & (STATUS_NO_JUMP | STATUS_DANGEROUS_DELIGHT))
    {
        if (statusActiveOrStarting(STATUS_NO_JUMP))
        {
            findStatus(STATUS_NO_JUMP)->flags |= STATUS_RESTART;
        }
        else
        {
            u32 flags = STATUS_ICON;
            if (types & STATUS_DANGEROUS_DELIGHT)
                flags |= STATUS_SILENT;
            fn_80155528(STATUS_NO_JUMP, flags, NULL, fn_80156030, fn_80156178, fn_80156208);
        }
    }

    if (types & (STATUS_FLIPPED_CONTROLS | STATUS_DANGEROUS_DELIGHT))
    {
        if (statusActiveOrStarting(STATUS_FLIPPED_CONTROLS))
        {
            findStatus(STATUS_FLIPPED_CONTROLS)->flags |= STATUS_RESTART;
        }
        else
        {
            u32 flags = STATUS_ICON;
            if (types & STATUS_DANGEROUS_DELIGHT)
                flags |= STATUS_SILENT;
            fn_80155528(STATUS_FLIPPED_CONTROLS, flags, NULL, fn_80156264, fn_801563AC, fn_8015643C);
        }
    }

    if (types & STATUS_HALF_DAMAGE)
    {
        if (statusActiveOrStarting(STATUS_HALF_DAMAGE))
        {
            StatusEffectWork * work = (StatusEffectWork *) findStatus(STATUS_HALF_DAMAGE)->userWork;
            work->level = lv - AC_STATUS_RESULT;
            findStatus(STATUS_HALF_DAMAGE)->flags |= STATUS_RESTART;
        }
        else
        {
            StatusEffectWork * work =
                (StatusEffectWork *) __memAlloc(HEAP_MAIN, sizeof(StatusEffectWork));
            work->level = lv - AC_STATUS_RESULT;
            fn_80155528(STATUS_HALF_DAMAGE, 0, work, fn_80156498, fn_80156668, fn_801566C8);
        }
    }

    if (types & STATUS_DOUBLE_ATTACK)
    {
        if (statusActiveOrStarting(STATUS_DOUBLE_ATTACK))
        {
            StatusEffectWork * work = (StatusEffectWork *) findStatus(STATUS_DOUBLE_ATTACK)->userWork;
            work->level = lv - AC_STATUS_RESULT;
            findStatus(STATUS_DOUBLE_ATTACK)->flags |= STATUS_RESTART;
        }
        else
        {
            StatusEffectWork * work =
                (StatusEffectWork *) __memAlloc(HEAP_MAIN, sizeof(StatusEffectWork));
            work->level = lv - AC_STATUS_RESULT;
            fn_80155528(STATUS_DOUBLE_ATTACK, 0, work, fn_801566F4, fn_801568CC, fn_8015692C);
        }
    }

    if (types & STATUS_ELECTRIFIED)
    {
        if (statusActiveOrStarting(STATUS_ELECTRIFIED))
        {
            StatusEffectWork * work = (StatusEffectWork *) findStatus(STATUS_ELECTRIFIED)->userWork;
            work->level = lv - AC_STATUS_RESULT;
            findStatus(STATUS_ELECTRIFIED)->flags |= STATUS_RESTART;
        }
        else
        {
            StatusEffectWork * work =
                (StatusEffectWork *) __memAlloc(HEAP_MAIN, sizeof(StatusEffectWork));
            work->level = lv - AC_STATUS_RESULT;
            fn_80155528(STATUS_ELECTRIFIED, 0, work, fn_80156958, fn_80156B3C, fn_80156BC0);
        }
    }

    if (types & STATUS_HP_REGEN)
    {
        if (statusActiveOrStarting(STATUS_HP_REGEN))
        {
            RegenWork * work = (RegenWork *) findStatus(STATUS_HP_REGEN)->userWork;
            work->level = lv - AC_STATUS_RESULT;
            findStatus(STATUS_HP_REGEN)->flags |= STATUS_RESTART;
        }
        else
        {
            RegenWork * work = (RegenWork *) __memAlloc(HEAP_MAIN, sizeof(RegenWork));
            work->level = lv - AC_STATUS_RESULT;
            fn_80155528(STATUS_HP_REGEN, 0, work, fn_80156C98, fn_80156F3C, fn_80156FC0);
        }
    }

    if (types & STATUS_BARRIER)
    {
        if (statusActiveOrStarting(STATUS_BARRIER))
        {
            BarrierWork * work = (BarrierWork *) findStatus(STATUS_BARRIER)->userWork;
            if (work->eventId == 0)
            {
                work->level = lv - AC_STATUS_RESULT;
                findStatus(STATUS_BARRIER)->flags |= STATUS_RESTART;
            }
        }
        else
        {
            BarrierWork * work = (BarrierWork *) __memAlloc(HEAP_MAIN, sizeof(BarrierWork));
            work->level = lv - AC_STATUS_RESULT;
            fn_80155528(STATUS_BARRIER, 0, work, fn_801571E8, fn_80157438, fn_801574FC);
        }
    }

    if (types & STATUS_FAST_FLOWER)
    {
        if (statusActiveOrStarting(STATUS_FAST_FLOWER))
        {
            findStatus(STATUS_FAST_FLOWER)->flags |= STATUS_RESTART;
        }
        else
        {
            if (mp->statusFlags & STATUS_SLOW_FLOWER)
                fn_801556E0(STATUS_SLOW_FLOWER, 8);
            else
                fn_80155528(STATUS_FAST_FLOWER, 0, NULL, fn_80157F70, fn_80158090, fn_80158148);
        }
    }

    if (types & STATUS_SLOW_FLOWER)
    {
        if (statusActiveOrStarting(STATUS_SLOW_FLOWER))
        {
            findStatus(STATUS_SLOW_FLOWER)->flags |= STATUS_RESTART;
        }
        else
        {
            if (mp->statusFlags & STATUS_FAST_FLOWER)
                fn_801556E0(STATUS_FAST_FLOWER, 8);
            else
                fn_80155528(STATUS_SLOW_FLOWER, 0, NULL, fn_801581A4, fn_801582C4, fn_8015837C);
        }
    }

    if (types & STATUS_COIN_FLOWER)
    {
        if (statusActiveOrStarting(STATUS_COIN_FLOWER))
        {
            findStatus(STATUS_COIN_FLOWER)->flags |= STATUS_RESTART;
        }
        else
        {
            fn_80155528(STATUS_COIN_FLOWER, 0, NULL, fn_801583D8, fn_801584E0, fn_8015857C);
        }
    }

    if (types & STATUS_PAL_PILLS)
    {
        if (statusActiveOrStarting(STATUS_PAL_PILLS))
        {
            findStatus(STATUS_PAL_PILLS)->flags |= STATUS_RESTART;
        }
        else
        {
            s32 count;
            switch (lv - AC_STATUS_RESULT)
            {
                case 0:
                    count = 8;
                    break;
                case 1:
                    count = 16;
                    break;
                case 2:
                    count = 24;
                    break;
                case 3:
                    count = 32;
                    break;
                case 4:
                default:
                    count = 48;
                    break;
            }
            // The allocation includes one record in the base size.
            PalPillsWork * work =
                (PalPillsWork *) __memAlloc(HEAP_MAIN, sizeof(PalPillsWork) + (count - 1) * sizeof(PalPill));
            work->count = count;
            fn_80155528(STATUS_PAL_PILLS, 0, work, fn_80159800, fn_80159FAC, fn_8015A0B4);
        }
    }

    if (types & STATUS_GHOST_SHROOM)
    {
        if (statusActiveOrStarting(STATUS_GHOST_SHROOM))
        {
            GhostShroomWork * work = (GhostShroomWork *) findStatus(STATUS_GHOST_SHROOM)->userWork;
            work->level = lv - AC_STATUS_RESULT;
            findStatus(STATUS_GHOST_SHROOM)->flags |= STATUS_RESTART;
        }
        else
        {
            GhostShroomWork * work = (GhostShroomWork *) __memAlloc(HEAP_MAIN, sizeof(GhostShroomWork));
            work->level = lv - AC_STATUS_RESULT;
            fn_80155528(STATUS_GHOST_SHROOM, 0, work, fn_8015D258, fn_8015D9FC, fn_8015DAA4);
        }
    }
}

void fn_80155528(u32 type, u32 flags, void * work, MarioStatusMainFunc * mainFunc,
                 MarioStatusDeleteFunc * deleteFunc, MarioStatusMapChangeFunc * mapChangeFunc)
{
    MarioWork * mp = marioGetPtr();
    MarioStatus * status = mp->statusTbl;
    for (s32 i = 0; i < 32; i++, status++)
    {
        if (!(status->flags & STATUS_ACTIVE))
        {
            status->flags = flags | STATUS_ACTIVE | STATUS_START;
            status->type = type;
            status->userWork = work;
            status->mainFunc = mainFunc;
            status->deleteFunc = deleteFunc;
            status->mapChangeFunc = mapChangeFunc;
            if (mp->lastStatus != NULL)
            {
                mp->lastStatus->next = status;
                status->prev = mp->lastStatus;
            }
            else
            {
                mp->firstStatus = status;
                status->prev = NULL;
            }
            mp->lastStatus = status;
            status->next = NULL;
            return;
        }
    }
    SPM_ASSERT_(679, 0, "mp->statusTbl[] の空きがありません")
}

void fn_801555FC(s32 level)
{
    MarioStatus * status = marioGetPtr()->firstStatus;
    MarioStatus * prev = NULL;
    while (status != NULL)
    {
        if (status->deleteFunc(status, level))
        {
            removeStatus(status, prev);
            status = status->next;
            continue;
        }
        prev = status;
        status = status->next;
    }
}

bool fn_801557B4()
{
    u16 motion = marioGetPtr()->motionId;
    if (motion == MOT_HAZARD_RESPAWN_UNUSED || motion == MOT_HAZARD_RESPAWN ||
        motion == MOT_BOTTOMLESS || motion == MOT_DEATH || motion == MOT_HAZARD_RESPAWN_END ||
        motion == MOT_FORCE_RESET || motion == MOT_LIFE_SHROOM || motion == MOT_MEGA_STAR ||
        motion == MOT_FLIP || motion == MOT_CHAR_CHANGE || motion == MOT_FAIRY_CHANGE ||
        motion == MOT_35 || motion == MOT_PICCOLO)
        return false;
    return true;
}

bool fn_8015584C()
{
    MarioWork * mp = marioGetPtr();
    if (!fn_801557B4())
        return false;
    u16 motion = mp->motionId;
    if (motion == MOT_HIT)
        return false;
    if (motion >= MOT_35 && motion <= MOT_67)
    {
        switch (motion)
        {
            case MOT_35:
                return false;
            case MOT_FLEEP:
                if (!fn_80165D30())
                    return false;
                break;
        }
    }
    if (fn_80113254())
        return false;
    if (fn_80116D88())
        return false;
    return !fn_80175B84();
}

bool fn_80155918(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    MarioWork * mp = marioGetPtr();
    if (command == 1)
    {
        status->timer = 1800.0f;
        status->userWork = fn_800C5BC4(0, iconPos->x, iconPos->y, iconPos->z);
        if (!(status->flags & STATUS_SILENT))
            spsndSFXOn_3D("SFX_I_POISON1", &mp->position);
        mp->statusFlags |= STATUS_POISION;
    }
    else if (command == 2)
    {
        status->timer = 1800.0f;
    }

    EffEntry * effect = (EffEntry *) status->userWork;
    fn_800C5CF4(effect, iconPos->x, iconPos->y, iconPos->z);
    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_8015584C())
        return false;
    f32 prev = status->timer;
    status->timer -= fn_801213F4();
    if ((s32) status->timer % 180 == 0 && (s32) prev != (s32) status->timer)
        marioTakeDamage(NULL, 0x20002, 1);
    if (status->timer > 0.0f)
        return false;

    effSoftDelete(effect);
    status->userWork = NULL;
    mp->statusFlags &= ~STATUS_POISION;
    return true;
}

static inline bool clearStatusIcon(MarioStatus * status, s32 level, u32 flag)
{
    MarioWork * mp = marioGetPtr();
    switch (level)
    {
        case 2:
        case 8:
            effSoftDelete((EffEntry *) status->userWork);
            // Fall through
        case 7:
        case 9:
            status->userWork = NULL;
            mp->statusFlags &= ~flag;
            return true;
    }
    return false;
}

bool fn_80155ADC(MarioStatus * status, s32 level)
{
    return clearStatusIcon(status, level, STATUS_POISION);
}

static inline void restoreStatusIcon(MarioStatus * status, u32 flag, s32 icon)
{
    MarioWork * mp = marioGetPtr();
    status->userWork = fn_800C5BC4(icon, 0.0f, 0.0f, 0.0f);
    mp->statusFlags |= flag;
}

void fn_80155B6C(MarioStatus * status)
{
    restoreStatusIcon(status, STATUS_POISION, 16);
}

static inline bool updateCurse(MarioStatus * status, Vec3 * iconPos, s32 command, u32 flag, s32 icon)
{
    MarioWork * mp = marioGetPtr();
    if (command == 1)
    {
        status->timer = 1800.0f;
        status->userWork = fn_800C5BC4(icon, iconPos->x, iconPos->y, iconPos->z);
        if (!(status->flags & STATUS_SILENT))
            spsndSFXOn_3D("SFX_I_NOROI1", &mp->position);
        mp->statusFlags |= flag;
    }
    else if (command == 2)
    {
        status->timer = 1800.0f;
    }

    EffEntry * effect = (EffEntry *) status->userWork;
    fn_800C5CF4(effect, iconPos->x, iconPos->y, iconPos->z);
    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    effSoftDelete(effect);
    status->userWork = NULL;
    mp->statusFlags &= ~flag;
    return true;
}

bool fn_80155BC8(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    return updateCurse(status, iconPos, command, STATUS_SLOW, 3);
}

bool fn_80155D10(MarioStatus * status, s32 level)
{
    return clearStatusIcon(status, level, STATUS_SLOW);
}

void fn_80155DA0(MarioStatus * status)
{
    restoreStatusIcon(status, STATUS_SLOW, 19);
}

bool fn_80155DFC(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    return updateCurse(status, iconPos, command, STATUS_NO_SKILLS, 4);
}

bool fn_80155F44(MarioStatus * status, s32 level)
{
    return clearStatusIcon(status, level, STATUS_NO_SKILLS);
}

void fn_80155FD4(MarioStatus * status)
{
    restoreStatusIcon(status, STATUS_NO_SKILLS, 20);
}

bool fn_80156030(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    return updateCurse(status, iconPos, command, STATUS_NO_JUMP, 2);
}

bool fn_80156178(MarioStatus * status, s32 level)
{
    return clearStatusIcon(status, level, STATUS_NO_JUMP);
}

void fn_80156208(MarioStatus * status)
{
    restoreStatusIcon(status, STATUS_NO_JUMP, 18);
}

bool fn_80156264(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    return updateCurse(status, iconPos, command, STATUS_FLIPPED_CONTROLS, 1);
}

bool fn_801563AC(MarioStatus * status, s32 level)
{
    return clearStatusIcon(status, level, STATUS_FLIPPED_CONTROLS);
}

void fn_8015643C(MarioStatus * status)
{
    restoreStatusIcon(status, STATUS_FLIPPED_CONTROLS, 17);
}

bool fn_80156498(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    StatusEffectWork * work = (StatusEffectWork *) status->userWork;
    if (command == 1)
    {
        setBoostDuration(status, work->level);
        mp->statusFlags |= STATUS_HALF_DAMAGE;
        fn_8012C084();
    }
    else if (command == 2)
    {
        setBoostDuration(status, work->level);
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    mp->statusFlags &= ~STATUS_HALF_DAMAGE;
    fn_8012C0F0();
    return true;
}

bool fn_80156668(MarioStatus * status, s32 level)
{
    (void) status;
    MarioWork * mp = marioGetPtr();
    switch (level)
    {
        case 2:
        case 8:
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_HALF_DAMAGE;
            return true;
    }
    return false;
}

void fn_801566C8(MarioStatus * status)
{
    (void) status;
    MarioWork * mp = marioGetPtr();
    mp->statusFlags |= STATUS_HALF_DAMAGE;
}

bool fn_801566F4(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    StatusEffectWork * work = (StatusEffectWork *) status->userWork;
    if (command == 1)
    {
        setBoostDuration(status, work->level);
        mp->statusFlags |= STATUS_DOUBLE_ATTACK;
    }
    else if (command == 2)
    {
        setBoostDuration(status, work->level);
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    // Double attack leaves the effect pointer at the heap's initial NULL value.
    effSoftDelete(work->effect);
    mp->statusFlags &= ~STATUS_DOUBLE_ATTACK;
    return true;
}

bool fn_801568CC(MarioStatus * status, s32 level)
{
    (void) status;
    MarioWork * mp = marioGetPtr();
    switch (level)
    {
        case 2:
        case 8:
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_DOUBLE_ATTACK;
            return true;
    }
    return false;
}

void fn_8015692C(MarioStatus * status)
{
    (void) status;
    MarioWork * mp = marioGetPtr();
    mp->statusFlags |= STATUS_DOUBLE_ATTACK;
}

bool fn_80156958(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    StatusEffectWork * work = (StatusEffectWork *) status->userWork;
    if (command == 1)
    {
        setBoostDuration(status, work->level);
        work->effect = fn_800A84BC(0);
        mp->statusFlags |= STATUS_ELECTRIFIED;
    }
    else if (command == 2)
    {
        setBoostDuration(status, work->level);
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    effSoftDelete(work->effect);
    mp->statusFlags &= ~STATUS_ELECTRIFIED;
    return true;
}

bool fn_80156B3C(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    StatusEffectWork * work = (StatusEffectWork *) status->userWork;
    switch (level)
    {
        case 2:
        case 8:
            effSoftDelete(work->effect);
            // Fall through
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_ELECTRIFIED;
            return true;
    }
    return false;
}

void fn_80156BC0(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    StatusEffectWork * work = (StatusEffectWork *) status->userWork;
    work->effect = fn_800A84BC(0);
    mp->statusFlags |= STATUS_ELECTRIFIED;
}

void fn_80156C14(bool enable)
{
    if (marioGetPtr()->statusFlags & STATUS_ELECTRIFIED)
    {
        MarioStatus * status = findStatus(STATUS_ELECTRIFIED);
        if (status != NULL)
        {
            StatusEffectWork * work = (StatusEffectWork *) status->userWork;
            if (work->effect != NULL)
                fn_800A895C(work->effect, enable);
        }
    }
}

bool fn_80156C98(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    RegenWork * work = (RegenWork *) status->userWork;
    if (command == 1)
    {
        setRegenDuration(status, work->level);
        work->duration = status->timer;
        work->effect = fn_800A8314();
        mp->statusFlags |= STATUS_HP_REGEN;
    }
    else if (command == 2)
    {
        setRegenDuration(status, work->level);
        work->duration = status->timer;
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    f32 prev = status->timer;
    status->timer -= fn_801213F4();
    if ((s32) (work->duration - status->timer) % 180 == 0 && (s32) status->timer != (s32) prev)
    {
        pouchAddHp(1);
        Vec3 pos, offset;
        PSVECScale(&mp->gravUnitUp, &offset, fn_80130E40());
        PSVECAdd(&mp->position, &offset, &pos);
        fn_80091A1C(fn_800918E8(1, pos.x, pos.y, pos.z));
    }
    if (status->timer > 0.0f)
        return false;

    effSoftDelete(work->effect);
    mp->statusFlags &= ~STATUS_HP_REGEN;
    return true;
}

bool fn_80156F3C(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    RegenWork * work = (RegenWork *) status->userWork;
    switch (level)
    {
        case 2:
        case 8:
            effSoftDelete(work->effect);
            // Fall through
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_HP_REGEN;
            return true;
    }
    return false;
}

void fn_80156FC0(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    RegenWork * work = (RegenWork *) status->userWork;
    work->effect = fn_800A8314();
    mp->statusFlags |= STATUS_HP_REGEN;
}

void fn_80157010(f32 duration)
{
    MarioStatus * status = findStatus(STATUS_HP_REGEN);
    if (status != NULL)
    {
        RegenWork * work = (RegenWork *) status->userWork;
        work->duration = duration;
    }
}

s32 fn_80157074(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    MarioStatus * status = findStatus(STATUS_BARRIER);
    if (status != NULL)
    {
        BarrierWork * work = (BarrierWork *) status->userWork;
        work->offscreenId = offscreenNameToId(name);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801570F8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioStatus * status = findStatus(STATUS_BARRIER);
    if (status != NULL)
    {
        BarrierWork * work = (BarrierWork *) status->userWork;
        work->offscreenId = -1;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80157158(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioStatus * status = findStatus(STATUS_BARRIER);
    if (status != NULL)
    {
        BarrierWork * work = (BarrierWork *) status->userWork;
        work->unknown_0x14 = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801571B8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    spmarioSystemLevel(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

static const char barrierPaper[] = "OFF_d_bom_ver2";
static const char barrierImage[] = "mroBarrierImg";
static const char barrierOffscreen[] = "mroBarrierOfs";
static const char barrierBreakSound[] = "SFX_I_BARRIER_BREAK1";

static EVT_BEGIN(barrierBreak)
    USER_FUNC(evt_mario_ctrl_onoff, 0)
    USER_FUNC(evt_mario_key_off_immediate)
    USER_FUNC(fn_801571B8, 1)
    USER_FUNC(evt_mario_adjust_move_dir)
    USER_FUNC(evt_paper_entry, PTR(barrierPaper))
    USER_FUNC(evt_img_entry, PTR(barrierImage))
    USER_FUNC(evt_img_set_paper, PTR(barrierImage), PTR(barrierPaper))
    USER_FUNC(evt_offscreen_entry, PTR(barrierOffscreen))
    USER_FUNC(fn_80157074, PTR(barrierOffscreen))
    USER_FUNC(evt_offscreen_get_boundingbox2, PTR(barrierOffscreen), LW(10), LW(11), LW(12), LW(13))
    SET(LF(0), 0)
    IF_EQUAL(LW(12), 0)
        IF_EQUAL(LW(13), 0)
            SET(LF(0), 1)
        END_IF()
    END_IF()
    USER_FUNC(fn_80157158)
    IF_EQUAL(LF(0), 0)
        USER_FUNC(evt_mario_get_pos, LW(0), LW(1), LW(2))
        USER_FUNC(evt_snd_sfxon_3d, PTR(barrierBreakSound), LW(0), LW(1), LW(2))
        USER_FUNC(evt_img_alloc_capture, PTR(barrierImage), 0, PTR(barrierOffscreen), 1,
                  LW(10), LW(11), LW(12), LW(13))
        USER_FUNC(evt_img_clear_virtual_space, PTR(barrierImage))
        USER_FUNC(evt_img_set_paper_anim, PTR(barrierImage), PTR("A_1"))
        USER_FUNC(evt_img_wait_animend, PTR(barrierImage))
    END_IF()
    USER_FUNC(fn_801570F8, PTR(barrierOffscreen))
    USER_FUNC(evt_img_release, PTR(barrierImage))
    USER_FUNC(evt_offscreen_delete, PTR(barrierOffscreen))
    USER_FUNC(evt_paper_delete, PTR(barrierPaper))
    USER_FUNC(fn_801571B8, 0)
    USER_FUNC(evt_mario_key_on)
    USER_FUNC(evt_mario_ctrl_onoff, 1)
    RETURN()
EVT_END()

bool fn_801571E8(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    BarrierWork * work = (BarrierWork *) status->userWork;
    if (command == 1)
    {
        setBarrierDuration(status, work->level);
        work->angle = 0.0f;
        work->state = 0;
        work->eventId = 0;
        work->offscreenId = -1;
        work->unknown_0x14 = 1;
        mp->statusFlags |= STATUS_BARRIER;
    }
    else if (command == 2)
    {
        setBarrierDuration(status, work->level);
    }

    switch (work->state)
    {
        case 0:
            work->angle = reviseAngle(3.0f * fn_801213F4() + work->angle);
            if (marioKeyOffChk() || marioCtrlOffChk() || !fn_801557B4())
                break;
            status->timer -= fn_801213F4();
            if (status->timer > 0.0f)
                break;
            work->state++;
            // Fall through
        case 1:
            work->eventId = evtEntryType(barrierBreak, 0, 0, 0)->id;
            work->state++;
            break;
        case 2:
            if (!evtCheckID(work->eventId))
            {
                mp->statusFlags &= ~STATUS_BARRIER;
                return true;
            }
            break;
    }
    if (work->state > 0 || work->unknown_0x18 || (!marioKeyOffChk() && !marioCtrlOffChk()))
        fn_80157BE8(status);
    return false;
}

bool fn_80157438(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    BarrierWork * work = (BarrierWork *) status->userWork;
    switch (level)
    {
        case 2:
        case 8:
            if (work->state <= 0)
            {
                mp->statusFlags &= ~STATUS_BARRIER;
                return true;
            }
            break;
        case 6:
            if (work->state > 0)
            {
                mp->statusFlags &= ~STATUS_BARRIER;
                return true;
            }
            break;
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_BARRIER;
            return true;
    }
    return false;
}

void fn_801574FC(MarioStatus * status)
{
    (void) status;
    marioGetPtr()->statusFlags |= STATUS_BARRIER;
}

static Vec3 barrierVertices[] = {
    {-0.5f, 1.0f, -0.5f}, {0.5f, 1.0f, -0.5f}, {0.5f, 0.0f, -0.5f}, {-0.5f, 0.0f, -0.5f},
    {-0.5f, 1.0f,  0.5f}, {0.5f, 1.0f,  0.5f}, {0.5f, 0.0f,  0.5f}, {-0.5f, 0.0f,  0.5f}
};

// Hue wraps at 256 after adding the height offset.
static inline void barrierVertex(const Vec3 * vertex, GXColor * hsv, u32 hue)
{
    hsv->r = (u8) (s32) (64.0f * vertex->y + hue);
    GXColor rgba = HSV2RGB(*hsv);
    GXPosition3f32(vertex->x, vertex->y, vertex->z);
    GXColor4u8(rgba.r, rgba.g, rgba.b, rgba.a);
}

void fn_80157528(s32 first, s32 second, u32 hue)
{
    GXColor hsv = {0, 170, 255, 255};
    barrierVertex(&barrierVertices[first], &hsv, hue);
    barrierVertex(&barrierVertices[second], &hsv, hue);
}

void fn_801576B0(s32 cameraId, void * param)
{
    u32 hue;
    MarioWork * mp = marioGetPtr();
    MarioStatus * status = (MarioStatus *) param;
    BarrierWork * work = (BarrierWork *) status->userWork;
    CamEntry * cam = camGetPtr(cameraId);
    if (mp->statusFlags & STATUS_BARRIER)
    {
        f32 width = fn_80157D20();
        f32 height = fn_80157D94();

        // The edges use their own colors until the barrier starts to end, then one plain color.
        GXSetNumChans(1);
        GXColorSrc source = work->state == 0 ? GX_SRC_VTX : GX_SRC_REG;
        GXSetChanCtrl(GX_COLOR0A0, false, source, source, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        if (!strncmp(gp->mapName, "ls", 2))
            GXSetChanMatColor(GX_COLOR0A0, (GXColor) {255, 255, 255, 255});
        else
            GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 255});
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetCullMode(GX_CULL_NONE);

        Mtx34 model, scale, rotation, translation;
        Vec3 pos, offset;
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
        PSMTXScale(scale, width, height, width);
        PSMTXConcat(model, scale, model);
        PSMTXRotAxisRad(rotation, &mp->gravUnitUp, DEG_TO_RAD(work->angle));
        PSMTXConcat(rotation, model, model);
        PSVECScale(&mp->gravUnitUp, &offset, 1.0f);
        PSVECAdd(&mp->position, &offset, &pos);
        PSMTXTrans(translation, pos.x, pos.y, pos.z);
        PSMTXConcat(translation, model, model);

        if (mp->dispFlags & 0x40)
        {
            // The player matrix already includes the character scale.
            PSMTXCopy(mp->unknown_0x130c, model);
            PSMTXScale(scale, width / (mp->scale.x * marioGetScale()),
                       height / (mp->scale.y * marioGetScale()),
                       width / (mp->scale.x * marioGetScale()));
            PSMTXConcat(model, scale, model);
            PSMTXConcat(model, rotation, model);
        }
        PSMTXConcat(cam->viewMtx, model, model);
        GXLoadPosMtxImm(model, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);

        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetLineWidth(12, 0);

        hue = gp->frameCounter & 0xff;
        GXBegin(GX_LINES, GX_VTXFMT0, 24);
        fn_80157528(0, 1, hue);
        fn_80157528(1, 2, hue);
        fn_80157528(2, 3, hue);
        fn_80157528(3, 0, hue);
        fn_80157528(0, 4, hue);
        fn_80157528(3, 7, hue);
        fn_80157528(1, 5, hue);
        fn_80157528(2, 6, hue);
        fn_80157528(4, 5, hue);
        fn_80157528(5, 6, hue);
        fn_80157528(6, 7, hue);
        fn_80157528(7, 4, hue);
        fn_80157B50();
    }
}

void fn_80157B50()
{
}

void fn_80157B54(s32 cameraId, void * param)
{
    marioGetPtr();
    MarioStatus * status = (MarioStatus *) param;
    BarrierWork * work = (BarrierWork *) status->userWork;
    if (work->offscreenId != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_801576B0(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(work->offscreenId, left, top, right, bottom);
    }
}

void fn_80157BE8(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    BarrierWork * work = (BarrierWork *) status->userWork;
    bool show = true;
    Vec3 pos;
    pos.x = mp->position.x;
    pos.y = mp->position.y;
    pos.z = mp->position.z;
    PSMTX44MultVec(camGetPtr(mp->camId)->projMtx, &pos, &pos);
    f32 depth = 5000.0f * pos.z + 5000.0f;
    if (depth < 0.0f)
        depth = 0.0f;
    else if (depth > 10000.0f)
        depth = 10000.0f;
    depth *= -1.0f;

    if ((mp->dispFlags & MARIO_DISP_FLAG_INVISIBLE) && !(mp->dispFlags & MARIO_DISP_FLAG_CAM_ID))
        show = false;
    if (work->unknown_0x14 != 0 && show)
        dispEntry(mp->camId, 7, depth, fn_801576B0, status);
    if (work->offscreenId != -1)
        dispEntry(CAM_ID_1, 7, depth, fn_80157B54, status);
}

f32 fn_80157D20()
{
    MarioWork * mp = marioGetPtr();
    f32 size;
    if ((mp->flags & MARIO_FLAG_BG_MODE) || (mp->miscFlags & 0x4000))
        size = 2.0f + fn_80131090();
    else
        size = 10.0f + fn_80131090();
    if (!(mp->miscFlags & 0x4000))
        size *= mp->scale.x;
    return size;
}

f32 fn_80157D94()
{
    MarioWork * mp = marioGetPtr();
    f32 offset[] = {6.0f, 8.0f, 22.0f, 5.0f};
    f32 size;
    if ((mp->flags & MARIO_FLAG_BG_MODE) || (mp->miscFlags & 0x4000))
        size = 2.0f + fn_801311E0();
    else
        size = offset[mp->character] + fn_801311E0();
    if (!(mp->miscFlags & 0x4000))
        size *= mp->scale.y;
    return size;
}

BOOL fn_80157E3C()
{
    return (marioGetPtr()->statusFlags & 0x200) != 0;
}

s32 fn_80157E64()
{
    if (!(marioGetPtr()->statusFlags & STATUS_BARRIER))
        return false;
    MarioStatus * status = findStatus(STATUS_BARRIER);
    if (status == NULL)
        return false;
    BarrierWork * work = (BarrierWork *) status->userWork;
    if (work->eventId == 0)
        return false;
    return evtCheckID(work->eventId) != 0;
}

void fn_80157EFC(bool enable)
{
    if (marioGetPtr()->statusFlags & STATUS_BARRIER)
    {
        MarioStatus * status = findStatus(STATUS_BARRIER);
        if (status != NULL)
        {
            BarrierWork * work = (BarrierWork *) status->userWork;
            work->unknown_0x18 = enable;
        }
    }
}

bool fn_80157F70(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    if (command == 1)
    {
        status->timer = 2400.0f;
        gp->gameSpeed = 2.0f;
        status->userWork = fn_800AFBD4(4);
        mp->statusFlags |= STATUS_FAST_FLOWER;
        marioEffectFlagOn(4);
    }
    else if (command == 2)
    {
        status->timer = 2400.0f;
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    gp->gameSpeed = 1.0f;
    effSoftDelete((EffEntry *) status->userWork);
    status->userWork = NULL;
    mp->statusFlags &= ~STATUS_FAST_FLOWER;
    marioEffectFlagOff(4);
    return true;
}

bool fn_80158090(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    switch (level)
    {
        case 2:
        case 3:
        case 6:
        case 8:
            effSoftDelete((EffEntry *) status->userWork);
            gp->gameSpeed = 1.0f;
            // Fall through
        case 7:
        case 9:
            status->userWork = NULL;
            mp->statusFlags &= ~STATUS_FAST_FLOWER;
            marioEffectFlagOff(4);
            return true;
    }
    return false;
}

void fn_80158148(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    status->userWork = fn_800AFBD4(4);
    gp->gameSpeed = 2.0f;
    mp->statusFlags |= STATUS_FAST_FLOWER;
}

bool fn_801581A4(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    if (command == 1)
    {
        status->timer = 600.0f;
        gp->gameSpeed = 0.5f;
        status->userWork = fn_800AFBD4(3);
        mp->statusFlags |= STATUS_SLOW_FLOWER;
        marioEffectFlagOn(8);
    }
    else if (command == 2)
    {
        status->timer = 600.0f;
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    gp->gameSpeed = 1.0f;
    effSoftDelete((EffEntry *) status->userWork);
    status->userWork = NULL;
    mp->statusFlags &= ~STATUS_SLOW_FLOWER;
    marioEffectFlagOff(8);
    return true;
}

bool fn_801582C4(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    switch (level)
    {
        case 2:
        case 3:
        case 6:
        case 8:
            effSoftDelete((EffEntry *) status->userWork);
            gp->gameSpeed = 1.0f;
            // Fall through
        case 7:
        case 9:
            status->userWork = NULL;
            mp->statusFlags &= ~STATUS_SLOW_FLOWER;
            marioEffectFlagOff(8);
            return true;
    }
    return false;
}

void fn_8015837C(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    status->userWork = fn_800AFBD4(3);
    gp->gameSpeed = 0.5f;
    mp->statusFlags |= STATUS_SLOW_FLOWER;
}

bool fn_801583D8(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    if (command == 1)
    {
        status->timer = 600.0f;
        EffEntry * effect = fn_800AFBD4(2);
        fn_800AFCD0(effect);
        status->userWork = effect;
        mp->statusFlags |= STATUS_COIN_FLOWER;
        itemCoinRainInit();
    }
    else if (command == 2)
    {
        status->timer = 600.0f;
    }

    if (marioKeyOffChk() || marioCtrlOffChk())
        return false;
    if (!fn_801557B4())
        return false;
    status->timer -= fn_801213F4();
    if (status->timer > 0.0f)
        return false;

    effSoftDelete((EffEntry *) status->userWork);
    status->userWork = NULL;
    mp->statusFlags &= ~STATUS_COIN_FLOWER;
    itemCoinRainEnd();
    return true;
}

bool fn_801584E0(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    switch (level)
    {
        case 2:
        case 3:
        case 8:
            effSoftDelete((EffEntry *) status->userWork);
            // Fall through
        case 7:
        case 9:
            status->userWork = NULL;
            mp->statusFlags &= ~STATUS_COIN_FLOWER;
            itemCoinRainEnd();
            return true;
    }
    return false;
}

void fn_8015857C(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    EffEntry * effect = fn_800AFBD4(2);
    fn_800AFCD0(effect);
    status->userWork = effect;
    mp->statusFlags |= STATUS_COIN_FLOWER;
    itemCoinRainInit();
}

// The two callers select a player model before requesting its Pal Pill poses.
MarioExtPose * fn_801585E0(PlayerCharacter character)
{
    marioGetPtr();
    MarioExtPose * poses = (MarioExtPose *) __memAlloc(HEAP_MAP, 45 * sizeof(MarioExtPose));
    const char * group;
    switch (character)
    {
        case PLAYER_MARIO:
            group = "p_dot_mario";
            break;
        case PLAYER_PEACH:
            group = "p_dot_peach";
            break;
        case PLAYER_BOWSER:
            group = "p_dot_kuppa";
            break;
        case PLAYER_LUIGI:
            group = "p_dot_luigi";
            break;
    }

    const char * anim;
    s32 index = 0;
    s32 i, frame, frames;
    for (i = 0; i < MARIO_BUNSHIN_POSE_MAX; i++)
    {
        switch (i)
        {
            case 0:
                anim = character == PLAYER_MARIO ? "Dot_mario_S_1" : "S_1";
                frames = 1;
                break;
            case 1:
                anim = character == PLAYER_MARIO ? "Dot_mario_W_1" : "W_1";
                frames = 24;
                break;
            case 2:
                anim = character == PLAYER_MARIO ? "Dot_mario_R_1" : "R_1";
                frames = 16;
                break;
            case 3:
                anim = character == PLAYER_MARIO ? "Dot_mario_J_1" : "J_1";
                frames = 1;
                break;
            case 4:
                anim = character == PLAYER_MARIO ? "Dot_mario_Z_2" : "Z_2";
                frames = 1;
                break;
            case 5:
                if (character == PLAYER_MARIO)
                    anim = "Dot_mario_Y_2";
                else if (character == PLAYER_LUIGI)
                    anim = "Y_1";
                else
                    anim = "Y_2";
                frames = 1;
                break;
        }
        for (frame = 0; frame < frames; frame++, index++)
        {
            poses[index].group = group;
            poses[index].anim = anim;
            poses[index].unknown_0x8 = (f32) frame;
        }
    }
    poses[index].group = NULL;
    poses[index].anim = NULL;
    poses[index].unknown_0x8 = 0.0f;
    return poses;
}

void fn_80158998(s32 id)
{
    PalPill * pal = getPalPillsWork()->entries;
    MarioExtPart * part = fn_80151E50(id);
    s32 count = fn_80151ED0(id);
    for (s32 i = 0; i < count; i++, part++, pal++)
    {
        part->flags = 0;
        (*part->matrix)[0][0] = (*part->matrix)[1][1] = (*part->matrix)[2][2] = 1.0f;
        (*part->matrix)[0][3] = pal->position.x;
        (*part->matrix)[1][3] = pal->position.y;
        (*part->matrix)[2][3] = pal->position.z;
        part->textureId = 0;
    }
}

void fn_80158D18()
{
    u32 flag2d = marioCheck3d() ? 0UL : 1UL;
    PalPillsWork * work = getPalPillsWork();
    PalPill * pal = work->entries;
    MarioExtPart * part = fn_80151E50(work->extId);
    s32 count = fn_80151ED0(work->extId);
    for (s32 i = 0; i < count; i++, part++, pal++)
    {
        (*part->matrix)[0][3] = pal->position.x;
        (*part->matrix)[1][3] = pal->position.y;
        (*part->matrix)[2][3] = pal->position.z;
        part->textureId = pal->textureId;
        part->angle = pal->angle;
        part->flags &= ~1;
        if (pal->flags & 4)
            part->flags |= flag2d;
    }
}

void fn_80158E28(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        PalPill * pal = work->entries;
        fn_801529EC(work->extId);
        fn_80152A44(work->extId);
        fn_80152B34(work->extId);
        fn_80152CB0(work->extId);
        for (s32 i = 0; i < work->count; i++, pal++)
        {
            if (pal->flags & 1)
                fn_80152898(work->extId, i);
        }
        fn_80152CAC(work->extId);
    }
}

void fn_80158F04()
{
    dispEntry(CAM_ID_3D, 7, 0.0f, fn_80158E28, NULL);
}

void fn_80158F20(PalPillsWork * work)
{
    MarioWork * mp = marioGetPtr();
    PalPill * pal;
    s32 count = work->count;
    pal = work->entries;
    marioGetWalkSpd();
    f32 dash = marioGetDashSpd();
    for (s32 i = 0; i < count; i++, pal++)
    {
        pal->next = NULL;
        pal->prev = NULL;
        pal->older.x = pal->previous.x;
        pal->older.y = pal->previous.y;
        pal->older.z = pal->previous.z;
        pal->previous.x = pal->position.x;
        pal->previous.y = pal->position.y;
        pal->previous.z = pal->position.z;
        if (!(pal->flags & 1) || (pal->flags & 4))
            continue;
        if (pal->flags & 0x40)
        {
            pal->speed = 0.0f;
            continue;
        }

        Vec3 pos, target;
        if (pal->flags & 0x80)
        {
            PSVECAdd(&mp->position, &pal->alternateOffset, &target);
            pal->flags &= ~8;
        }
        else
            PSVECAdd(&mp->position, &pal->offset, &target);
        pos.x = pal->position.x;
        pos.y = pal->position.y;
        pos.z = pal->position.z;
        target.y = pos.y;

        // Flag 8 is set while it rests at its place.
        f32 distance = PSVECDistance(&target, &pos);
        f32 speed;
        if (pal->flags & 8)
        {
            if (distance >= 10.0f)
            {
                pal->flags &= ~8;
                speed = dash * fn_801213F4();
            }
            else
                speed = 0.0f;
        }
        else if (distance > dash)
            speed = dash * fn_801213F4();
        else if (distance > 0.1f)
        {
            speed = distance;
            if (mp->xzSpeed == 0.0f)
                pal->flags |= 8;
        }
        else
        {
            pal->position.x = target.x;
            pal->position.y = target.y;
            pal->position.z = target.z;
            speed = 0.0f;
            if (mp->xzSpeed == 0.0f)
                pal->flags |= 8;
        }
        pal->speed = speed;
        if (speed > 0.0f)
            pal->direction = angleABf(pal->position.x, pal->position.z, target.x, target.z);
    }
}

// Link nearby copies before checking collisions.
void fn_80159150(PalPillsWork * work)
{
    s32 count = work->count;
    PalPill * pal = work->entries;
    for (s32 i = 0; i < count; i++, pal++)
    {
        if (!(pal->flags & 1) || (pal->flags & 4) || pal->prev != NULL || pal->next != NULL)
            continue;

        u32 falling = pal->flags & 0x20;
        PalPill * other = work->entries;
        for (s32 j = 0; j < count; j++, other++)
        {
            if (i == j)
                continue;
            if (!(other->flags & 1) || (other->flags & 4) || other->prev != NULL ||
                other->next != NULL)
                continue;
            if (fabsf(pal->position.y - other->position.y) > 5.0f)
                continue;
            f32 dx = other->position.x - pal->position.x;
            f32 dz = other->position.z - pal->position.z;
            if (sqrtf(dx * dx + dz * dz) > 30.0f)
                continue;
            if (falling != (other->flags & 0x20))
                continue;

            // US0 leaves the previous link of the old head unchanged.
            other->next = pal->next;
            other->prev = pal;
            pal->next = other;
        }
    }
}
// Moves the copies and chooses their pose: 0 at rest, 1 walk, 2 dash, 4 turning.
void fn_801592B0(PalPillsWork * work)
{
    MarioWork * mp = marioGetPtr();
    f32 threshold = 0.5f + marioGetWalkSpd();
    PalPill * pal = work->entries;
    for (s32 i = 0; i < work->count; i++, pal++)
    {
        if (!(pal->flags & 1) || (pal->flags & 4))
            continue;

        s32 pose;
        if (pal->speed > 0.0f)
        {
            if (pal->speed > threshold)
                pose = 2;
            else
                pose = 1;

            if (pal->turnTimer > 0.0f)
            {
                pal->turnTimer -= fn_801213F4();
                if (pal->turnTimer <= 0.0f)
                {
                    pal->turnTimer = 0.0f;
                    pal->angle = pal->targetAngle;
                }
                else
                    pose = 4;
            }

            Vec3 pos;
            pos.x = pal->position.x;
            pos.y = pal->position.y;
            pos.z = pal->position.z;
            bool moved = true;
            pal->hit = fn_8013E554(pal, &pos, pal->speed, pal->direction);
            if (PSVECDistance(&pal->position, &pos) < 0.1f)
                moved = false;
            pal->position.x = pos.x;
            pal->position.y = pos.y;
            pal->position.z = pos.z;

            if (pal->flags & 0x180)
                pal->angle = pal->targetAngle = mp->dispDirectionTarget;
            else if (!(pal->flags & 0x30))
            {
                f32 direction = fn_8014F9F4(pal->direction - mp->unknown_0x170);
                if (direction >= 190.0f && direction <= 350.0f)
                {
                    if (pal->turnTimer <= 0.0f && pal->angle == 180.0f)
                    {
                        pal->turnTimer = 5.0f;
                        pal->targetAngle = 0.0f;
                    }
                    else if (pal->turnTimer <= 0.0f)
                        pal->targetAngle = pal->angle = 0.0f;
                }
                else if (direction >= 10.0f && direction <= 170.0f)
                {
                    if (pal->turnTimer <= 0.0f && pal->angle == 0.0f)
                    {
                        pal->turnTimer = 5.0f;
                        pal->targetAngle = 180.0f;
                    }
                    else if (pal->turnTimer <= 0.0f)
                        pal->targetAngle = pal->angle = 180.0f;
                }
                if (!moved && pose != 4)
                    pose = 0;
            }
        }
        else
            pose = 0;

        if (!(pal->flags & 0x30))
            fn_8015A20C(pal, pose);
    }
}

void fn_80159604(PalPillsWork * work)
{
    PalPill * pal = work->entries;
    s32 count = work->count;
    for (s32 i = 0; i < count; i++, pal++)
    {
        if (!(pal->flags & 1))
            continue;
        if (pal->flags & 0x40)
            pal->position.y -= 0.4f * fn_801213F4();
        else if (pal->flags & 0x10)
        {
            pal->position.y += pal->jump.speedY;
            if (pal->jump.jumpFallPhase >= pal->jump.maxJumpFallPhase)
            {
                pal->flags &= ~0x10;
                pal->flags |= 0x20;
                fn_80144570(pal);
            }
        }
        else if (pal->flags & 0x20)
            pal->position.y += pal->jump.speedY;
    }
}

// Makes the copies jump once the countdown started by fn_8015A488 has ended.
void fn_801596F4(PalPillsWork * work)
{
    PalPill * pal = work->entries;
    if (work->jumpDelay <= 0.0f)
        return;
    work->jumpDelay -= fn_801213F4();
    if (work->jumpDelay > 0.0f)
        return;

    work->jumpDelay = 0.0f;
    for (s32 i = 0; i < work->count; i++, pal++)
    {
        if (!(pal->flags & 1) || (pal->flags & 0x40) || (pal->flags & 0x30))
            continue;
        fn_8015A20C(pal, 3);
        fn_80144478(pal);
        pal->previousPosition.x = pal->position.x;
        pal->previousPosition.y = pal->position.y;
        pal->previousPosition.z = pal->position.z;
        pal->flags |= 0x10;
        pal->flags &= ~0x20;
        spsndSFXOn_3D("SFX_I_BUNSIN_JUMP1", &pal->position);
    }
}

static s32 palPillFrames[] = {0, 1, 25, 41, 42, 43, 43};

static inline void palPillEffect(PalPill * pal, f32 height)
{
    fn_800C7B40(0, pal->position.x, pal->position.y + height, pal->position.z, 1.0f);
}

bool fn_80159800(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    PalPillsWork * work = (PalPillsWork *) status->userWork;
    if (command == 1)
    {
        f32 height;
        switch ((PlayerCharacter) mp->character)
        {
            case PLAYER_MARIO:
            case PLAYER_LUIGI:
                height = 10.0f;
                break;
            case PLAYER_PEACH:
            case PLAYER_BOWSER:
                height = 12.5f;
                break;
        }

        work->jumpDelay = 0.0f;
        // US0 clears only the first word before setting the flags for each copy.
        memset(work->entries, 0, sizeof(work->entries[0].flags));
        s32 ringSize = 8;
        if (work->count < ringSize)
            ringSize = work->count;
        f32 step = 360.0f / ringSize;
        f32 radius = 40.0f;
        f32 angle = 90.0f;
        s32 onRing = 0;
        PalPill * pal = work->entries;
        for (s32 i = 0; i < work->count; i++, pal++)
        {
            pal->flags = 1;
            f32 x, z;
            sincosf(angle, &x, &z);
            pal->offset = (Vec3) {x * radius, 0.0f, z * radius};
            pal->alternateOffset = (Vec3) {x * 20.0f, 0.0f, z * 20.0f};

            Vec3 start, dir;
            start = (Vec3) {mp->position.x, mp->position.y, mp->position.z};
            dir = (Vec3) {x, 0.0f, z};
            Vec3 point;
            f32 distance = radius;
            if (fn_80132584(&start, &dir, &point, NULL, &distance))
            {
                x *= distance - 10.0f;
                z *= distance - 10.0f;
            }
            else
            {
                x *= radius;
                z *= radius;
            }
            pal->position.x = mp->position.x + x;
            pal->position.y = mp->position.y;
            pal->position.z = mp->position.z + z;
            pal->previous.x = pal->position.x;
            pal->previous.y = pal->position.y;
            pal->previous.z = pal->position.z;
            pal->older.x = pal->position.x;
            pal->older.y = pal->position.y;
            pal->older.z = pal->position.z;
            pal->floor = NULL;
            pal->hit = NULL;
            pal->angle = mp->dispDirectionTarget;
            palPillEffect(pal, height);
            angle = reviseAngle(angle + step);
            if (++onRing >= ringSize && i < work->count - 1)
            {
                ringSize += 4;
                onRing = 0;
                s32 remaining = work->count - i - 1;
                if (remaining < ringSize)
                    step = 360.0f / remaining;
                else
                    step = 360.0f / ringSize;
                radius += 20.0f;
            }
        }

        const char * group;
        switch ((PlayerCharacter) mp->character)
        {
            case PLAYER_MARIO:
                group = "p_dot_mario";
                break;
            case PLAYER_PEACH:
                group = "p_dot_peach";
                break;
            case PLAYER_BOWSER:
                group = "p_dot_kuppa";
                break;
            case PLAYER_LUIGI:
                group = "p_dot_luigi";
                break;
        }
        work->character = mp->character;
        work->poses = fn_801585E0((PlayerCharacter) work->character);
        work->animPoseId = animPoseEntry(group, 0);
        work->extId = fn_80151F50(work->count, work->poses, fn_80158998, fn_80158D18, fn_80158F04);
        spsndSFXOn_3D("SFX_I_BUNSIN_APPEAR1", &mp->position);
        mp->statusFlags |= STATUS_PAL_PILLS;
    }
    else if (command == 2)
    {
        f32 height = 0.0f;
        switch (mp->character)
        {
            case PLAYER_MARIO:
            case PLAYER_LUIGI:
                height = 10.0f;
                break;
            case PLAYER_PEACH:
            case PLAYER_BOWSER:
                height = 12.5f;
                break;
        }
        PalPill * pal = work->entries;
        for (s32 i = 0; i < work->count; i++, pal++)
        {
            if (!(pal->flags & 1))
            {
                pal->flags = 1;
                PSVECAdd(&mp->position, &pal->offset, &pal->position);
                pal->previous.x = pal->position.x;
                pal->previous.y = pal->position.y;
                pal->previous.z = pal->position.z;
                pal->older.x = pal->position.x;
                pal->older.y = pal->position.y;
                pal->older.z = pal->position.z;
                pal->angle = mp->dispDirectionTarget;
                marioClearJumpPara(&pal->jump);
                palPillEffect(pal, height);
            }
        }
        spsndSFXOn_3D("SFX_I_BUNSIN_APPEAR1", &mp->position);
    }

    if (spmarioGetSystemLevel() != 0)
        return false;
    fn_80158F20(work);
    fn_80159150(work);
    fn_801596F4(work);
    fn_801446A8(work);
    fn_801592B0(work);
    fn_8013E140(work);
    fn_8013DB34(work);
    fn_80159604(work);

    bool locked = marioKeyOffChk() || marioCtrlOffChk();
    PalPill * pal = work->entries;
    s32 active = 0;
    for (s32 i = 0; i < work->count; i++, pal++)
    {
        if (!(pal->flags & 1))
            continue;
        if ((pal->flags & 0x180) && !locked)
            pal->flags &= ~0x180;
        if (seqGetSeq() == SEQ_GAME && !locked)
        {
            Vec3 pos = pal->position;
            f32 x, y, z;
            marioGetScreenPos(&pos, &x, &y, &z);
            if (x < -912.0f || x > 1520.0f || y < -720.0f || y > 1200.0f)
            {
                pal->flags &= ~5;
                continue;
            }
        }
        active++;
        if (!(pal->flags & 4) && pal->floor != NULL)
        {
            if (fn_801213BC(pal->floor) == 2)
            {
                pal->flags &= ~5;
                pal->flags &= ~0x40;
                continue;
            }
            if (hitGetAttr(pal->floor) & 0x4000000)
            {
                pal->flags |= 0x40;
                pal->flags &= ~0x30;
            }
        }

        if (pal->flags & 0x10000)
        {
            pal->flags &= ~0x10000;
            pal->firstFrame = pal->textureId = palPillFrames[pal->state];
            pal->endFrame = palPillFrames[pal->state + 1];
        }
        if (++pal->textureId >= pal->endFrame)
            pal->textureId = pal->firstFrame;
    }
    if (active == 0)
    {
        if (work->poses != NULL)
        {
            __memFree(HEAP_MAP, work->poses);
            work->poses = NULL;
        }
        animPoseRelease(work->animPoseId);
        fn_801524F8(work->extId);
        mp->statusFlags &= ~STATUS_PAL_PILLS;
        return true;
    }
    return false;
}

bool fn_80159FAC(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    PalPillsWork * work = (PalPillsWork *) status->userWork;
    switch (level)
    {
        case 6:
        {
            PalPill * pal = work->entries;
            for (s32 i = 0; i < work->count; i++, pal++)
            {
                if (pal->flags & 1)
                {
                    if (pal->flags & 4)
                        pal->flags = 0;
                    else
                    {
                        pal->flags &= ~0x30;
                        pal->flags &= ~1;
                        pal->flags |= 2;
                    }
                }
            }
            break;
        }
        case 8:
            if (work->poses != NULL)
            {
                __memFree(HEAP_MAP, work->poses);
                work->poses = NULL;
            }
            animPoseRelease(work->animPoseId);
            fn_801524F8(work->extId);
            // Fall through
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_PAL_PILLS;
            return true;
    }
    return false;
}

void fn_8015A0B4(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    PalPillsWork * work = (PalPillsWork *) status->userWork;
    PalPill * pal = work->entries;
    for (s32 i = 0; i < work->count; i++, pal++)
    {
        if (pal->flags & 2)
            pal->flags = 1;
    }
    work->jumpDelay = 0.0f;

    const char * group;
    switch (work->character)
    {
        case PLAYER_MARIO:
            group = "p_dot_mario";
            break;
        case PLAYER_PEACH:
            group = "p_dot_peach";
            break;
        case PLAYER_BOWSER:
            group = "p_dot_kuppa";
            break;
        case PLAYER_LUIGI:
            group = "p_dot_luigi";
            break;
        default:
            SPM_ASSERT_(3720, 0, "分身の再エントリに失敗しました")
    }
    work->poses = fn_801585E0((PlayerCharacter) work->character);
    work->animPoseId = animPoseEntry(group, 0);
    work->extId = fn_80151F50(work->count, work->poses, fn_80158998, fn_80158D18,
                              fn_80158F04);
    mp->statusFlags |= STATUS_PAL_PILLS;
}
void fn_8015A20C(PalPill * pal, s32 pose)
{
    SPM_ASSERT_NM_(3738, pose >= 0 && pose < MARIO_BUNSHIN_POSE_MAX)
    if ((pal->flags & 1) && pal->state != pose)
    {
        pal->state = pose;
        pal->flags |= 0x10000;
    }
}
s32 fn_8015A298(PalPill * pal)
{
    pal->flags |= 0x14;
    pal->flags &= ~0x20;
    fn_8014463C(pal);
    fn_8015A20C(pal, 5);
    spsndSFXOn_3D("SFX_I_BUNSIN_DEAD1", &pal->position);
    return 1;
}

PalPill * fn_8015A314(s32 * count)
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        *count = work->count;
        return work->entries;
    }
    *count = 0;
    return NULL;
}

void fn_8015A3A0(PalPill * pal)
{
    if (!(pal->flags & 1) || (pal->flags & 6))
        return;
    pal->previousPosition.x = pal->position.x;
    pal->previousPosition.y = pal->position.y;
    pal->previousPosition.z = pal->position.z;
    pal->flags |= 0x10;
    pal->flags &= ~0x20;
    fn_8015A20C(pal, 3);
    if (pal->speed < 0.5f + marioGetPtr()->walkSpeed)
        fn_80144318(&pal->jump, lbl_803E7448[0][JUMP_SPEED], lbl_803E7448[0][JUMP_ACCEL],
                    lbl_803E7448[0][JUMP_PARAM3], lbl_803E7448[0][JUMP_PARAM4]);
    else
        fn_80144318(&pal->jump, lbl_803E7448[0][FAST_JUMP_SPEED],
                    lbl_803E7448[0][FAST_JUMP_ACCEL], lbl_803E7448[0][FAST_JUMP_PARAM3],
                    lbl_803E7448[0][FAST_JUMP_PARAM4]);
}

void fn_8015A488()
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL && work->jumpDelay <= 0.0f)
        work->jumpDelay = 4.7999997f; // US0 stores the float immediately below 4.8f.
}

void fn_8015A508(f32 x, f32 y, f32 z)
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        PalPill * pal = work->entries;
        for (s32 i = 0; i < work->count; i++, pal++)
        {
            if (pal->flags & 1)
            {
                pal->position.x = x;
                pal->position.y = y;
                pal->position.z = z;
            }
        }
    }
}

void fn_8015A5C8(BOOL enable)
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        PalPill * pal = work->entries;
        for (s32 i = 0; i < work->count; i++, pal++)
        {
            if ((pal->flags & 1) && !(pal->flags & 4))
            {
                if (enable)
                {
                    pal->flags |= 0x80;
                    pal->flags &= ~0x100;
                }
                else
                {
                    pal->flags &= ~0x80;
                    pal->flags |= 0x100;
                }
            }
        }
    }
}

void fn_8015A690(GhostShroomWork * work, s32 state)
{
    s32 old = work->state;
    if (old == state)
        return;
    if (old == 0 && state != 40 && work->timer > 0.0f)
        return;
    work->state = state;
    switch (state)
    {
        case 0:
            work->targetNpc = NULL;
            if (old == 40)
                work->timer = 5.0f;
            else
                work->timer = 60.0f;
            break;
        case 10:
            work->flags &= ~1;
            work->timer = 300.0f;
            break;
        case 20:
            work->targetNpc = NULL;
            work->timer = 30.0f;
            break;
        case 40:
            work->targetNpc = NULL;
            work->timer = 0.0f;
            break;
        default:
            work->flags &= ~1;
            work->targetNpc = NULL;
            break;
    }
}

static inline void setShroomAxis(Vec3 * axis, const Vec3 & value)
{
    axis->x = value.x;
    axis->y = value.y;
    axis->z = value.z;
}

static inline void shroomCross(const Vec3 * a, const Vec3 * b, Vec3 * out)
{
    PSVECCrossProduct(a, b, out);
    PSVECNormalize(out, out);
}

static inline f32 shroomTurn(s32 surface)
{
    switch (surface)
    {
        case 2:
            return -90.0f;
        case 3:
            return 90.0f;
        case 1:
            return 180.0f;
        default:
            return 0.0f;
    }
}

void fn_8015A770(GhostShroomWork * work, Vec3 * normal)
{
    // Use the dominant component of the surface normal to choose the local axes.
    s32 surface;
    if (fabsf(normal->x) > fabsf(normal->y))
    {
        if (fabsf(normal->x) > fabsf(normal->z))
            surface = normal->x > 0.0f ? 3 : 2;
        else
            surface = normal->z > 0.0f ? 5 : 4;
    }
    else
    {
        if (fabsf(normal->y) > fabsf(normal->z))
        {
            if (normal->y > 0.0f)
                surface = 0;
            else
                surface = 1;
        }
        else
            surface = normal->z > 0.0f ? 5 : 4;
    }

    s32 previous = work->unknown_0xa0;
    work->unknown_0xa0 = surface;
    switch (surface)
    {
        case 2:
            if (!marioCheck3d())
            {
                setShroomAxis(&work->forward, (Vec3) {0.0f, 0.0f, 1.0f});
                setShroomAxis(&work->up, *normal);
                shroomCross(&work->up, &work->forward, &work->right);
            }
            else
            {
                setShroomAxis(&work->right, (Vec3) {0.0f, 1.0f, 0.0f});
                setShroomAxis(&work->up, *normal);
                shroomCross(&work->right, &work->up, &work->forward);
            }
            break;
        case 3:
            if (!marioCheck3d())
            {
                setShroomAxis(&work->forward, (Vec3) {0.0f, 0.0f, 1.0f});
                setShroomAxis(&work->up, *normal);
                shroomCross(&work->up, &work->forward, &work->right);
            }
            else
            {
                setShroomAxis(&work->right, (Vec3) {0.0f, -1.0f, 0.0f});
                setShroomAxis(&work->up, *normal);
                shroomCross(&work->right, &work->up, &work->forward);
            }
            break;
        case 0:
            setShroomAxis(&work->right, (Vec3) {1.0f, 0.0f, 0.0f});
            setShroomAxis(&work->up, (Vec3) {0.0f, 1.0f, 0.0f});
            setShroomAxis(&work->forward, (Vec3) {0.0f, 0.0f, 1.0f});
            break;
        case 1:
            setShroomAxis(&work->right, (Vec3) {-1.0f, 0.0f, 0.0f});
            setShroomAxis(&work->up, (Vec3) {0.0f, -1.0f, 0.0f});
            setShroomAxis(&work->forward, (Vec3) {0.0f, 0.0f, 1.0f});
            break;
        case 4:
            setShroomAxis(&work->up, *normal);
            setShroomAxis(&work->forward, (Vec3) {0.0f, 1.0f, 0.0f});
            shroomCross(&work->up, &work->forward, &work->right);
            break;
        case 5:
        default:
            setShroomAxis(&work->up, *normal);
            setShroomAxis(&work->forward, (Vec3) {0.0f, -1.0f, 0.0f});
            shroomCross(&work->up, &work->forward, &work->right);
            break;
    }

    if (previous == 0 || work->unknown_0xa0 == 0)
        return;

    if (previous == 4 || previous == 5)
    {
        f32 turn = shroomTurn(work->unknown_0xa0);
        if (previous == 4)
            work->direction = reviseAngle(work->direction + turn);
        else
            work->direction = reviseAngle(work->direction - turn);
    }
    else if (work->unknown_0xa0 == 4 || work->unknown_0xa0 == 5)
    {
        f32 turn = shroomTurn(previous);
        if (work->unknown_0xa0 == 4)
            work->direction = reviseAngle(work->direction - turn);
        else
            work->direction = reviseAngle(work->direction + turn);
    }
}

static inline void ghostShroomBasis(GhostShroomWork * work, Mtx34 mtx)
{
    mtx[0][0] = work->right.x;
    mtx[1][0] = work->right.y;
    mtx[2][0] = work->right.z;
    mtx[0][1] = work->up.x;
    mtx[1][1] = work->up.y;
    mtx[2][1] = work->up.z;
    mtx[0][2] = work->forward.x;
    mtx[1][2] = work->forward.y;
    mtx[2][2] = work->forward.z;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
}

void fn_8015AD84(GhostShroomWork * work, Vec3 * position, Vec3 * normal)
{
    if (work->state == 40)
        return;

    Mtx34 basis;
    ghostShroomBasis(work, basis);
    C_QUATMtx(work->startRotation, basis);
    work->displayRotation[0] = work->startRotation[0];
    work->displayRotation[1] = work->startRotation[1];
    work->displayRotation[2] = work->startRotation[2];
    work->displayRotation[3] = work->startRotation[3];
    work->startPosition = work->position;
    work->displayPosition = work->position;
    work->position = *position;
    fn_8015A770(work, normal);
    fn_8015A690(work, 40);
}

void fn_8015AEA8(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    Vec3 target, player, start, right, forward;
    Vec3 pos = work->position;
    f32 x, y, z;
    BOOL offScreen = false;
    marioGetScreenPos(&pos, &x, &y, &z);
    f32 margin = 200.0f;
    if (-margin <= x && x <= 608.0f + margin && -margin <= y && y <= 480.0f + margin)
    {
        if (marioCheck3d() == 1 && work->position.x - mp->position.x > 500.0f)
            offScreen = true;
    }
    else
        offScreen = true;

    if (!offScreen)
        return;

    marioGravityDotProduct(&work->target, &target);
    marioGravityDotProduct(&mp->position, &player);
    f32 sine, cosine;
    sincosf(angleABf(player.x, player.z, target.x, target.z), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &right, 150.0f * sine);
    PSVECScale(&mp->gravUnitForward, &forward, 150.0f * cosine);
    PSVECAdd(&right, &forward, &right);
    PSVECAdd(&mp->position, &right, &start);
    f32 distance;
    if (fn_8013F07C(work, &start, &distance, 100.0f, 150.0f))
    {
        work->position = start;
        work->flags &= ~0x30;
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_DOWN:
                work->unknown_0xa0 = 0;
                break;
            case MARIO_GRAVITY_UP:
                work->unknown_0xa0 = 1;
                break;
            case MARIO_GRAVITY_LEFT:
                work->unknown_0xa0 = 3;
                break;
            case MARIO_GRAVITY_RIGHT:
                work->unknown_0xa0 = 2;
                break;
        }
        work->right = mp->gravUnitRight;
        work->up = mp->gravUnitUp;
        work->forward = mp->gravUnitForward;
    }
}

void fn_8015B10C(GhostShroomWork * work, HitObj * hit)
{
    MarioWork * mp = marioGetPtr();
    if (marioCheck3d() != 1 && camGetPtr(mp->camId)->projectionType == GX_ORTHOGRAPHIC &&
        !fn_80057DAC(mp->camId))
    {
        if (!(work->flags & 0x400))
        {
            if (hit && (hitGetAttr(hit) & 0x1000))
                work->flags |= 0x400;
        }
        else if (camGetPtr(mp->camId)->unknown_0xec == 1.0f)
        {
            Vec3 axis, offset;
            sincosf(mp->unknown_0x170, &axis.x, &axis.z);
            axis.y = 0.0f;
            PSVECSubtract(&mp->position, &work->position, &offset);
            PSVECScale(&axis, &offset, PSVECDotProduct(&axis, &offset));
            PSVECAdd(&work->position, &offset, &work->position);
            work->flags &= ~0x400;
        }
    }
}
void fn_8015B228()
{
    MarioStatus * status = findStatus(STATUS_GHOST_SHROOM);
    GhostShroomWork * work = status != NULL ? (GhostShroomWork *) status->userWork : NULL;
    if (work != NULL)
        work->flags |= 0x400;
}

static inline void updateGhostShroomSpeed(GhostShroomWork * work, MarioWork * mp, f32 distance,
                                         f32 maxSpeed)
{
    f32 speed;
    if (mp->xzSpeed > 0.0f)
        speed = distance < maxSpeed ? distance : maxSpeed;
    else if (distance <= 0.01f)
        speed = 0.0f;
    else if (distance < 0.5f)
        speed = 0.5f;
    else if (distance < 50.0f)
        speed = 0.5f + ((maxSpeed - 0.5f) * (distance - 0.5f)) / 49.5f;
    else
        speed = maxSpeed;

    if (speed > 0.0f)
    {
        if (distance <= speed)
        {
            work->speed = distance;
            work->flags |= 0x80000001;
        }
        else
            work->speed = speed;
    }
    else
    {
        work->speed = 0.0f;
        work->flags |= 1;
    }
}

static inline BOOL ghostShroomAligned(GhostShroomWork * work, MarioWork * mp)
{
    f32 dot = PSVECDotProduct(&mp->gravUnitUp, &work->up);
    if (dot > 0.9f && dot < 1.1f)
        return true;
    return false;
}

void fn_8015B298(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    f32 maxSpeed = 4.0f * fn_801213F4();
    work->timer -= fn_801213F4();
    if (work->timer <= 0.0f)
        work->timer = 0.0f;

    if (work->flags & 0x10)
    {
        work->speed = 0.0f;
        return;
    }
    if (work->flags & 0x20)
    {
        if (work->speed < 1.0f)
            work->speed = 1.0f;
        if (work->speed > maxSpeed)
            work->speed = maxSpeed;
        return;
    }

    if (ghostShroomAligned(work, mp))
    {
        Vec3 pos, target;
        marioGravityDotProduct(&work->position, &pos);
        marioGravityDotProduct(&work->target, &target);
        if (!marioCheck3d())
        {
            Vec3 dir, offset;
            sincosf(mp->unknown_0x170, &dir.x, &dir.z);
            dir.y = 0.0f;
            PSVECSubtract(&target, &pos, &offset);
            PSVECScale(&dir, &offset, PSVECDotProduct(&dir, &offset));
            PSVECAdd(&pos, &offset, &pos);
        }
        f32 distance = distABf(pos.x, pos.z, target.x, target.z);
        updateGhostShroomSpeed(work, mp, distance, maxSpeed);
        if (work->speed)
            work->direction = angleABf(pos.x, pos.z, target.x, target.z);
    }
    else
    {
        work->speed += 0.3f;
        if (work->speed > maxSpeed)
            work->speed = maxSpeed;
    }
}

// NOT_DECOMPILED fn_8015B524

void fn_8015B81C(GhostShroomWork * work)
{
    work->speed = 0.0f;
    work->timer += fn_801213F4();
    if (work->timer >= 5.0f)
    {
        work->timer = 0.0f;
        fn_8015A690(work, 0);
        return;
    }

    Mtx34 basis;
    f32 rotation[4];
    Vec3 delta;
    ghostShroomBasis(work, basis);
    C_QUATMtx(rotation, basis);
    f32 t = work->timer / 5.0f;
    QUATSlerp(work->startRotation, rotation, work->displayRotation, t);
    PSVECSubtract(&work->position, &work->startPosition, &delta);
    PSVECScale(&delta, &delta, t);
    PSVECAdd(&work->startPosition, &delta, &work->displayPosition);
}

// NOT_DECOMPILED fn_8015B948
void fn_8015C15C(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    f32 maxSpeed = 4.0f * fn_801213F4();
    work->timer -= fn_801213F4();
    if (work->timer <= 0.0f)
        work->timer = 0.0f;

    Vec3 offset;
    PSVECSubtract(&work->target, &work->position, &offset);
    if (!marioCheck3d())
        offset.z = 0.0f;
    f32 distance = PSVecMag(&offset);
    updateGhostShroomSpeed(work, mp, distance, maxSpeed);

    if (work->speed)
    {
        PSVECNormalize(&offset, &offset);
        work->velocity = offset;
        if (offset.x || offset.z)
            work->direction = angleABf(0.0f, 0.0f, offset.x, offset.z);
    }
    else
    {
        work->velocity.x = 0.0f;
        work->velocity.y = 0.0f;
        work->velocity.z = 0.0f;
    }
}
void fn_8015C33C(GhostShroomWork * work)
{
    s32 damage;
    NPCEntry * npc = work->targetNpc;
    f32 speed = 8.0f * fn_801213F4();
    if (!(npc->flag8 & 1))
    {
        fn_8015A690(work, 0);
        return;
    }
    work->timer -= fn_801213F4();
    if (work->timer <= 0.0f)
    {
        fn_8015A690(work, 0);
        return;
    }

    Vec3 offset;
    PSVECSubtract(&npc->position, &work->position, &offset);
    if (!marioCheck3d())
        offset.z = 0.0f;
    f32 distance = PSVecMag(&offset);
    if (distance < 0.5f * work->width)
    {
        damage = marioCalcDamageToEnemy(20, npc->tribeId2);
        bool in3d = marioCheck3d() != 0;
        if (npc->moveMode != NPC_MOVE_GRABBED || !(npc->flag46C & 4))
            fn_801C6E0C(in3d, npc, 15, damage, 0, 0);
        work->speed = 0.0f;
        fn_8015A690(work, 20);
        return;
    }
    if (distance)
    {
        PSVECNormalize(&offset, &offset);
        work->velocity = offset;
    }
    else
    {
        work->velocity.x = 0.0f;
        work->velocity.y = 0.0f;
        work->velocity.z = 0.0f;
    }
    work->speed = speed;
    if (work->velocity.x || work->velocity.y)
        work->direction = angleABf(0.0f, 0.0f, work->velocity.x, work->velocity.y);
}
void fn_8015C500(GhostShroomWork * work)
{
    switch (work->state)
    {
        case 0:
            fn_8015C15C(work);
            break;
        case 10:
            fn_8015C33C(work);
            break;
        case 20:
            work->speed = 0.0f;
            work->timer -= fn_801213F4();
            if (work->timer > 0.0f)
                break;
            work->timer = 0.0f;
            fn_8015A690(work, 0);
            break;
    }

    work->hit = NULL;
    Vec3 pos, normal, step;
    step.x = work->speed * work->velocity.x;
    step.y = 0.0f;
    step.z = work->speed * work->velocity.z;
    f32 speed = PSVecMag(&step);
    pos = work->position;
    work->wall = fn_8013FE70(work, &pos, &normal, speed, work->direction, 0.0f);
    if (work->flags & 0x80000000)
    {
        work->position = pos;
        Vec3 from, to;
        from.x = PSVECDotProduct(&work->right, &work->position);
        from.y = PSVECDotProduct(&work->up, &work->position);
        from.z = PSVECDotProduct(&work->forward, &work->position);
        Vec3 * playerPos = &marioGetPtr()->position;
        to.x = PSVECDotProduct(&work->right, playerPos);
        to.y = PSVECDotProduct(&work->up, playerPos);
        to.z = PSVECDotProduct(&work->forward, playerPos);
        work->direction = angleABf(from.x, from.z, to.x, to.z);
    }
    else
        work->position = pos;
    work->flags &= ~0x80000000;

    pos = work->position;
    if (!fn_8013ED1C(work, &pos, &normal) && work->velocity.y < 0.0f)
        work->position.y += work->speed * work->velocity.y;
    pos = work->position;
    if (!fn_8013E954(work, &pos) && work->velocity.y > 0.0f)
        work->position.y += work->speed * work->velocity.y;
}
static inline bool onRedWind(HitObj * hit)
{
    if (hit != NULL && strcmp(hitGetName(hit), "") != 0 &&
        (hitGetAttr(hit) & 0x80000000) &&
        strcmp(mobjGetModelName(hit->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
        return true;
    return false;
}

// Places a point behind the player, past the row of companions.
void fn_8015C774(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    f32 distance = fn_8011C9E4();
    distance += 30.0f;
    distance += fn_801214E4();
    if (onRedWind(work->hit))
        distance *= 0.75f;

    f32 sine, cosine;
    if (!marioCheck3d())
    {
        if (mp->flags & 0x100000)
            sincosf(180.0f + mp->directionView, &sine, &cosine);
        else
            sincosf(fn_8014FA28(180.0f + mp->dispDirectionTarget), &sine, &cosine);
    }
    else
    {
        if (mp->xzSpeed)
            sincosf(180.0f + mp->directionView, &sine, &cosine);
        else
            sincosf(180.0f + mp->directionWorld, &sine, &cosine);
    }

    Vec3 offset;
    PSVECScale(&mp->gravUnitRight, &offset, sine * distance);
    PSVECAdd(&mp->position, &offset, &work->target);
    PSVECScale(&mp->gravUnitForward, &offset, cosine * distance);
    PSVECAdd(&work->target, &offset, &work->target);
}
static inline BOOL canTargetWithGhostShroom(NPCEntry * npc)
{
    if (npc->unknown_0x6c4)
        return npc->unknown_0x6c4(npc) != 0;
    if (npc->moveMode == NPC_MOVE_WALK)
        return true;
    if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE)
    {
        if (npc->unknown_0x620 == 43)
            return true;
        if (npc->unknown_0x620 == 45)
            return true;
        if (npc->unknown_0x620 == 47)
            return true;
        if (npc->unknown_0x620 == 42)
            return true;
    }
    return false;
}

static inline void toGhostShroomSpace(GhostShroomWork * work, const Vec3 * in, Vec3 * out)
{
    out->x = PSVECDotProduct(&work->right, in);
    out->y = PSVECDotProduct(&work->up, in);
    out->z = PSVECDotProduct(&work->forward, in);
}

void fn_8015C930(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    NPCEntry * npc = npcGetEntries();
    s32 count = npcGetMaxEntries();
    marioCheck3d();
    if (work->state != 0)
        return;

    BOOL nearPlayer = false;
    if (ghostShroomAligned(work, mp))
    {
        f32 height = PSVECDotProduct(&mp->gravUnitUp, &work->position);
        if (fabsf(PSVECDotProduct(&mp->gravUnitUp, &mp->position) - height) < 25.0f)
            nearPlayer = true;
    }

    Vec3 shroom, player;
    toGhostShroomSpace(work, &work->position, &shroom);
    toGhostShroomSpace(work, &mp->position, &player);
    if (!marioCheck3d())
    {
        // Compare both positions at the player's depth in 2D.
        Vec3 axis, delta;
        sincosf(mp->unknown_0x170, &axis.x, &axis.z);
        axis.y = 0.0f;
        PSVECSubtract(&player, &shroom, &delta);
        PSVECScale(&axis, &delta, PSVECDotProduct(&axis, &delta));
        PSVECAdd(&shroom, &delta, &shroom);
    }
    NPCEntry * closestToShroom = NULL;
    NPCEntry * closestToPlayer = NULL;
    f32 shroomDist = 10000.0f;
    f32 playerDist = 10000.0f;
    f32 range = 50.0f + 0.5f * work->width;
    f32 playerRange = 100.0f;
    for (s32 i = 0; i < count; i++, npc++)
    {
        if (!(npc->flag8 & 1) || (npc->flag8 & 0x400000))
            continue;
        if (!(npc->flag8 & 0x80000))
        {
            if (!fn_801BD0CC(mp, npc))
            {
                if (marioCheck3d() == 1)
                    continue;
            }
            else if (!marioCheck3d())
                continue;
        }
        if (npc->unknown_0x338 == (s32) mp->unknown_0x18)
            continue;
        if (!canTargetWithGhostShroom(npc))
            continue;
        if (npc->tribeId == NPC_FRANCIS && (npc->flag10 & 0x40000))
            continue;
        if (mp->pane != marioGetPaneForPos(&npc->position) &&
            camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
            continue;

        Vec3 worldMin, worldMax, min, max;
        npcGetFrameBoundingBox(npc, &worldMin, &worldMax);
        toGhostShroomSpace(work, &worldMin, &min);
        toGhostShroomSpace(work, &worldMax, &max);
        f32 swap;
        if (min.x > max.x)
        {
            swap = min.x;
            min.x = max.x;
            max.x = swap;
        }
        if (min.y > max.y)
        {
            swap = min.y;
            min.y = max.y;
            max.y = swap;
        }
        if (min.z > max.z)
        {
            swap = min.z;
            min.z = max.z;
            max.z = swap;
        }

        f32 width = fabsf(max.x - min.x);
        Vec3 center;
        center.x = 0.5f * (max.x + min.x);
        center.y = min.y;
        center.z = 0.5f * (max.z + min.z);

        // In 2D, the NPC is compared at the depth of the shroom and of the player.
        Vec3 shroomTarget, playerTarget;
        if (!marioCheck3d())
        {
            Vec3 axis, delta;
            sincosf(mp->unknown_0x170, &axis.x, &axis.z);
            axis.y = 0.0f;
            PSVECSubtract(&shroom, &center, &delta);
            PSVECScale(&axis, &delta, PSVECDotProduct(&axis, &delta));
            PSVECAdd(&center, &delta, &shroomTarget);
            PSVECSubtract(&player, &center, &delta);
            PSVECScale(&axis, &delta, PSVECDotProduct(&axis, &delta));
            PSVECAdd(&center, &delta, &playerTarget);
        }
        else
        {
            shroomTarget = center;
            playerTarget = center;
        }

        if (fabsf(shroom.y - shroomTarget.y) <= 25.0f)
        {
            f32 distance = distABf(shroom.x, shroom.z, shroomTarget.x, shroomTarget.z);
            if (distance <= range + 0.5f * width && distance < shroomDist)
            {
                closestToShroom = npc;
                shroomDist = distance;
            }
        }
        if (nearPlayer && fabsf(player.y - playerTarget.y) <= 25.0f)
        {
            f32 distance = distABf(player.x, player.z, playerTarget.x, playerTarget.z);
            if (distance <= playerRange + 0.5f * width && distance < playerDist)
            {
                closestToPlayer = npc;
                playerDist = distance;
            }
        }
    }

    if (closestToShroom)
    {
        work->targetNpc = closestToShroom;
        fn_8015A690(work, 10);
    }
    else if (closestToPlayer)
    {
        work->targetNpc = closestToPlayer;
        fn_8015A690(work, 10);
    }
}

void fn_8015CF2C(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    NPCEntry * npc = npcGetEntries();
    s32 count = npcGetMaxEntries();
    marioCheck3d();
    if (work->state != 0)
        return;

    BOOL nearPlayer = false;
    if (fabsf(mp->position.y - work->position.y) < 50.0f)
        nearPlayer = true;
    Vec3 offset, center, player;
    center.x = work->position.x;
    center.y = work->position.y + 0.5f * work->height;
    center.z = work->position.z;
    player.x = mp->position.x;
    player.y = mp->position.y + 0.5f * fn_80130E40();
    player.z = mp->position.z;
    NPCEntry * closestToShroom = NULL;
    NPCEntry * closestToPlayer = NULL;
    f32 shroomDist = 10000.0f;
    f32 playerDist = 10000.0f;
    f32 range = 50.0f + 0.5f * work->width;
    f32 playerRange = 100.0f;
    for (s32 i = 0; i < count; i++, npc++)
    {
        if (!(npc->flag8 & 1) || (npc->flag8 & 0x400000))
            continue;
        if (!(npc->flag8 & 0x80000))
        {
            if (!fn_801BD0CC(mp, npc))
            {
                if (marioCheck3d() == 1)
                    continue;
            }
            else if (!marioCheck3d())
                continue;
        }
        if (npc->unknown_0x338 == (s32) mp->unknown_0x18)
            continue;
        if (!canTargetWithGhostShroom(npc))
            continue;
        if (mp->pane != marioGetPaneForPos(&npc->position) &&
            camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
            continue;

        PSVECSubtract(&center, &npc->position, &offset);
        if (!marioCheck3d())
            offset.z = 0.0f;
        f32 distance = PSVecMag(&offset);
        if (distance <= range && distance < shroomDist)
        {
            closestToShroom = npc;
            shroomDist = distance;
        }
        if (nearPlayer)
        {
            PSVECSubtract(&player, &npc->position, &offset);
            if (!marioCheck3d())
                offset.z = 0.0f;
            distance = PSVecMag(&offset);
            if (distance <= playerRange && distance < playerDist)
            {
                closestToPlayer = npc;
                playerDist = distance;
            }
        }
    }

    if (closestToShroom)
    {
        work->targetNpc = closestToShroom;
        fn_8015A690(work, 10);
    }
    else if (closestToPlayer)
    {
        work->targetNpc = closestToPlayer;
        fn_8015A690(work, 10);
    }
}

void fn_8015B948(GhostShroomWork * work);
HitObj * fn_8013F50C(GhostShroomWork * work, Vec3 * pos);

static inline void displayGhostShroom(MarioStatus * status, GhostShroomWork * work)
{
    fn_8015DE2C(status);
    work->delta.x = 0.0f;
    work->delta.y = 0.0f;
    work->delta.z = 0.0f;
}

static inline void copyGhostShroomAxes(GhostShroomWork * work, MarioWork * mp)
{
    work->right = mp->gravUnitRight;
    work->up = mp->gravUnitUp;
    work->forward = mp->gravUnitForward;
}

bool fn_8015D258(MarioStatus * status, Vec3 * iconPos, s32 command)
{
    (void) iconPos;
    MarioWork * mp = marioGetPtr();
    GhostShroomWork * work = (GhostShroomWork *) status->userWork;
    if (command == 1 || command == 2)
    {
        status->timer = 1800.0f;
        work->flags = 0;
        if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            work->flags |= 0x40;
        if (work->level < 0)
            work->level = 0;
        if (work->level > 4)
            work->level = 4;
        if (command == 1)
        {
            work->animPoseId = animPoseEntry("e_killer_k2", 0);
            animPoseSetAnim(work->animPoseId, "O_1_a", true);
        }
        else
            func_80043ca4(work->animPoseId);
        work->state = 0;
        work->wall = NULL;
        work->hit = NULL;
        f32 scale = 1.0f + 2.0f * work->level / 4.0f;
        work->scale.x = scale;
        work->scale.y = scale;
        work->scale.z = 1.0f;
        work->width = 25.0f * scale;
        work->height = 25.0f * scale;
        fn_8015C774(work);
        fn_8015E054(work->level, &work->position);
        work->direction = 270.0f;
        work->facing = 0.0f;
        work->targetFacing = 0.0f;
        work->velocity.x = 0.0f;
        work->velocity.y = 0.0f;
        work->velocity.z = 0.0f;
        copyGhostShroomAxes(work, mp);
        work->unknown_0xa0 = 0;
        if (command == 1)
            work->unknown_0x60 = 0.0f;
        mp->statusFlags |= STATUS_GHOST_SHROOM;
    }

    if (work->flags & 0x40000000)
    {
        u32 flags = work->flags & 0x20000000;
        work->flags = 0;
        if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            work->flags |= 0x40;
        work->flags |= flags;
        work->state = 0;
        work->wall = NULL;
        work->hit = NULL;
        fn_8015C774(work);
        fn_8013F50C(work, &work->position);
        work->direction = mp->directionView;
        work->facing = mp->dispDirectionTarget;
        work->targetFacing = mp->dispDirectionTarget;
        work->velocity.x = 0.0f;
        work->velocity.y = 0.0f;
        work->velocity.z = 0.0f;
        copyGhostShroomAxes(work, mp);
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_DOWN:
                work->unknown_0xa0 = 0;
                break;
            case MARIO_GRAVITY_UP:
                work->unknown_0xa0 = 1;
                break;
            case MARIO_GRAVITY_LEFT:
                work->unknown_0xa0 = 3;
                break;
            case MARIO_GRAVITY_RIGHT:
                work->unknown_0xa0 = 2;
                break;
        }
        work->unknown_0x60 = 1.0f;
        work->delta.x = 0.0f;
        work->delta.y = 0.0f;
        work->delta.z = 0.0f;
    }
    if (work->flags & 0x20000000)
    {
        fn_8015E350();
        work->flags &= ~0x20000000;
    }

    animPoseMain(work->animPoseId);
    if (marioKeyOffChk() || marioCtrlOffChk())
    {
        if (work->flags & 0x200)
        {
            work->unknown_0x60 += 1.0f / 15.0f;
            if (work->unknown_0x60 >= 1.0f)
            {
                work->unknown_0x60 = 1.0f;
                return false;
            }
        }
        displayGhostShroom(status, work);
        return false;
    }

    work->flags &= ~0x200;
    work->unknown_0x60 -= 1.0f / 15.0f;
    if (work->unknown_0x60 <= 0.0f)
        work->unknown_0x60 = 0.0f;
    u16 motion = mp->motionId;
    if (motion == MOT_HAZARD_RESPAWN_UNUSED || motion == MOT_HAZARD_RESPAWN ||
        motion == MOT_BOTTOMLESS || motion == MOT_DEATH || motion == MOT_HAZARD_RESPAWN_END ||
        motion == MOT_FORCE_RESET || motion == MOT_LIFE_SHROOM || motion == MOT_MEGA_STAR ||
        motion == MOT_FLIP || motion == MOT_35)
    {
        if (work->flags & 0x10)
        {
            fn_801437E8(&work->jumpFallPara);
            Vec3 pos, normal;
            pos = work->position;
            HitObj * hit = fn_8013ED1C(work, &pos, &normal);
            if (hit != NULL)
            {
                work->position = pos;
                fn_8015A770(work, &normal);
                work->hit = hit;
                work->flags &= ~0x10;
            }
            else
            {
                Vec3 step;
                PSVECScale(&work->up, &step, work->jumpFallPara.speedY);
                PSVECAdd(&work->position, &step, &work->position);
            }
        }
        displayGhostShroom(status, work);
        return false;
    }

    if (!(work->flags & 0x100))
    {
        fn_8015C774(work);
        if (work->flags & 0x40)
        {
            fn_8015C500(work);
            fn_8015CF2C(work);
        }
        else
        {
            fn_8015B948(work);
            fn_8015C930(work);
        }
        fn_8015AEA8(work);
        if (!(work->flags & 0x10))
        {
            f32 angle = reviseAngle(work->direction - mp->unknown_0x170);
            if (angle >= 190.0f && angle <= 350.0f)
                work->targetFacing = 0.0f;
            else if (angle >= 10.0f && angle <= 170.0f)
                work->targetFacing = 180.0f;
            if (fabsf(work->targetFacing - work->facing) < 1.0f)
                work->facing = work->targetFacing;
            else
                work->facing += 0.125f * (work->targetFacing - work->facing) * fn_801213F4();
        }

        if (strcmp(animPoseGetCurrentAnim(work->animPoseId)->name, "O_1_a") == 0)
            animPoseSetAnim(work->animPoseId, "O_1_b", true);
        else if (strcmp(animPoseGetCurrentAnim(work->animPoseId)->name, "O_1_b") == 0)
        {
            if (animPoseGetLoopTimes(work->animPoseId) >= 1.0f)
                animPoseSetAnim(work->animPoseId, "S_1", true);
        }
        else if (work->state == 10 || work->state == 20)
            animPoseSetAnim(work->animPoseId, "A_1", false);
        else if (work->speed > 2.0f)
            animPoseSetAnim(work->animPoseId, "R_1", false);
        else if (work->speed > 0.0f)
            animPoseSetAnim(work->animPoseId, "W_1", false);
        else
            animPoseSetAnim(work->animPoseId, "S_1", false);

        status->timer -= fn_801213F4();
        if (status->timer <= 0.0f)
        {
            work->flags |= 0x100;
            func_80043b90(work->animPoseId);
            status->timer = 0.0f;
        }
    }
    else
    {
        status->timer += fn_801213F4();
        if (status->timer >= 60.0f)
        {
            fn_800C7B40(4, work->position.x, work->position.y, work->position.z, work->scale.x);
            spsndSFXOn_3D("SFX_I_OBAKE_GOOUT1", &work->position);
            animPoseRelease(work->animPoseId);
            mp->statusFlags &= ~STATUS_GHOST_SHROOM;
            return true;
        }
    }
    displayGhostShroom(status, work);
    return false;
}

bool fn_8015D9FC(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    GhostShroomWork * work = (GhostShroomWork *) status->userWork;
    switch (level)
    {
        case 3:
            work->flags |= 0x200;
            return false;
        case 2:
        case 8:
            animPoseRelease(work->animPoseId);
            // Fall through
        case 7:
        case 9:
            mp->statusFlags &= ~STATUS_GHOST_SHROOM;
            return true;
    }
    return false;
}

void fn_8015DAA4(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    GhostShroomWork * work = (GhostShroomWork *) status->userWork;
    work->animPoseId = animPoseEntry("e_killer_k2", 0);
    work->flags |= 0x40000000;
    mp->statusFlags |= STATUS_GHOST_SHROOM;
}

static inline f32 ghostShroomCameraAngle(GhostShroomWork * work)
{
    MarioWork * mp = marioGetPtr();
    CamEntry * camera = camGetPtr(mp->camId);
    if (!marioCheck3d())
        return 90.0f;
    switch (mp->gravityType)
    {
        case MARIO_GRAVITY_DOWN:
        case MARIO_GRAVITY_UP:
            return 90.0f - (angleABf(camera->pos.x, camera->pos.z, work->position.x,
                                    work->position.z) - mp->unknown_0x170);
        default:
            return 90.0f;
    }
}

void fn_8015DB10(s32 cameraId, void * data)
{
    (void) cameraId;
    GhostShroomWork * work = (GhostShroomWork *) data;
    MarioWork * mp = marioGetPtr();
    if (!(mp->statusFlags & STATUS_GHOST_SHROOM))
        return;

    Mtx34 model, translation, scale, rotation;
    Vec3 up;
    if (work->state == 40)
    {
        PSMTXQuat(model, work->displayRotation);
        up.x = model[0][1];
        up.y = model[1][1];
        up.z = model[2][1];
    }
    else
        ghostShroomBasis(work, model);

    PSMTXScale(scale, 2.0f * work->scale.x, 2.0f * work->scale.y, 2.0f * work->scale.z);
    PSMTXConcat(model, scale, model);
    f32 direction = fn_8014F9F4(work->facing);
    BOOL flipped = direction >= 90.0f && direction <= 270.0f;
    PSMTXScale(scale, 1.0f, 1.0f, flipped ? -1.0f : 1.0f);
    PSMTXConcat(model, scale, model);
    if (marioCheck3d() == 1 && work->unknown_0xa0 == 1)
    {
        PSMTXScale(scale, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(model, scale, model);
    }

    f32 angle = fn_8014F9F4(work->facing - mp->unknown_0x170);
    angle += work->unknown_0x60 * ghostShroomCameraAngle(work);
    if (work->state == 40)
        PSMTXRotAxisRad(rotation, &up, DEG_TO_RAD(angle));
    else
        PSMTXRotAxisRad(rotation, &work->up, DEG_TO_RAD(angle));
    PSMTXConcat(rotation, model, model);

    if (work->state == 40)
        PSMTXTrans(translation, work->displayPosition.x, work->displayPosition.y,
                   work->displayPosition.z);
    else
        PSMTXTrans(translation, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(translation, model, model);
    animPoseDrawMtx(work->animPoseId, model, 1, 0.0f, 1.0f);
    animPoseDrawMtx(work->animPoseId, model, 2, 0.0f, 1.0f);
    animPoseDrawMtx(work->animPoseId, model, 3, 0.0f, 1.0f);
}

void fn_8015DE2C(MarioStatus * status)
{
    MarioWork * mp = marioGetPtr();
    GhostShroomWork * work = (GhostShroomWork *) status->userWork;
    bool show = true;
    if ((work->flags & 0x100) && (mp->unknown_0x30 & 4))
        show = false;
    if (marioKeyOffChk() || marioCtrlOffChk())
        show = true;
    if (show)
    {
        Vec3 pos;
        pos.x = work->position.x;
        pos.y = work->position.y;
        pos.z = work->position.z;
        PSMTX44MultVec(camGetPtr(CAM_ID_3D)->projMtx, &pos, &pos);
        f32 depth = 5000.0f * pos.z + 5000.0f;
        if (depth < 0.0f)
            depth = 0.0f;
        else if (depth > 10000.0f)
            depth = 10000.0f;
        depth *= -1.0f;
        dispEntry(CAM_ID_3D, 7, depth, fn_8015DB10, work);
    }
}

GhostShroomWork * fn_8015DF28()
{
    MarioStatus * status = findStatus(STATUS_GHOST_SHROOM);
    if (status == NULL)
        return NULL;
    return (GhostShroomWork *) status->userWork;
}

f32 fn_8015DF84(s32 index)
{
    return 2.0f * index / 4.0f + 1.0f;
}

f32 fn_8015DFC4(s32 index)
{
    return 25.0f * fn_8015DF84(index);
}

f32 fn_8015E00C(s32 index)
{
    return 25.0f * fn_8015DF84(index);
}

void fn_8015E054(s32 index, Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(mp->camId);
    f32 height = fn_8015E00C(index);

    Vec3 right, up, delta, offset;
    sincosf(reviseAngle(90.0f + mp->unknown_0x170), &right.x, &right.z);
    right.y = 0.0f;
    up = (Vec3) {0.0f, 1.0f, 0.0f};

    PSVECSubtract(&cam->pos, &mp->position, &delta);
    PSVECScale(&right, &offset, PSVECDotProduct(&right, &delta));
    PSVECAdd(&mp->position, &offset, pos);
    f32 y = PSVECDotProduct(&up, &delta);
    // US0 calculates the full height first and then replaces it with the centered one.
    PSVECScale(&up, &offset, y);
    PSVECScale(&up, &offset, y - 0.5f * height);
    PSVECAdd(pos, &offset, pos);

    Vec3 start, point, forward;
    start.x = pos->x;
    start.y = pos->y;
    start.z = pos->z;
    sincosf(mp->unknown_0x170, &forward.x, &forward.z);
    forward.y = 0.0f;
    f32 distance = 10.0f;
    if (fn_80132584(&start, &forward, &point, NULL, &distance) && distance < 5.0f)
    {
        // Stay 3 units in front of a close wall.
        distance -= 3.0f;
        if (distance < 0.0f)
            distance = 0.0f;
        PSVECScale(&forward, &offset, distance);
    }
    else
    {
        PSVECScale(&forward, &offset, 5.0f);
    }
    PSVECAdd(pos, &offset, pos);
}

void fn_8015E28C(HitObj * hit, f32 x, f32 y, f32 z)
{
    MarioStatus * status = findStatus(STATUS_GHOST_SHROOM);
    GhostShroomWork * work = status != NULL ? (GhostShroomWork *) status->userWork : NULL;
    if (work != NULL && !(work->flags & 0x40) && work->unknown_0xa0 == 0 && work->hit == hit)
    {
        work->delta.x = x;
        work->delta.y = y;
        work->delta.z = z;
    }
}

void fn_8015E350()
{
    MarioStatus * status = findStatus(STATUS_GHOST_SHROOM);
    GhostShroomWork * work = status != NULL ? (GhostShroomWork *) status->userWork : NULL;
    MarioWork * mp = marioGetPtr();
    if (work == NULL)
        return;

    Vec3 start, point, dir, offset;
    start.x = mp->position.x;
    start.y = mp->position.y;
    start.z = mp->position.z;
    sincosf(mp->unknown_0x170, &dir.x, &dir.z);
    dir.y = 0.0f;
    f32 distance = 10.0f;
    if (fn_80132584(&start, &dir, &point, NULL, &distance) && distance < 5.0f)
    {
        distance -= 3.0f;
        if (distance < 0.0f)
            distance = 0.0f;
        PSVECScale(&dir, &offset, distance);
    }
    else
        PSVECScale(&dir, &offset, 5.0f);
    PSVECAdd(&mp->position, &offset, &work->position);
}


void fn_8015E488()
{
    MarioStatus * status = findStatus(STATUS_GHOST_SHROOM);
    GhostShroomWork * work = status != NULL ? (GhostShroomWork *) status->userWork : NULL;
    if (work != NULL)
        work->flags |= 0x20000000;
}

}
