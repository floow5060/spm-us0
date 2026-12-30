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
#include <spm/evtmgr.h>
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
#include <spm/item_data_ids.h>
#include <spm/fairy.h>
#include <wii/wpad.h>
#include <spm/mario_status.h>

extern "C" {


typedef struct
{
    u32 flags;
    s32 level;
    s32 animPoseId;
    s32 state;
    f32 timer;
    Vec3 position;
    u8 unknown_0x20[0xa0 - 0x20];
    s32 unknown_0xa0;
    u8 unknown_0xa4[0xd4 - 0xa4];
    s32 unknown_0xd4;
    HitObj * hit;
    Vec3 delta;
    u8 unknown_0xe8[0x11c - 0xe8];
} GhostShroomWork;
SIZE_ASSERT(GhostShroomWork, 0x11c)

typedef MotionEntry PalPill;
SIZE_ASSERT(PalPill, 0xb8)

typedef struct
{
    s32 character;
    s32 extId;
    s32 animPoseId;
    void * unknown_0xc;
    f32 unknown_0x10;
    s32 count;
    PalPill pals[1]; // Variable-length tail
} PalPillsWork;
SIZE_ASSERT(PalPillsWork, 0xd0)

void fn_801576B0(s32 cameraId, void * param);
void fn_80157B50();
void fn_80157B54(s32 cameraId, void * param);
BOOL fn_80157E3C();
void fn_80158998(s32 id);
void fn_80158E28(s32 cameraId, void * param);
void fn_80158F04();
void fn_80158F20(PalPillsWork * work);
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
extern EvtScriptCode lbl_803E7D60[];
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
void fn_8015A488();
void fn_8015A508(f32 x, f32 y, f32 z);
void fn_8015A5C8(BOOL enable);
void fn_8015A690(GhostShroomWork * work, s32 state);
bool fn_8015D9FC(MarioStatus * status, s32 level);
GhostShroomWork * fn_8015DF28();
f32 fn_8015DF84(s32 index);
f32 fn_8015DFC4(s32 index);
f32 fn_8015E00C(s32 index);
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

// NOT_DECOMPILED fn_801566F4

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
            work->eventId = evtEntryType(lbl_803E7D60, 0, 0, 0)->id;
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

// NOT_DECOMPILED fn_80157528
// NOT_DECOMPILED fn_801576B0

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

// NOT_DECOMPILED fn_801585E0

void fn_80158998(s32 id)
{
    PalPill * pal = getPalPillsWork()->pals;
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

// NOT_DECOMPILED fn_80158D18

void fn_80158E28(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        PalPill * pal = work->pals;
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
    pal = work->pals;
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

// NOT_DECOMPILED fn_80159150
// NOT_DECOMPILED fn_801592B0

void fn_80159604(PalPillsWork * work)
{
    PalPill * pal = work->pals;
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

// NOT_DECOMPILED fn_801596F4
// NOT_DECOMPILED fn_80159800

bool fn_80159FAC(MarioStatus * status, s32 level)
{
    MarioWork * mp = marioGetPtr();
    PalPillsWork * work = (PalPillsWork *) status->userWork;
    switch (level)
    {
        case 6:
        {
            PalPill * pal = work->pals;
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
            if (work->unknown_0xc != NULL)
            {
                __memFree(HEAP_MAP, work->unknown_0xc);
                work->unknown_0xc = NULL;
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

// NOT_DECOMPILED fn_8015A0B4
// NOT_DECOMPILED fn_8015A20C
// NOT_DECOMPILED fn_8015A298

PalPill * fn_8015A314(s32 * count)
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        *count = work->count;
        return work->pals;
    }
    *count = 0;
    return NULL;
}

// NOT_DECOMPILED fn_8015A3A0

void fn_8015A488()
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL && work->unknown_0x10 <= 0.0f)
        work->unknown_0x10 = 4.7999997f; // US0 stores the float immediately below 4.8f.
}

void fn_8015A508(f32 x, f32 y, f32 z)
{
    PalPillsWork * work = getPalPillsWork();
    if (work != NULL)
    {
        PalPill * pal = work->pals;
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
        PalPill * pal = work->pals;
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
            work->unknown_0xd4 = 0;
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
            work->unknown_0xd4 = 0;
            work->timer = 30.0f;
            break;
        case 40:
            work->unknown_0xd4 = 0;
            work->timer = 0.0f;
            break;
        default:
            work->flags &= ~1;
            work->unknown_0xd4 = 0;
            break;
    }
}

// NOT_DECOMPILED fn_8015A770
// NOT_DECOMPILED fn_8015AD84
// NOT_DECOMPILED fn_8015AEA8
// NOT_DECOMPILED fn_8015B10C
// NOT_DECOMPILED fn_8015B228
// NOT_DECOMPILED fn_8015B298
// NOT_DECOMPILED fn_8015B524
// NOT_DECOMPILED fn_8015B81C
// NOT_DECOMPILED fn_8015B948
// NOT_DECOMPILED fn_8015C15C
// NOT_DECOMPILED fn_8015C33C
// NOT_DECOMPILED fn_8015C500
// NOT_DECOMPILED fn_8015C774
// NOT_DECOMPILED fn_8015C930
// NOT_DECOMPILED fn_8015CF2C
// NOT_DECOMPILED fn_8015D258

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

// NOT_DECOMPILED fn_8015DAA4
// NOT_DECOMPILED fn_8015DB10
// NOT_DECOMPILED fn_8015DE2C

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

// NOT_DECOMPILED fn_8015E054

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

// NOT_DECOMPILED fn_8015E350

void fn_8015E488()
{
    MarioStatus * status = findStatus(STATUS_GHOST_SHROOM);
    GhostShroomWork * work = status != NULL ? (GhostShroomWork *) status->userWork : NULL;
    if (work != NULL)
        work->flags |= 0x20000000;
}

// NOT_DECOMPILED fn_8015E4F8
// NOT_DECOMPILED fn_8015E598
// NOT_DECOMPILED fn_8015F308

}
