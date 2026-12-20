/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/eff/eff_item_exe.h>
#include <spm/effdrv.h>
#include <spm/evtmgr_cmd.h>
#include <spm/icondrv.h>
#include <spm/item_data.h>
#include <spm/item_data_ids.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/swdrv.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>

extern "C" {

EffEntry * fn_800A0B3C(s32 type, f32 x, f32 y, f32 z, f32 scale);

static ItemWork work;
static ItemWork * wp = &work;

ItemWork * itemGetWork()
{
    return wp;
}

void itemInit()
{
    memset(wp, 0, sizeof(*wp));
    wp->num = 256;
    wp->entries = (ItemEntry *) __memAlloc(HEAP_MAIN, wp->num * sizeof(ItemEntry));
    wp->coinRain.active = false;
    wp->coinRain.entries = NULL;
    wp->coinRain.flowerAnimPoseId = -1;
}

void itemReInit()
{
    memset(wp->entries, 0, wp->num * sizeof(ItemEntry));
    wp->coinRain.active = false;
    wp->coinRain.entries = NULL;
}

void itemAnimPoseDisp(CameraId camId, ItemEntry * entry)
{
    (void) camId;
    Mtx34 model;
    PSMTXTrans(model, entry->position.x, entry->position.y, entry->position.z);
    animPoseDrawMtx(entry->animPoseId, model, 1, 0.0f, 2.0f);
    animPoseDrawMtx(entry->animPoseId, model, 2, 0.0f, 2.0f);
    animPoseDrawMtx(entry->animPoseId, model, 3, 0.0f, 2.0f);
}

void fn_80077690(Vec3 * pos, s32 type);
EffEntry * fn_800A4A64(s32 variant, f32 x, f32 y, f32 z, f32 scale);
void fn_800A4BA0(EffEntry * effect);
EffEntry * fn_800918E8(s32 amount, f32 x, f32 y, f32 z);
void fn_80091A1C(EffEntry * effect);
void fn_80154448(u32 flags, s32 mode);
void fn_801556E0(s32 type, s32 mode);
void fn_80118110();
EffEntry * fn_8024F25C(s32 variant, f32 x, f32 y, f32 z, f32 scale);
EffEntry * fn_8024F4D4(s32 variant);
void fn_80115014();
void fn_801150A8();
void fn_8011513C();
void fn_801151E8();
void fn_80115328();

static inline void collectMushroom(MarioWork * mp, Vec3 * pos, s32 type, s32 amount)
{
    spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
    // The world pickup path reads this signed table field with lhz.
    pouchAddHp((u16) itemDataTable[type].hpGain);
    fn_80091A1C(fn_800918E8(amount, mp->position.x, mp->position.y + fn_80130E40(),
                            mp->position.z));
    fn_801556E0(1, 8);
}

static inline void chocolateEffects(MarioWork * mp, s32 variant)
{
    fn_8024F25C(variant, mp->position.x, mp->position.y, mp->position.z, 1.0f);
    fn_8024F4D4(variant);
}

void fn_80077690(Vec3 * pos, s32 type)
{
    MarioWork * mp = marioGetPtr();
    switch (type)
    {
        case ITEM_ID_WORLD_COIN:
            fn_800A0B3C(0, pos->x, 17.5f + pos->y, pos->z, 1.0f);
            spsndSFXOn_3D("SFX_ITEM_GET_COIN1", pos);
            pouchAddCoin(1);
            break;
        case ITEM_ID_WORLD_COIN_x3:
            for (s32 i = 0; i < 5; i++)
            {
                Vec3 effectPos;
                effectPos.x = pos->x + (-45.0f + frand(90.0f));
                effectPos.y = 30.0f + (pos->y + (-45.0f + frand(90.0f)));
                effectPos.z = pos->z + (-45.0f + frand(90.0f));
                fn_800A0B3C(1, effectPos.x, effectPos.y, effectPos.z, 1.0f);
            }
            spsndSFXOn_3D("SFX_ITEM_GET_COIN1", pos);
            pouchAddCoin(3);
            break;
        case ITEM_ID_WORLD_SPEED_FLOWER:
            fn_800A4BA0(fn_800A4A64(0, mp->position.x, mp->position.y, mp->position.z, 1.0f));
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            fn_80154448(0x400, 2);
            break;
        case ITEM_ID_WORLD_SLOW_FLOWER:
            fn_800A4BA0(fn_800A4A64(1, mp->position.x, mp->position.y, mp->position.z, 1.0f));
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            fn_80154448(0x800, 2);
            break;
        case ITEM_ID_WORLD_HAPPY_FLOWER:
            effItemExeEntry(4);
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            spsndSFXOn_3D("SFX_I_HAPPYFLOWER1", pos);
            fn_80154448(0x1000, 2);
            break;
        case ITEM_ID_WORLD_KINOKO:
            collectMushroom(mp, pos, type, 10);
            break;
        case ITEM_ID_WORLD_SUPER_KINOKO:
            collectMushroom(mp, pos, type, 20);
            break;
        case ITEM_ID_WORLD_ULTRA_KINOKO:
            collectMushroom(mp, pos, type, 50);
            break;
        case ITEM_ID_WORLD_BUNSHIN_KINOKO:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            fn_80154448(0x4000, 2);
            break;
        case ITEM_ID_WORLD_DOT_STAR:
            spsndSFXOn_3D("SFX_ITEM_GET_KINOKO1", pos);
            fn_80118110();
            break;
        case ITEM_ID_WORLD_SPEED_CHOKO:
            chocolateEffects(mp, 3);
            spsndSFXOn_3D("SFX_I_CHOCO_SPEEDUP1", pos);
            fn_80115014();
            break;
        case ITEM_ID_WORLD_POWERUP_CHOKO:
            chocolateEffects(mp, 2);
            spsndSFXOn_3D("SFX_I_CHOCO_POWERUP1", pos);
            fn_801150A8();
            break;
        case ITEM_ID_WORLD_MISSILE_CHOKO:
            chocolateEffects(mp, 1);
            spsndSFXOn_3D("SFX_I_CHOCO_MISSILE1", pos);
            fn_8011513C();
            break;
        case ITEM_ID_WORLD_BUNSHIN_CHOKO:
            chocolateEffects(mp, 4);
            spsndSFXOn_3D("SFX_I_CHOCO_BUNSIN1", pos);
            fn_801151E8();
            break;
        case ITEM_ID_WORLD_BARRIER_CHOKO:
            chocolateEffects(mp, 0);
            spsndSFXOn_3D("SFX_I_CHOCO_BARRIER1", pos);
            fn_80115328();
            break;
        default:
            spsndSFXOn_3D("SFX_ITEM_GET_ITEM1", pos);
            break;
    }
}

void itemPausePhysics()
{
    ItemEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && !(entry->flags & ITEM_FLAG_FREEZE))
            entry->flags |= ITEM_FLAG_PAUSE_PHYSICS;
    }
}

void itemUnpausePhysics()
{
    ItemEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && !(entry->flags & ITEM_FLAG_FREEZE))
            entry->flags &= ~ITEM_FLAG_PAUSE_PHYSICS;
    }
}

// NOT_DECOMPILED itemMain
extern u16 lbl_8056D888;

ItemEntry * itemEntry(const char * name, s32 type, s32 behaviour, f32 x, f32 y, f32 z,
                      EvtScriptCode * pickupScript, EvtVar switchNumber)
{
    // US0 leaves the coin ID unspecified for switch-backed items. It is unused on that path.
    s32 coinSwId = -1;
    char generatedName[ITEM_NAME_MAX];
    if (switchNumber != 0)
    {
        if (switchNumber >= -EVTDAT_GSWF_BASE && switchNumber <= EVTDAT_GSWF_MAX)
        {
            if (swGet(switchNumber + EVTDAT_GSWF_BASE))
                return NULL;
        }
        else if (switchNumber >= -EVTDAT_LSWF_BASE && switchNumber <= EVTDAT_LSWF_MAX)
        {
            if (_swGet(switchNumber + EVTDAT_LSWF_BASE))
                return NULL;
        }
        else
            __assert2(__FILE__, 891, "0", "スイッチ番号がおかしい\n");
    }
    else if (behaviour == 0 && type == ITEM_ID_WORLD_COIN)
    {
        coinSwId = swGetGameCoinId();
        if (swGameCoinGet(coinSwId))
            return NULL;
    }
    else
    {
        coinSwId = swGetCoinId();
        if (swCoinGet(coinSwId))
            return NULL;
    }

    if (name == NULL)
    {
        sprintf(generatedName, "_i%04X", ++lbl_8056D888);
        name = generatedName;
    }

    s32 i;
    ItemEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i < wp->num)
        __assert2(__FILE__, 925, "i >= wp->num", "名前が重複しています[%s]", name);

    entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & ITEM_FLAG_ACTIVE))
            break;
    }
    if (i >= wp->num)
    {
        entry = wp->entries;
        for (i = 0; i < wp->num; i++, entry++)
        {
            if ((entry->flags & ITEM_FLAG_ACTIVE) && (entry->flags & ITEM_FLAG_LOW_PRIO))
            {
                itemDelete(entry->name);
                break;
            }
        }
        if (i >= wp->num)
            __assert2(__FILE__, 945, "i < wp->num", "登録できません");
    }

    entry->type = (s16) type;
    entry->behaviour = (s16) behaviour;
    entry->position.x = x;
    entry->position.y = y;
    entry->position.z = z;
    entry->scale = 1.0f;
    entry->switchNumber = switchNumber;
    entry->pickupScript = pickupScript;
    entry->flags |= ITEM_FLAG_ACTIVE;
    if (name != NULL)
    {
        if (strlen(name) >= ITEM_NAME_MAX)
            __assert2(__FILE__, 960, "strlen(name) < ITEM_NAME_MAX", "名前が長すぎ");
        strcpy(entry->name, name);
    }
    entry->icon = NULL;
    entry->animPoseId = -1;
    entry->coinSwId = coinSwId;
    u16 iconId = (u16) itemDataTable[type].iconId;
    if (iconId != ICON_ID_NO_DRAW)
    {
        iconEntry(name, iconId);
        iconSetPos(name, x, y, z);
        entry->icon = iconNameToPtr(name);
    }
    else if (itemDataTable[type].animPoseName != NULL)
    {
        entry->animPoseId = animPoseEntry(itemDataTable[type].animPoseName, 0);
        animPoseSetAnim(entry->animPoseId, "S_1", true);
    }
    if (type == ITEM_ID_WORLD_COIN_x3)
        entry->scale = 3.0f;
    entry->time_0x68 = (u64) gp->time;
    entry->time_0x60 = (u64) gp->time;
    entry->moveDelta = 0;
    entry->moveTime = 0;
    entry->unknown_0x78 = 0;
    entry->moveSpeedBounceDecay = 1.0f;
    entry->numLeapSfxPlayed = 0;
    if (mapGetWork()->entries[0].flags & 6)
        iconFlagOn(entry->name, 0x40);

    switch (behaviour)
    {
        case 0:
            entry->action = ITEM_ACTION_NULL;
            entry->actionState = 0;
            break;
        case 1:
            entry->flags |= ITEM_FLAG_SPAWNED_2D;
            entry->action = ITEM_ACTION_FALL;
            entry->actionState = 0;
            break;
        case 2:
            entry->flags |= ITEM_FLAG_DISABLE_2D | ITEM_FLAG_SPAWNED_3D;
            entry->action = ITEM_ACTION_NULL;
            entry->actionState = 0;
            break;
        case 3:
            entry->flags |= ITEM_FLAG_DISABLE_2D | ITEM_FLAG_SPAWNED_3D;
            entry->action = ITEM_ACTION_FALL;
            entry->actionState = 0;
            break;
        case 4:
            entry->flags |= ITEM_FLAG_UNCOLLECTABLE;
            entry->action = ITEM_ACTION_BLK_COIN_LEAP;
            entry->actionState = 0;
            break;
        case 5:
            entry->flags |= ITEM_FLAG_SPIN | ITEM_FLAG_SPAWNED_2D | ITEM_FLAG_UNCOLLECTABLE;
            entry->action = ITEM_ACTION_BLK_ITEM_MOVE;
            entry->actionState = 0;
            break;
        case 6:
            entry->flags |= ITEM_FLAG_SPIN | ITEM_FLAG_SPAWNED_3D | ITEM_FLAG_UNCOLLECTABLE;
            entry->action = ITEM_ACTION_BLK_ITEM_MOVE;
            entry->actionState = 0;
            break;
        case 7:
            entry->flags |= ITEM_FLAG_SPIN | ITEM_FLAG_SPAWNED_2D | ITEM_FLAG_BLK_STAY_STILL |
                            ITEM_FLAG_UNCOLLECTABLE;
            entry->action = ITEM_ACTION_BLK_ITEM_MOVE;
            entry->actionState = 0;
            break;
        case 8:
            entry->flags |= ITEM_FLAG_SPIN | ITEM_FLAG_SPAWNED_2D;
            entry->action = ITEM_ACTION_MEGA_STAR_LEAP;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 1.0f;
            break;
        case 9:
            entry->flags |= ITEM_FLAG_SPIN | ITEM_FLAG_SPAWNED_3D;
            entry->action = ITEM_ACTION_MEGA_STAR_LEAP;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 1.0f;
            break;
        case 10:
            entry->action = ITEM_ACTION_ITEM_LEAP;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_LEAP_UNCOLLECTABLE | ITEM_FLAG_PERISHABLE |
                            ITEM_FLAG_LOW_PRIO | ITEM_FLAG_SPAWNED_2D;
            entry->perishTimer = 6000;
            break;
        case 11:
            entry->action = ITEM_ACTION_ITEM_LEAP;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_LEAP_UNCOLLECTABLE | ITEM_FLAG_PERISHABLE |
                            ITEM_FLAG_LOW_PRIO | ITEM_FLAG_SPAWNED_3D;
            entry->perishTimer = 6000;
            break;
        case 12:
            entry->action = ITEM_ACTION_GOLD_BAR_TOSS;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            if (camCheck3d(CAM_ID_3D))
            {
                entry->flags |= ITEM_FLAG_LEAP_UNCOLLECTABLE | ITEM_FLAG_PERISHABLE |
                                ITEM_FLAG_LOW_PRIO | ITEM_FLAG_SPAWNED_3D;
                entry->perishTimer = 6000;
            }
            else
            {
                entry->flags |= ITEM_FLAG_LEAP_UNCOLLECTABLE | ITEM_FLAG_PERISHABLE |
                                ITEM_FLAG_LOW_PRIO | ITEM_FLAG_SPAWNED_2D;
                entry->perishTimer = 6000;
            }
            switch (marioGetGravity())
            {
                case MARIO_GRAVITY_DOWN:
                    entry->flags |= ITEM_FLAG_GRAV_DOWN;
                    break;
                case MARIO_GRAVITY_UP:
                    entry->flags |= ITEM_FLAG_GRAV_UP;
                    break;
                case MARIO_GRAVITY_LEFT:
                    entry->flags |= ITEM_FLAG_GRAV_LEFT;
                    break;
                case MARIO_GRAVITY_RIGHT:
                    entry->flags |= ITEM_FLAG_GRAV_RIGHT;
                    break;
            }
            break;
        case 13:
            entry->action = ITEM_ACTION_ITEM_LEAP;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_LOW_PRIO | ITEM_FLAG_UNCOLLECTABLE | ITEM_FLAG_SPAWNED_2D;
            break;
        case 14:
            entry->action = ITEM_ACTION_ITEM_LEAP;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_LOW_PRIO | ITEM_FLAG_UNCOLLECTABLE | ITEM_FLAG_SPAWNED_3D;
            break;
        case 15:
            entry->action = ITEM_ACTION_SPACE_ITEM_TOSS;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_PERISHABLE | ITEM_FLAG_LOW_PRIO | ITEM_FLAG_SPAWNED_2D;
            entry->perishTimer = 6000;
            break;
        case 16:
            entry->action = ITEM_ACTION_SPACE_ITEM_TOSS;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_PERISHABLE | ITEM_FLAG_LOW_PRIO | ITEM_FLAG_SPAWNED_3D;
            entry->perishTimer = 6000;
            break;
        case 17:
            entry->action = ITEM_ACTION_SPACE_ITEM_TOSS;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_LOW_PRIO | ITEM_FLAG_UNCOLLECTABLE | ITEM_FLAG_SPAWNED_2D;
            break;
        case 18:
            entry->action = ITEM_ACTION_SPACE_ITEM_TOSS;
            entry->actionState = 0;
            entry->moveSpeedBounceDecay = 0.8f;
            entry->flags |= ITEM_FLAG_LOW_PRIO | ITEM_FLAG_UNCOLLECTABLE | ITEM_FLAG_SPAWNED_3D;
            break;
    }
    if (type == ITEM_ID_KEY_DAN_KEY || type == ITEM_ID_KEY_URA_DAN_KEY)
        entry->flags &= ~ITEM_FLAG_PERISHABLE;
    return entry;
}

// Keep the out-of-line deletion calls in itemLeap and itemCollectFromCatch.
#pragma dont_inline on
void itemDelete(const char * name)
{
    s32 n;
    ItemWork * work;
    ItemEntry * entry;
    s32 i;
    work = wp;
    for (i = 0, entry = work->entries, n = work->num; i < n; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i < work->num)
    {
        if (entry->icon != NULL)
            iconDelete(entry->name);
        if (entry->animPoseId != -1)
            animPoseRelease(entry->animPoseId);
        memset(entry, 0, sizeof(*entry));
    }
}

#pragma dont_inline reset

ItemEntry * itemNameToPtr(const char * name)
{
    s32 n;
    ItemWork * work;
    ItemEntry * entry;
    s32 i;
    work = wp;
    for (i = 0, entry = work->entries, n = work->num; i < n; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i < work->num)
        return entry;
    return NULL;
}

void itemPlayLeapSfx(ItemEntry * entry)
{
    Vec3 pos = {entry->position.x, entry->position.y, entry->position.z};
    if (entry->moveSpeed.y == 0.0f)
        return;

    s32 sound;
    switch (entry->type)
    {
        case ITEM_ID_WORLD_COIN:
        case ITEM_ID_WORLD_COIN_x3:
            sound = spsndSFXOn_3D("SFX_ITEM_LEAP_COIN1", &pos);
            break;
        case ITEM_ID_WORLD_KINOKO:
        case ITEM_ID_WORLD_SUPER_KINOKO:
        case ITEM_ID_WORLD_ULTRA_KINOKO:
        case ITEM_ID_WORLD_BUNSHIN_KINOKO:
            sound = spsndSFXOn_3D("SFX_ITEM_LEAP_KINOKO1", &pos);
            break;
        case ITEM_ID_KEY_STG1_KEY_00:
        case ITEM_ID_KEY_STG2_KEY_00:
        case ITEM_ID_KEY_STG2_KEY_01:
        case ITEM_ID_KEY_STG3_KEY_00:
        case ITEM_ID_KEY_STG3_KEY_01:
        case ITEM_ID_KEY_STG3_KEY_02:
        case ITEM_ID_KEY_STG4_KEY_00:
        case ITEM_ID_KEY_STG4_KEY_01:
        case ITEM_ID_KEY_STG4_KEY_02:
        case ITEM_ID_KEY_STG4_KEY_03:
        case ITEM_ID_KEY_STG5_JEWEL:
        case ITEM_ID_KEY_STG5_KEY_00:
        case ITEM_ID_KEY_STG7_KEY_00:
        case ITEM_ID_KEY_STG7_KEY_01:
        case ITEM_ID_KEY_STG7_KEY_HEAVEN:
        case ITEM_ID_KEY_URA_DAN_KEY:
        case ITEM_ID_KEY_STG8_KEY_CASTLE:
        case ITEM_ID_KEY_MAC_KEY_00:
        case ITEM_ID_KEY_DAN_KEY:
        case ITEM_ID_KEY_STG7_WATER_KEY:
            sound = spsndSFXOn_3D("SFX_ITEM_LEAP_KEY1", &pos);
            break;
        case ITEM_ID_WORLD_DOT_STAR:
            sound = spsndSFXOn_3D("SFX_I_STAR_BOUND1", &pos);
            break;
        default:
            sound = spsndSFXOn_3D("SFX_ITEM_LEAP_ITEM1", &pos);
            break;
    }
    s32 volume = (s32) (127.0f / (entry->numLeapSfxPlayed + 1));
    if (volume < 0)
        volume = 0;
    if (volume > 127)
        volume = 127;
    spsndSFX_vol(sound, (s8) volume);
    entry->numLeapSfxPlayed++;
}

void itemFall(ItemEntry * entry)
{
    f32 dt = OSTicksToMicroseconds(entry->moveDelta) / 1000000.0f;
    f32 t = OSTicksToMicroseconds(entry->moveTime) / 1000000.0f;
    f32 next = OSTicksToMicroseconds(entry->moveTime + entry->moveDelta)
               / 1000000.0f;
    f32 gravity = (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE) ? -49.0f : -490.0f;
    f32 dy = entry->moveSpeed.y * dt + gravity * (next * next - t * t);

    if (itemCheckCeiling(entry, &entry->position.x, &entry->position.y, &entry->position.z, dy))
    {
        f32 peakTime = -entry->moveSpeed.y / (2.0f * gravity);
        entry->moveTime = (OSTime) OSMicrosecondsToTicks(1000000.0f * peakTime);
    }
    else
    {
        HitObj * hit = itemCheckFloor(entry, &entry->position.x, &entry->position.y,
                                     &entry->position.z, dy);
        if (hit != NULL)
        {
            entry->moveSpeed.y = -entry->moveSpeed.y * entry->moveSpeedBounceDecay;
            if (entry->moveSpeed.y < 0.1f)
                entry->moveSpeed.y = 0.0f;
            if (hitGetAttr(hit) & 0x200)
            {
                entry->flags |= ITEM_FLAG_HIT_WATER_SURFACE;
                entry->moveSpeed.y = 0.0f;
            }
            itemPlayLeapSfx(entry);
            entry->flags &= ~ITEM_FLAG_LEAP_UNCOLLECTABLE;
            if (!entry->moveSpeed.y)
                entry->moveTime = 0;
        }
    }
}

BOOL itemLeap(ItemEntry * entry)
{
    switch (entry->actionState)
    {
        case 0:
            entry->actionState = 1;
            entry->moveTime = 0;
            switch (entry->action)
            {
                case ITEM_ACTION_BLK_COIN_LEAP:
                    entry->moveSpeed.x = 0.0f;
                    entry->moveAngle = 0.0f;
                    entry->moveSpeed.y = 340.0f;
                    break;
                case ITEM_ACTION_MEGA_STAR_LEAP:
                    entry->moveSpeed.x = 90.0f;
                    entry->moveAngle = 90.0f;
                    if (entry->flags & ITEM_FLAG_SPAWNED_3D)
                        entry->moveAngle = 180.0f;
                    entry->moveSpeed.y = 300.0f;
                    break;
                case ITEM_ACTION_ITEM_LEAP:
                    entry->moveSpeed.x = 50.0f + frand(100.0f);
                    if (entry->flags & ITEM_FLAG_SPAWNED_2D)
                    {
                        entry->moveAngle = 270.0f - marioGetPtr()->dispDirectionCurrent
                                           + camGetPtr(CAM_ID_3D)->targetAngle;
                        entry->moveAngle += irand(1000) > 500 ? 180.0f : 0.0f;
                    }
                    if (entry->flags & ITEM_FLAG_SPAWNED_3D)
                    {
                        entry->moveAngle = 270.0f - marioGetPtr()->dispDirectionCurrent
                                           + camGetPtr(CAM_ID_3D)->targetAngle;
                        entry->moveAngle += irand(1000) > 500 ? 180.0f : 0.0f;
                    }
                    entry->moveSpeed.y = 200.0f + frand(200.0f);
                    break;
                case ITEM_ACTION_GOLD_BAR_TOSS:
                    entry->moveSpeed.x = 50.0f + frand(100.0f);
                    if (entry->flags & ITEM_FLAG_SPAWNED_2D)
                    {
                        entry->moveAngle = 270.0f - marioGetPtr()->dispDirectionCurrent
                                           + camGetPtr(CAM_ID_3D)->targetAngle;
                        if (marioGetGravity() == MARIO_GRAVITY_LEFT ||
                            marioGetGravity() == MARIO_GRAVITY_UP)
                            entry->moveAngle *= -1.0f;
                    }
                    if (entry->flags & ITEM_FLAG_SPAWNED_3D)
                    {
                        entry->moveAngle = 270.0f - marioGetPtr()->dispDirectionCurrent
                                           + camGetPtr(CAM_ID_3D)->targetAngle;
                    }
                    entry->moveSpeed.y = 300.0f + frand(200.0f);
                    break;
                case ITEM_ACTION_DROP_FROM_CATCH:
                    entry->moveSpeed.x = 0.0f;
                    entry->moveSpeed.y = 0.0f;
                    break;
            }
            break;

        case 1:
        {
            Vec3 down;
            marioGetGravUnitDown(&down);
            f32 dt = OSTicksToMicroseconds(entry->moveDelta) / 1000000.0f;
            f32 t = OSTicksToMicroseconds(entry->moveTime) / 1000000.0f;
            f32 next = OSTicksToMicroseconds(entry->moveTime + entry->moveDelta)
                       / 1000000.0f;
            f32 dx = dt * (entry->moveSpeed.x * sinf(DEG_TO_RAD(entry->moveAngle)));
            f32 dz = dt * (entry->moveSpeed.x * -cosf(DEG_TO_RAD(entry->moveAngle)));
            f32 gravity = (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE) ? -49.0f : -490.0f;
            f32 dy = entry->moveSpeed.y * dt + gravity * (next * next - t * t);

            switch (entry->action)
            {
                case ITEM_ACTION_BLK_COIN_LEAP:
                    if (dy < 0.0f)
                    {
                        fn_800A0B3C(0, entry->position.x, entry->position.y,
                                     entry->position.z, 1.0f);
                        itemDelete(entry->name);
                        return true;
                    }
                    break;
                default:
                    if ((entry->behaviour == 13 || entry->behaviour == 14) && t > 1.0f)
                    {
                        entry->flags |= ITEM_FLAG_COLLECT;
                        return false;
                    }
                    break;
            }

            itemCheckWall(entry, &entry->position.x, &entry->position.y, &entry->position.z,
                          &entry->moveAngle, dx, dz, entry->moveAngle);
            if (itemCheckCeiling(entry, &entry->position.x, &entry->position.y,
                                 &entry->position.z, dy))
            {
                gravity = (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE) ? -49.0f : -490.0f;
                f32 peakTime = -entry->moveSpeed.y / (2.0f * gravity);
                entry->moveTime = (OSTime) OSMicrosecondsToTicks(1000000.0f * peakTime);
            }
            else
            {
                HitObj * hit = itemCheckFloor(entry, &entry->position.x, &entry->position.y,
                                             &entry->position.z, dy);
                if (hit != NULL)
                {
                    entry->moveSpeed.y = -entry->moveSpeed.y * entry->moveSpeedBounceDecay;
                    if (fabsf(entry->moveSpeed.y) < 0.1f)
                        entry->moveSpeed.y = 0.0f;
                    if (hitGetAttr(hit) & 0x200)
                    {
                        entry->flags |= ITEM_FLAG_HIT_WATER_SURFACE;
                        entry->moveSpeed.y = 0.0f;
                    }
                    if (entry->action == ITEM_ACTION_ITEM_LEAP ||
                        entry->action == ITEM_ACTION_GOLD_BAR_TOSS)
                        entry->moveSpeed.x *= entry->moveSpeedBounceDecay;
                    entry->moveTime = 0;
                    itemPlayLeapSfx(entry);
                    entry->flags &= ~ITEM_FLAG_LEAP_UNCOLLECTABLE;
                    if (entry->behaviour == 13 || entry->behaviour == 14)
                    {
                        entry->flags |= ITEM_FLAG_COLLECT;
                        return false;
                    }
                }
            }
            break;
        }
    }
    return false;
}

void itemSpawnBlkItem(ItemEntry * entry)
{
    Vec3 down;
    marioGetGravUnitDown(&down);
    switch (entry->actionState)
    {
        case 0:
            entry->actionState = 1;
            entry->moveTime = 0;
            spsndSFXOn_3D("SFX_MOBJ_BLOCK_ITEM_UP1",
                          &(Vec3) {entry->position.x, entry->position.y, entry->position.z});
            entry->spawnBlkYPos = entry->position.y;
            entry->moveSpeed.y = 40.0f * -down.y;
            entry->flags |= ITEM_FLAG_ASCENDING_FROM_BLK;
            break;

        case 1:
        {
            f32 dt = OSTicksToMicroseconds(entry->moveDelta) / 1000000.0f;
            // The ascent still performs both elapsed-time conversions.
            f32 t = OSTicksToMicroseconds(entry->moveTime) / 1000000.0f;
            f32 next = OSTicksToMicroseconds(entry->moveTime + entry->moveDelta)
                       / 1000000.0f;
            (void) t;
            (void) next;
            f32 dy = entry->moveSpeed.y * dt;
            entry->position.y += dy;
            if (fabsf(entry->spawnBlkYPos - entry->position.y) >= 25.0f)
            {
                entry->actionState = 2;
                entry->moveTime = 0;
                entry->position.y = entry->spawnBlkYPos + 25.0f * -down.y;
                entry->moveSpeed.y = 0.0f;
                entry->moveAngle = 90.0f;
                if (entry->flags & ITEM_FLAG_BLK_REVERSE_MOVE_DIR)
                {
                    entry->flags &= ~ITEM_FLAG_BLK_REVERSE_MOVE_DIR;
                    entry->moveAngle += 180.0f;
                }
                entry->moveSpeed.x = 80.0f;
                entry->flags &= ~ITEM_FLAG_UNCOLLECTABLE;
                if (entry->flags & ITEM_FLAG_BLK_STAY_STILL)
                {
                    entry->action = ITEM_ACTION_NULL;
                    entry->actionState = 0;
                }
                if (entry->type == ITEM_ID_WORLD_DOT_STAR)
                {
                    entry->flags |= ITEM_FLAG_SPIN | ITEM_FLAG_SPAWNED_2D;
                    entry->action = ITEM_ACTION_MEGA_STAR_LEAP;
                    entry->actionState = 0;
                    entry->moveSpeedBounceDecay = 1.0f;
                }
                entry->flags &= ~ITEM_FLAG_ASCENDING_FROM_BLK;
            }
            break;
        }

        case 2:
        {
            if (camCheck3d(CAM_ID_3D))
            {
                entry->flags &= ~ITEM_FLAG_SPAWNED_2D;
                entry->flags |= ITEM_FLAG_SPAWNED_3D;
            }
            else
            {
                entry->flags |= ITEM_FLAG_SPAWNED_2D;
                entry->flags &= ~ITEM_FLAG_SPAWNED_3D;
            }

            f32 dt = OSTicksToMicroseconds(entry->moveDelta) / 1000000.0f;
            f32 t = OSTicksToMicroseconds(entry->moveTime) / 1000000.0f;
            f32 next = OSTicksToMicroseconds(entry->moveTime + entry->moveDelta)
                       / 1000000.0f;
            f32 dx = dt * (entry->moveSpeed.x * sinf(DEG_TO_RAD(entry->moveAngle)));
            f32 dz = dt * (entry->moveSpeed.x * -cosf(DEG_TO_RAD(entry->moveAngle)));
            f32 gravity = (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE) ? -49.0f : -490.0f;
            f32 dy = entry->moveSpeed.y * dt + gravity * (next * next - t * t);

            if (itemCheckWall(entry, &entry->position.x, &entry->position.y, &entry->position.z,
                              &entry->moveAngle, dx, dz, entry->moveAngle))
                break;
            if (itemCheckCeiling(entry, &entry->position.x, &entry->position.y,
                                 &entry->position.z, dy))
            {
                gravity = (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE) ? -49.0f : -490.0f;
                f32 peakTime = -entry->moveSpeed.y / (2.0f * gravity);
                entry->moveTime = (OSTime) OSMicrosecondsToTicks(1000000.0f * peakTime);
            }
            else
            {
                HitObj * hit = itemCheckFloor(entry, &entry->position.x, &entry->position.y,
                                             &entry->position.z, dy);
                if (hit != NULL)
                {
                    entry->moveSpeed.y = 0.0f;
                    entry->moveTime = 0;
                    if (hitGetAttr(hit) & 0x200)
                        entry->flags |= ITEM_FLAG_HIT_WATER_SURFACE;
                }
            }
            break;
        }
    }
}

BOOL itemLeapSpace(ItemEntry * entry)
{
    switch (entry->actionState)
    {
        case 0:
            entry->actionState = 1;
            entry->moveTime = 0;
            entry->moveSpeed.x = 100.0f + frand(100.0f);
            entry->moveAngle = frand(360.0f);
            entry->moveAngle2 = frand(360.0f);
            entry->flags &= ~ITEM_FLAG_LEAP_UNCOLLECTABLE;
            break;

        case 1:
            if (entry->moveSpeed.x > 0.1f)
            {
                f32 dt = OSTicksToMicroseconds(entry->moveDelta) / 1000000.0f;
                f32 t = OSTicksToMicroseconds(entry->moveTime) / 1000000.0f;
                f32 next = OSTicksToMicroseconds(entry->moveTime + entry->moveDelta) / 1000000.0f;
                // US0 converts the next tick here even though this step uses only dt and t.
                (void) next;
                f32 xDir = sinf(DEG_TO_RAD(entry->moveAngle));
                f32 speedX = entry->moveSpeed.x * cosf(DEG_TO_RAD(entry->moveAngle2));
                f32 dx = dt * (speedX * xDir);
                f32 zDir = cosf(DEG_TO_RAD(entry->moveAngle));
                f32 speedZ = entry->moveSpeed.x * cosf(DEG_TO_RAD(entry->moveAngle2));
                f32 dz = dt * (speedZ * -zDir);
                f32 dy = dt * (entry->moveSpeed.x * sinf(DEG_TO_RAD(entry->moveAngle2)));
                switch (entry->behaviour)
                {
                    case 17:
                    case 18:
                        if (t > 1.0f)
                        {
                            entry->flags |= ITEM_FLAG_COLLECT;
                            return false;
                        }
                        break;
                }
                entry->moveSpeed.x *= 0.97f;
                entry->position.x += dx;
                entry->position.y += dy;
                entry->position.z += dz;
            }
            else
            {
                switch (entry->behaviour)
                {
                    case 17:
                    case 18:
                        entry->flags |= ITEM_FLAG_COLLECT;
                        return false;
                }
            }
            break;
    }
    return false;
}

// NOT_DECOMPILED fn_8007A480
// NOT_DECOMPILED itemCollectPouchItem
// NOT_DECOMPILED itemCollect

bool itemCheckCollected(const char * name)
{
    ItemEntry * entry = itemNameToPtr(name);
    if (entry == NULL)
        return false;
    return entry->action == ITEM_ACTION_POUCH_ITEM_GET;
}

// NOT_DECOMPILED itemTypeNameToId

BOOL itemCheckValidCollision(HitCheckQuery * query, HitObj * hit)
{
    u32 mask;
    u32 attr = hit->attr;
    mask = attr & query->user0;
    if (mask & 0x60000000)
        return false;
    if (mask & 0x200)
        return false;
    if (attr & 0x80000)
        return false;
    if (attr & 0x2000)
        return false;
    if (attr & 1)
        return false;
    if (attr & 0x4000000)
        return false;
    if (!(attr & 0x80000000))
        return true;
    if (hit->owner.mobj->flag0 & 0x100)
        return false;
    return !(fabsf(query->targetPos.x - hit->processedPosition.x) > 100.0f);
}

f32 itemGetGravRotation(ItemEntry * entry)
{
    if (entry->flags & ITEM_FLAG_GRAV_DOWN)
        return 0.0f;
    if (entry->flags & ITEM_FLAG_GRAV_RIGHT)
        return 90.0f;
    if (entry->flags & ITEM_FLAG_GRAV_UP)
        return 180.0f;
    if (entry->flags & ITEM_FLAG_GRAV_LEFT)
        return 270.0f;
    return 0.0f;
}

HitObj * itemCheckWall(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 * moveAngleOut,
                       f32 dx, f32 dz, f32 moveAngleIn)
{
    s32 count = 3;
    HitCheckQuery queries[3];
    Mtx34 rotation;
    Vec3 result, offset, movement, direction;
    f32 height = 18.0f * entry->scale;
    f32 width = 0.8f * height;

    *x = entry->position.x;
    *y = entry->position.y;
    *z = entry->position.z;
    *moveAngleOut = moveAngleIn;
    if (dx == 0.0f && dz == 0.0f)
        return NULL;

    PSMTXRotRad(DEG_TO_RAD(itemGetGravRotation(entry)), rotation, 'z');
    PSMTXMultVec(rotation, &(Vec3) {dx, 0.0f, dz}, &movement);
    PSVECNormalize(&movement, &direction);
    u32 mask;
    if (camCheck3d(CAM_ID_3D))
        mask = 0x40000000;
    else
        mask = 0x20000000;

    f32 distance = 0.01f + distABf(0.0f, 0.0f, dx, dz);
    f32 angle = angleABf(0.0f, 0.0f, dx, dz);
    // US0 calls both functions here even though their results are discarded.
    sin(DEG_TO_RAD(angle));
    cos(DEG_TO_RAD(angle));

    HitCheckQuery * query = queries;
    HitObj * hit;
    for (s32 i = 0; i < count; i++, query++)
    {
        offset = (Vec3) {0.0f, 0.01f + i * (height / (count - 1)), 0.0f};
        PSMTXMultVec(rotation, &offset, &offset);
        PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                 &query->targetPos);
        query->singleSided = false;
        query->user0 = mask;
        query->targetDir.x = direction.x;
        query->targetDir.y = direction.y;
        query->targetDir.z = direction.z;
        query->targetDistance = distance + width / 2.0f;
    }
    fn_80070F9C(queries, count, itemCheckValidCollision, width);

    hit = NULL;
    f32 nearest = 10000.0f;
    s32 hitIndex;
    query = queries;
    for (s32 i = 0; i < count; i++, query++)
    {
        if (query->unkHitObj != NULL && nearest > query->targetDistance)
        {
            nearest = query->targetDistance;
            hit = query->unkHitObj;
            result.x = query->hitPos.x;
            result.y = query->hitPos.y;
            result.z = query->hitPos.z;
            hitIndex = i;
        }
    }

    if (hit != NULL)
    {
        *moveAngleOut = reviseAngle(180.0f + moveAngleIn);
        offset = (Vec3) {width / 2.0f * sinf(DEG_TO_RAD(*moveAngleOut)),
                         -(0.01f + hitIndex * (height / (count - 1))),
                         width / 2.0f * -cosf(DEG_TO_RAD(*moveAngleOut))};
        PSMTXMultVec(rotation, &offset, &offset);
        *x = result.x + offset.x;
        *y = result.y + offset.y;
        *z = result.z + offset.z;
        return hit;
    }
    *x += movement.x;
    *y += movement.y;
    *z += movement.z;
    return NULL;
}

// The three probes span the width of the item in its original spawn plane.
// The floor corrects the bottom of the item, the ceiling corrects the top.
HitObj * itemCheckFloor(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 speed)
{
    s32 count = 3;
    HitCheckQuery queries[3];
    Mtx34 rotation;
    Vec3 result, offset, movement;
    f32 width = 18.0f * entry->scale;
    f32 height = width;
    Vec3 down = {0.0f, -1.0f, 0.0f};
    if (entry->type == ITEM_ID_WORLD_DOT_STAR)
        width = 0.8f * (18.0f * entry->scale);

    PSMTXRotRad(DEG_TO_RAD(itemGetGravRotation(entry)), rotation, 'z');
    PSMTXMultVec(rotation, &down, &down);
    *x = entry->position.x;
    *y = entry->position.y;
    *z = entry->position.z;
    movement = (Vec3) {speed * -down.x, speed * -down.y, speed * -down.z};
    if (PSVECDotProduct(&movement, &down) < 0.0f)
        return NULL;

    u32 mask;
    if (camCheck3d(CAM_ID_3D))
        mask = 0x40000000;
    else
        mask = 0x20000000;
    if (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE)
        mask |= 0x200;

    HitCheckQuery * query = queries;
    for (s32 i = 0; i < count; i++, query++)
    {
        query->singleSided = false;
        query->user0 = mask;
        if (entry->flags & ITEM_FLAG_SPAWNED_2D)
        {
            offset = (Vec3) {-width / 2.0f + i * (width / (count - 1)), height / 2.0f, 0.0f};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &query->targetPos);
        }
        else
        {
            offset = (Vec3) {0.0f, height / 2.0f, -width / 2.0f + i * (width / (count - 1))};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &query->targetPos);
        }
        query->targetDir.x = down.x;
        query->targetDir.y = down.y;
        query->targetDir.z = down.z;
        query->targetDistance = fabsf(speed) + height / 2.0f;
    }
    fn_80070F9C(queries, count, itemCheckValidCollision, 18.0f * entry->scale);

    f32 nearest = 10000.0f;
    HitObj * hit = NULL;
    query = queries;
    for (s32 i = 0; i < count; i++, query++)
    {
        if (query->unkHitObj != NULL && nearest > query->targetDistance)
        {
            nearest = query->targetDistance;
            hit = query->unkHitObj;
            result.x = query->hitPos.x;
            result.y = query->hitPos.y;
            result.z = query->hitPos.z;
            if (entry->flags & ITEM_FLAG_SPAWNED_2D)
                offset = (Vec3) {-width / 2.0f + i * (width / (count - 1)), 0.0f, 0.0f};
            else
                offset = (Vec3) {0.0f, 0.0f, -width / 2.0f + i * (width / (count - 1))};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECSubtract(&result, &offset, &result);
        }
    }

    if (hit != NULL)
    {
        *x = result.x;
        *y = result.y;
        *z = result.z;
        return hit;
    }
    *x += movement.x;
    *y += movement.y;
    *z += movement.z;
    return NULL;
}

HitObj * itemCheckCeiling(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 speed)
{
    s32 count = 3;
    HitCheckQuery queries[3];
    Mtx34 rotation;
    Vec3 result, offset, movement;
    f32 width = 18.0f * entry->scale;
    f32 height = width;
    Vec3 down = {0.0f, -1.0f, 0.0f};
    if (entry->type == ITEM_ID_WORLD_DOT_STAR)
        width = 0.8f * (18.0f * entry->scale);

    PSMTXRotRad(DEG_TO_RAD(itemGetGravRotation(entry)), rotation, 'z');
    PSMTXMultVec(rotation, &down, &down);
    *x = entry->position.x;
    *y = entry->position.y;
    *z = entry->position.z;
    movement = (Vec3) {speed * -down.x, speed * -down.y, speed * -down.z};
    if (PSVECDotProduct(&movement, &down) > 0.0f)
        return NULL;

    u32 mask;
    if (camCheck3d(CAM_ID_3D))
        mask = 0x40000000;
    else
        mask = 0x20000000;
    if (entry->flags & ITEM_FLAG_HIT_WATER_SURFACE)
        mask |= 0x200;

    HitCheckQuery * query = queries;
    for (s32 i = 0; i < count; i++, query++)
    {
        query->singleSided = false;
        query->user0 = mask;
        if (entry->flags & ITEM_FLAG_SPAWNED_2D)
        {
            offset = (Vec3) {-width / 2.0f + i * (width / (count - 1)), height / 2.0f, 0.0f};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &query->targetPos);
        }
        else
        {
            offset = (Vec3) {0.0f, height / 2.0f, -width / 2.0f + i * (width / (count - 1))};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &query->targetPos);
        }
        query->targetDir.x = -down.x;
        query->targetDir.y = -down.y;
        query->targetDir.z = -down.z;
        query->targetDistance = fabsf(speed) + height / 2.0f;
    }
    fn_80070F9C(queries, count, itemCheckValidCollision, 18.0f * entry->scale);

    f32 nearest = 10000.0f;
    HitObj * hit = NULL;
    query = queries;
    for (s32 i = 0; i < count; i++, query++)
    {
        if (query->unkHitObj != NULL && nearest > query->targetDistance)
        {
            nearest = query->targetDistance;
            hit = query->unkHitObj;
            result.x = query->hitPos.x;
            result.y = query->hitPos.y;
            result.z = query->hitPos.z;
            if (entry->flags & ITEM_FLAG_SPAWNED_2D)
                offset = (Vec3) {-width / 2.0f + i * (width / (count - 1)), height, 0.0f};
            else
                offset = (Vec3) {0.0f, height, -width / 2.0f + i * (width / (count - 1))};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECSubtract(&result, &offset, &result);
        }
    }

    if (hit != NULL)
    {
        *x = result.x;
        *y = result.y;
        *z = result.z;
        return hit;
    }
    *x += movement.x;
    *y += movement.y;
    *z += movement.z;
    return NULL;
}

HitObj * itemCheckNearbyCeiling(ItemEntry * item)
{
    MarioWork * mario = marioGetPtr();
    HitCheckQuery query;
    Vec3 offset;
    PSVECScale(&mario->gravUnitUp, &offset, 0.5f * fn_80130E40());
    PSVECAdd(&mario->position, &offset, &query.targetPos);
    query.targetDir.x = mario->gravUnitUp.x;
    query.targetDir.y = mario->gravUnitUp.y;
    query.targetDir.z = mario->gravUnitUp.z;
    offset.x = item->position.x - mario->position.x;
    offset.y = item->position.y - mario->position.y;
    offset.z = item->position.z - mario->position.z;
    query.targetDistance = 18.0f + PSVECDotProduct(&mario->gravUnitUp, &offset);
    if (camCheck3d(CAM_ID_3D))
        query.user0 = 0x40000000;
    else
        query.user0 = 0x20000000;
    HitObj * hit = hitCheckVecFilter(&query, itemCheckValidCollision);
    if (hit != NULL)
    {
        offset.x = query.hitPos.x - item->position.x;
        offset.y = query.hitPos.y - item->position.y;
        offset.z = query.hitPos.z - item->position.z;
        f32 distance = PSVECDotProduct(&mario->gravUnitUp, &offset);
        PSVECScale(&mario->gravUnitUp, &offset, distance - 18.0f);
        item->position.x += offset.x;
        item->position.y += offset.y;
        item->position.z += offset.z;
    }
    return hit;
}

// NOT_DECOMPILED fn_8007CEA8

ItemEntry * itemCheckCaught(f32 * distance, f32 x, f32 y, f32 z, f32 sclX, f32 sclY)
{
    MarioWork * mario = marioGetPtr();
    *distance = 10000.0f;
    ItemEntry * entry;
    ItemEntry * closest = NULL;
    entry = wp->entries;
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & ITEM_FLAG_ACTIVE))
            continue;
        if (entry->flags & (ITEM_FLAG_UNCOLLECTABLE | ITEM_FLAG_LEAP_UNCOLLECTABLE |
                            ITEM_FLAG_DISABLE_CATCH))
            continue;
        if (entry->flags & ITEM_FLAG_SHOP_DISPLAY)
            continue;
        if (entry->flags & ITEM_FLAG_CAUGHT)
            continue;
        if (entry->action == ITEM_ACTION_POUCH_ITEM_GET)
            continue;
        if ((entry->flags & ITEM_FLAG_BACKGROUND) && !(mario->flags & MARIO_FLAG_BG_MODE))
            continue;
        if (!(entry->flags & ITEM_FLAG_BACKGROUND) && (mario->flags & MARIO_FLAG_BG_MODE))
            continue;
        if (!marioCheck3d())
        {
            if (entry->flags & ITEM_FLAG_DISABLE_2D)
                continue;
        }
        else if (entry->flags & ITEM_FLAG_DISABLE_3D)
            continue;

        if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
        {
            Vec3 pos;
            Vec3 itemPos = {entry->position.x, entry->position.y, entry->position.z};
            pos.x = x;
            pos.y = y;
            pos.z = z;
            if (marioGetPaneForPos(&pos) != marioGetPaneForPos(&itemPos))
                continue;
        }
        if (entry->position.y > y)
        {
            if (entry->position.y > y + sclY)
                continue;
        }
        else if (y > 18.0f + entry->position.y)
            continue;

        f32 d;
        if (camCheck3d(CAM_ID_3D))
            d = distABf(x, z, entry->position.x, entry->position.z);
        else
            d = distABf(x, 0.0f, entry->position.x, 0.0f);
        if (d > 0.5f * (18.0f + sclX))
            continue;
        if (d < *distance)
        {
            *distance = d;
            closest = entry;
        }
    }
    return closest;
}

void itemCatch(ItemEntry * entry)
{
    entry->flagsBackup = entry->flags;
    entry->flags |= ITEM_FLAG_CAUGHT;
    entry->flags &= ~(ITEM_FLAG_FLICKER | ITEM_FLAG_PERISHABLE);
    entry->flags &= ~ITEM_FLAG_SPIN;
    entry->actionState = 0;
    entry->perishTimer = 0;
    entry->action = ITEM_ACTION_CAUGHT;
    if (entry->icon != NULL)
        entry->icon->rotation.y = 0.0f;

    if (!camCheck3d(CAM_ID_3D))
    {
        s32 i;
        ItemEntry * other = wp->entries;
        for (i = 0; i < wp->num; i++, other++)
        {
            if (!(other->flags & ITEM_FLAG_ACTIVE) || (other->flags & ITEM_FLAG_FREEZE))
                continue;
            if (other != entry && entry->type == other->type &&
                entry->position.x == other->position.x && entry->position.y == other->position.y)
            {
                other->flags |= ITEM_FLAG_FREEZE;
                iconFlagOn(other->name, 2);
            }
        }
    }
}

void itemCollectFromCatch(ItemEntry * entry)
{
    entry->flags |= ITEM_FLAG_COLLECT;
    entry->flags &= ~ITEM_FLAG_CAUGHT;
    if (!camCheck3d(CAM_ID_3D))
    {
        s32 i;
        ItemEntry * other = wp->entries;
        for (i = 0; i < wp->num; i++, other++)
        {
            if (!(other->flags & ITEM_FLAG_ACTIVE) || !(other->flags & ITEM_FLAG_FREEZE))
                continue;
            EvtVar sw = other->switchNumber;
            if (sw != 0)
            {
                if (sw >= -EVTDAT_GSWF_BASE && sw <= EVTDAT_GSWF_MAX)
                    swSet(sw + EVTDAT_GSWF_BASE);
                else if (sw >= -EVTDAT_LSWF_BASE && sw <= EVTDAT_LSWF_MAX)
                    _swSet(sw + EVTDAT_LSWF_BASE);
            }
            if (other->behaviour == 0 && other->type == ITEM_ID_WORLD_COIN)
                swGameCoinSet(other->coinSwId);
            else
                swCoinSet(other->coinSwId);
            itemDelete(other->name);
        }
    }
}

void itemDropFromCatch(ItemEntry * entry)
{
    if (entry->action != ITEM_ACTION_CAUGHT)
        return;

    entry->flags &= ~ITEM_FLAG_CAUGHT;
    entry->action = ITEM_ACTION_DROP_FROM_CATCH;
    entry->actionState = 0;
    if (entry->type >= ITEM_ID_USE_START && entry->type < ITEM_ID_USE_MAX)
    {
        entry->flags |= ITEM_FLAG_PERISHABLE | ITEM_FLAG_LOW_PRIO;
        entry->perishTimer = 6000;
    }
    else
    {
        if (entry->flagsBackup & ITEM_FLAG_PERISHABLE)
        {
            entry->flags |= ITEM_FLAG_PERISHABLE;
            entry->perishTimer = 6000;
        }
        if (entry->flagsBackup & ITEM_FLAG_LOW_PRIO)
            entry->flags |= ITEM_FLAG_LOW_PRIO;
    }
    if (!camCheck3d(CAM_ID_3D))
    {
        s32 i;
        ItemEntry * other = wp->entries;
        for (i = 0; i < wp->num; i++, other++)
        {
            if (!(other->flags & ITEM_FLAG_ACTIVE) || !(other->flags & ITEM_FLAG_FREEZE))
                continue;
            other->position.x = entry->position.x;
            other->position.y = entry->position.y;
            other->flags &= ~ITEM_FLAG_FREEZE;
            iconFlagOff(other->name, 2);
        }
    }
}

void itemSetAnim(const char * itemName, const char * animName)
{
    ItemEntry * entry = itemNameToPtr(itemName);
    if (entry != NULL && entry->animPoseId != -1)
        animPoseSetAnim(entry->animPoseId, animName, false);
}

bool itemCheckForType(s32 type)
{
    s32 i, n;
    ItemEntry * entry;
    for (i = 0, n = wp->num, entry = wp->entries; i < n; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && entry->type == type)
            return true;
    }
    return false;
}

// NOT_DECOMPILED itemActivateHappyCoin

void itemCoinRainInit()
{
    camGetPtr(marioGetPtr()->camId);
    if (wp->coinRain.active)
        return;

    if (wp->coinRain.entries == NULL)
    {
        wp->coinRain.num = 30;
        wp->coinRain.entries = smartAlloc(wp->coinRain.num * sizeof(HappyCoinEntry), 1);
        memset(wp->coinRain.entries->data, 0, wp->coinRain.num * sizeof(HappyCoinEntry));
        s32 i;
        HappyCoinEntry * coin = (HappyCoinEntry *) wp->coinRain.entries->data;
        for (i = 0; i < wp->coinRain.num; i++, coin++)
            itemActivateHappyCoin(i, coin);
    }
    else
    {
        s32 i;
        HappyCoinEntry * coin = (HappyCoinEntry *) wp->coinRain.entries->data;
        for (i = 0; i < wp->coinRain.num; i++, coin++)
        {
            if (!coin->active)
                itemActivateHappyCoin(i, coin);
        }
    }
    wp->coinRain.active = true;
    wp->coinRain.time = (u64) gp->time;
}

void itemCoinRainEnd()
{
    wp->coinRain.active = false;
}

void itemCoinRainDisp(CameraId camId, Unk param)
{
    (void) param;
    marioGetPtr();
    if (wp->coinRain.entries == NULL)
        return;

    HappyCoinEntry * coin = (HappyCoinEntry *) wp->coinRain.entries->data;
    for (s32 i = 0; i < wp->coinRain.num; i++, coin++)
    {
        if (coin->active && coin->item != NULL)
        {
            ItemEntry * item = coin->item;
            f32 scale = 1.0f;
            if (item->type == ITEM_ID_WORLD_COIN_x3)
                scale = 3.0f;
            Mtx34 model;
            PSMTXTrans(model, item->position.x, 20.0f * scale + item->position.y, item->position.z);
            animPoseDrawMtx(wp->coinRain.flowerAnimPoseId, model, 2,
                            -camGetPtr(camId)->targetAngle, 2.0f);
        }
    }
}

// NOT_DECOMPILED fn_8007DD38

void itemDeleteHappyCoinEff(ItemEntry * entry)
{
    if (!(entry->flags & ITEM_FLAG_HAPPY_COIN))
        return;
    if (wp->coinRain.entries == NULL)
        return;

    s32 n;
    HappyCoinEntry * coin;
    s32 i;
    for (i = 0, coin = (HappyCoinEntry *) wp->coinRain.entries->data, n = wp->coinRain.num;
         i < n; i++, coin++)
    {
        if (coin->active && coin->item != NULL && strcmp(coin->item->name, entry->name) == 0)
        {
            coin->active = false;
            effSoftDelete(coin->eff);
            coin->eff = NULL;
            coin->item = NULL;
            break;
        }
    }
}

}
