/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/evt_door.h>
#include <spm/seqdrv.h>
#include <spm/shadowdrv.h>
#include <spm/evt_msg.h>
#include <spm/fontmgr.h>
#include <spm/msgdrv.h>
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
#include <spm/mario_motion.h>
#include <spm/pausewin.h>
#include <spm/windowdrv.h>
#include <spm/wpadmgr.h>
#include <wii/wpad.h>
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

bool fn_8012A920();
void fn_8007DD38();

void fn_8007A480(WinmgrEntry * window);

EffEntry * fn_8024D1A8(s32 param);
void fn_8007CEA8(MobjEntry * mobj);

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

void itemAnimPoseDisp(s32 camId, void * param)
{
    ItemEntry * entry = (ItemEntry *) param;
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
bool fn_80115014();
bool fn_801150A8();
bool fn_8011513C();
bool fn_801151E8();
bool fn_80115328();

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

static inline void sortCorners(Vec3 * minimum, Vec3 * maximum)
{
    f32 temp;
    if (minimum->x > maximum->x)
    {
        temp = minimum->x;
        minimum->x = maximum->x;
        maximum->x = temp;
    }
    if (minimum->y > maximum->y)
    {
        temp = minimum->y;
        minimum->y = maximum->y;
        maximum->y = temp;
    }
    if (minimum->z > maximum->z)
    {
        temp = minimum->z;
        minimum->z = maximum->z;
        maximum->z = temp;
    }
}

static inline s32 rangesOverlap(f32 low, f32 high, f32 minimum, f32 maximum)
{
    if (low < minimum && high > minimum)
        return 1;
    if (low < maximum && high > maximum)
        return 1;
    if (minimum < low && maximum > low)
        return 1;
    if (minimum < high && maximum > high)
        return 1;
    return 0;
}

static inline bool itemCheckForAction(s32 action)
{
    ItemEntry * entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & ITEM_FLAG_ACTIVE) && entry->action == action)
            break;
    }
    return i < wp->num;
}

void itemMain()
{
    MarioWork * mp = marioGetPtr();
    Mtx34 rotation;
    Vec3 down;
    Vec3 minimum = {0.0f, 0.0f, 0.0f};
    Vec3 maximum;
    minimum.x = -fn_80130D24() / 2.0f;
    minimum.z = -fn_80130D24() / 2.0f;
    maximum.x = fn_80130D24() / 2.0f;
    maximum.y = fn_80130E40();
    maximum.z = fn_80130D24() / 2.0f;
    marioGetGravUnitDown(&down);
    PSMTXRotRad(DEG_TO_RAD(angleABf(0.0f, 0.0f, down.x, down.y)), rotation, 'z');
    PSMTXMultVec(rotation, &minimum, &minimum);
    PSMTXMultVec(rotation, &maximum, &maximum);
    PSVECAdd(&minimum, &mp->position, &minimum);
    PSVECAdd(&maximum, &mp->position, &maximum);
    sortCorners(&minimum, &maximum);

    ItemEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        bool collect = false;
        Vec3 low = {-9.0f, 0.0f, -9.0f};
        Vec3 high = {9.0f, 18.0f, 9.0f};
        Vec3 position;
        position.x = entry->position.x;
        position.y = entry->position.y;
        position.z = entry->position.z;
        if (!(entry->flags & ITEM_FLAG_ACTIVE) || (entry->flags & ITEM_FLAG_FREEZE))
            continue;

        if (entry->type == ITEM_ID_WORLD_DOT_STAR && entry->action == ITEM_ACTION_MEGA_STAR_LEAP)
            entry->scale += (2.0f - entry->scale) / 8.0f;
        PSVECScale(&low, &low, entry->scale);
        PSVECScale(&high, &high, entry->scale);
        PSMTXRotRad(DEG_TO_RAD(itemGetGravRotation(entry)), rotation, 'z');
        PSMTXMultVec(rotation, &low, &low);
        PSMTXMultVec(rotation, &high, &high);
        PSVECAdd(&low, &position, &low);
        PSVECAdd(&high, &position, &high);
        sortCorners(&low, &high);

        if (camCheck3d(CAM_ID_3D))
        {
            if (rangesOverlap(low.x, high.x, minimum.x, maximum.x) &&
                rangesOverlap(low.y, high.y, minimum.y, maximum.y) &&
                rangesOverlap(low.z, high.z, minimum.z, maximum.z))
                collect = true;
        }
        else
        {
            // In 2D, ignore the axis that points into the screen.
            // MWCC copies the first three floats of the camera row as in item_event_data.c.
            Vec3 view = *(const Vec3 *) camGetPtr(CAM_ID_3D)->viewMtx[2];
            if (fabsf(view.x) < fabsf(view.z))
            {
                if (rangesOverlap(low.x, high.x, minimum.x, maximum.x) &&
                    rangesOverlap(low.y, high.y, minimum.y, maximum.y))
                    collect = true;
            }
            else
            {
                if (rangesOverlap(low.z, high.z, minimum.z, maximum.z) &&
                    rangesOverlap(low.y, high.y, minimum.y, maximum.y))
                    collect = true;
            }
        }

        // Only one pouch item can be collected at a time.
        if (itemCheckForAction(ITEM_ACTION_POUCH_ITEM_GET))
            collect = false;
        if (camCheck3d(CAM_ID_3D))
        {
            if (entry->flags & ITEM_FLAG_DISABLE_3D)
                collect = false;
        }
        else
        {
            if (entry->flags & ITEM_FLAG_DISABLE_2D)
                collect = false;
        }
        if (!evtDoorGetActiveDoorDesc() &&
            camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
        {
            if (mp->pane != marioGetPaneForPos(&(Vec3) {entry->position.x, entry->position.y,
                                                        entry->position.z}))
                collect = false;
        }
        if (seqGetSeq() != SEQ_GAME)
            collect = false;
        if ((entry->flags & ITEM_FLAG_BACKGROUND) && !(mp->flags & MARIO_FLAG_BG_MODE))
            collect = false;
        if (!(entry->flags & ITEM_FLAG_BACKGROUND) && (mp->flags & MARIO_FLAG_BG_MODE))
            collect = false;
        if (entry->flags & (ITEM_FLAG_UNCOLLECTABLE | ITEM_FLAG_LEAP_UNCOLLECTABLE))
            collect = false;
        if (entry->flags & ITEM_FLAG_SHOP_DISPLAY)
            collect = false;
        if (entry->flags & ITEM_FLAG_CAUGHT)
            collect = false;
        if (!fn_8012A920())
            collect = false;
        if (marioKeyOffChk() || marioCtrlOffChk())
            collect = false;
        if (entry->flags & ITEM_FLAG_COLLECT)
        {
            entry->flags &= ~ITEM_FLAG_COLLECT;
            collect = true;
        }
        if (spmarioGetSystemLevel())
            collect = false;

        if (collect)
        {
            Vec3 itemPos;
            itemPos.x = entry->position.x;
            itemPos.y = entry->position.y;
            itemPos.z = entry->position.z;
            if (entry->type >= ITEM_ID_WORLD_COIN && entry->type < ITEM_ID_KEY_START)
            {
                entry->action = ITEM_ACTION_ITEM_GET;
                entry->actionState = 0;
            }
            else
            {
                entry->action = ITEM_ACTION_POUCH_ITEM_GET;
                entry->actionState = 0;
                spsndSFXOn_3D("SFX_ITEM_GET_ITEM1", &itemPos);
            }
        }

        bool moving;
        if (spmarioGetSystemLevel())
            moving = false;
        else
            moving = !(entry->flags & ITEM_FLAG_PAUSE_PHYSICS);
        // US0 updates the clock on paused frames with zero elapsed movement time.
        if (!moving)
        {
            entry->time_0x68 = (u64) gp->time;
            entry->moveDelta = 0;
            entry->moveTime += entry->moveDelta;
            entry->time_0x60 = entry->time_0x68;
        }
        else
        {
            entry->time_0x68 = (u64) gp->time;
            entry->moveDelta = (OSTime) (entry->time_0x68 - entry->time_0x60);
            entry->moveTime += entry->moveDelta;
            entry->time_0x60 = entry->time_0x68;
        }

        switch (entry->action)
        {
            case ITEM_ACTION_FALL:
                itemFall(entry);
                break;
            case ITEM_ACTION_BLK_COIN_LEAP:
            case ITEM_ACTION_MEGA_STAR_LEAP:
            case ITEM_ACTION_ITEM_LEAP:
            case ITEM_ACTION_GOLD_BAR_TOSS:
            case ITEM_ACTION_DROP_FROM_CATCH:
                if (itemLeap(entry))
                    continue;
                break;
            case ITEM_ACTION_BLK_ITEM_MOVE:
                itemSpawnBlkItem(entry);
                break;
            case ITEM_ACTION_DELETE:
                itemDelete(entry->name);
                continue;
            case ITEM_ACTION_POUCH_ITEM_GET:
                if (itemCollectPouchItem(entry))
                    continue;
                break;
            case ITEM_ACTION_ITEM_GET:
                if (itemCollect(i, entry))
                    continue;
                break;
            case ITEM_ACTION_SPACE_ITEM_TOSS:
                if (itemLeapSpace(entry))
                    continue;
                break;
            default:
                break;
        }

        if (entry->flags & ITEM_FLAG_PERISHABLE)
        {
            if (marioKeyOffChk() || marioCtrlOffChk())
            {
                entry->flags &= ~ITEM_FLAG_FLICKER;
            }
            else
            {
                entry->perishTimer -= OSTicksToMilliseconds(entry->moveDelta);
                if ((s64) entry->perishTimer <= 0)
                {
                    entry->action = ITEM_ACTION_DELETE;
                    entry->actionState = 0;
                }
                else if ((s64) entry->perishTimer <= 2000)
                {
                    entry->flags |= ITEM_FLAG_FLICKER;
                }
            }
        }

        if (!(entry->flags & (ITEM_FLAG_DISABLE_SHADOW | ITEM_FLAG_INVISIBLE)))
            shadowEntry(entry->position.x, entry->position.y, entry->position.z, 12.5f);

        if (entry->icon != NULL)
        {
            iconSetPos(entry->name, entry->position.x, entry->position.y, entry->position.z);
            iconSetScale(entry->name, entry->scale);
            if ((entry->flags & ITEM_FLAG_SPIN) && !(entry->flags & ITEM_FLAG_ASCENDING_FROM_BLK))
            {
                entry->icon->rotation.y += 4.5f;
                if (entry->icon->rotation.y > 360.0f)
                    entry->icon->rotation.y -= 360.0f;
            }

            if (entry->flags & ITEM_FLAG_INVISIBLE)
            {
                iconFlagOn(entry->name, 2);
            }
            else if (entry->flags & ITEM_FLAG_FLICKER)
            {
                if ((gp->frameCounter >> 2) & 1)
                    iconFlagOn(entry->name, 2);
                else
                    iconFlagOff(entry->name, 2);
            }
            else
            {
                iconFlagOff(entry->name, 2);
            }
            if (entry->flags & ITEM_FLAG_SEARCH_HIGHLIGHT)
                iconFlagOn(entry->name, 0x100000);
            else
                iconFlagOff(entry->name, 0x100000);

            if (!evtDoorGetActiveDoorDesc() &&
                camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
            {
                if (mp->pane != marioGetPaneForPos(&(Vec3) {entry->position.x, entry->position.y,
                                                            entry->position.z}))
                    iconFlagOn(entry->name, 2);
            }

            entry->icon->rotation.z = itemGetGravRotation(entry);
            CamEntry * cam = camGetPtr(CAM_ID_3D);
            if (entry->flags & ITEM_FLAG_DISABLE_2D)
                iconSetAlpha(entry->name, (u8) (255.0f * cam->unknown_0xe8));
            if (entry->flags & ITEM_FLAG_DISABLE_3D)
                iconSetAlpha(entry->name, (u8) (255.0f * cam->unknown_0xec));
        }

        if (entry->animPoseId != -1)
        {
            bool hidden = false;
            if ((entry->flags & ITEM_FLAG_FLICKER) && (((gp->frameCounter + i) >> 3) & 1))
                hidden = true;
            if (!hidden)
            {
                animPoseMain(entry->animPoseId);
                if (entry->flags & ITEM_FLAG_DISPLAY_ANIMPOSE_COLLECTED)
                {
                    dispEntry(CAM_ID_7, 7,
                              dispCalcZ(&(Vec3) {entry->position.x, entry->position.y,
                                                 entry->position.z}),
                              itemAnimPoseDisp, entry);
                }
                else
                {
                    dispEntry(CAM_ID_3D, 7,
                              dispCalcZ(&(Vec3) {entry->position.x, entry->position.y,
                                                 entry->position.z}),
                              itemAnimPoseDisp, entry);
                }
            }
        }

        if (entry->position.y < -5000.0f)
            itemDelete(entry->name);
    }
    fn_8007DD38();
}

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

void fn_8007A480(WinmgrEntry * window)
{
    u16 lines;
    // The original expects the formatted item message to fit in this buffer.
    char msg[1024];
    ItemEntry * item = (ItemEntry *) window->param;
    const char * name = msgSearch(itemDataTable[item->type].nameMsg);
    s32 type = item->type;
    if (type >= ITEM_ID_CARD_START && type < ITEM_ID_CARD_MAX)
    {
        sprintf(msg, msgSearch("card_get"), name);
        evtMsgFmtStr(msg, name);
    }
    else if (type >= ITEM_ID_MAP_START && type < ITEM_ID_MAP_MAX)
    {
        sprintf(msg, msgSearch("map_get"), name);
        evtMsgFmtStr(msg, name);
    }
    else
    {
        sprintf(msg, msgSearch("item_get"), name);
        evtMsgFmtStr(msg, name);
    }

    s32 width = FontGetMessageWidthLine(msg, &lines);
    if (width + 20 > window->scale.x)
    {
        window->scale.x = width + 20;
        window->pos.x = -(width + 20) / 2;
    }
    window->scale.y = window->desc->scale.y + lines * 24;

    if (!winMgrAction(wp->winmgrEntryId))
    {
        FontDrawStart();
        FontDrawColor((GXColor) {0, 0, 0, 255});
        FontDrawMessage(-width / 2, window->pos.y - 8, msg);
    }
}

void marioAdjustMoveDir();
void fn_80175D44();
void fn_80151DE0();
void fn_80128F9C();
EffEntry * fn_80093C74(s32 type, f32 x, f32 y, f32 z, f32 angle);
s32 fn_8003B988(WindowDesc * desc);
void fn_8003BA6C(s32 id, void * param);
void fn_8003BB3C(s32 id, s32 priority);
void fn_801874B4(PausewinEntry * entry);
void fn_80187818(PausewinEntry * entry);
void fn_8023A9F4(s32 arg0, s32 arg1, s32 arg2);
void fn_80239084(s32 arg0, s32 arg1);
void fn_8023AAE8(s32 arg0, s32 arg1);
void fn_80239180(s32 arg);

enum
{
    ITEM_POUCH_START,
    ITEM_POUCH_WAIT_CLOSE,
    ITEM_POUCH_CARD_TUTORIAL,
    ITEM_POUCH_FULL,
    ITEM_POUCH_FULL_SELECT
};

static WindowDesc itemGetWindowDesc = {
    0, 0, 11, {-175, 162}, {350, 42}, {0xe1, 0xd7, 0x9b, 0xff}, NULL, fn_8007A480
};

// Frames until the music for a collected item fades out. -1 once it has.
static s32 itemGetMusicTimer;

static inline void itemFadeCollectMusic()
{
    spsndBGMOff_f_d_alt(2, 500);
    fn_8023AAE8(0, 1000);
    fn_8023AAE8(1, 1000);
    fn_80239180(1000);
}

static inline void itemCloseCollectWindows()
{
    winMgrCloseAutoDelete(wp->winmgrEntryId);
    if (wp->msgBoxPausewinId != -1)
        pausewinDelete(wp->msgBoxPausewinId);
}

// Sets the switch that stops a collected item from appearing again.
static inline void itemSetCollectedSwitch(ItemEntry * entry)
{
    if (entry->switchNumber != 0)
    {
        if (entry->switchNumber >= -EVTDAT_GSWF_BASE && entry->switchNumber <= EVTDAT_GSWF_MAX)
            swSet(entry->switchNumber + EVTDAT_GSWF_BASE);
        else if (entry->switchNumber >= -EVTDAT_LSWF_BASE &&
                 entry->switchNumber <= EVTDAT_LSWF_MAX)
            _swSet(entry->switchNumber + EVTDAT_LSWF_BASE);
    }
}

// Records a collected pouch item, removes the copies it covers in 2D and runs its script.
static inline void itemFinishPickup(ItemEntry * entry)
{
    itemSetCollectedSwitch(entry);
    if (!camCheck3d(CAM_ID_3D))
    {
        ItemEntry * other;
        s32 i;
        for (i = 0, other = wp->entries; i < wp->num; i++, other++)
        {
            if ((other->flags & ITEM_FLAG_ACTIVE) && entry != other &&
                entry->type == other->type && entry->position.x == other->position.x &&
                entry->position.y == other->position.y)
                itemDelete(other->name);
        }
    }
    if (entry->pickupScript != NULL)
        evtEntry(entry->pickupScript, 0, 0);
}

// Ends the collection effect and returns control to the player.
static inline void itemEndCollection(MarioWork * mp)
{
    effSoftDelete(wp->itemGetEff);
    fn_80151DE0();
    if (!(mp->flags & 0x30000) && mp->motionId != MOT_13 && mp->motionId != MOT_CROUCH)
        fn_80128F9C();
    else
        fn_80125C2C();
    spmarioSystemLevel(0);
    marioCtrlOn();
    marioKeyOn();
}

static inline EffEntry * itemPouchEffect(ItemEntry * entry, const Vec3 * down)
{
    s32 effectType;
    Vec3 camDir = *(Vec3 *) camGetPtr(CAM_ID_3D)->viewMtx[2];
    if (entry->type < ITEM_ID_KEY_MAX)
        effectType = 2;
    else if (entry->type < ITEM_ID_USE_MAX)
        effectType = 4;
    else if (entry->type < ITEM_ID_CHAR_MAX)
        effectType = 0;
    else if (entry->type < ITEM_ID_FAIRY_MAX)
        effectType = 1;
    else
        effectType = 3;
    return fn_80093C74(effectType,
                        entry->position.x - 9.0f * down->x - 10.0f * camDir.x,
                        entry->position.y - 9.0f * down->y - 10.0f * camDir.y,
                        entry->position.z - 9.0f * down->z - 10.0f * camDir.z,
                        angleABf(0.0f, 0.0f, down->x, down->y));
}

s32 itemCollectPouchItem(ItemEntry * entry)
{
    Vec3 down;
    MarioWork * mp = marioGetPtr();
    marioGetGravUnitDown(&down);
    switch (entry->actionState)
    {
        case ITEM_POUCH_START:
        {
            spmarioSystemLevel(2);
            marioKeyOff();
            marioCtrlOff();
            marioAdjustMoveDir();
            if (mp->flags & 0x100000)
            {
                fn_80175D44();
                marioChgMot(MOT_STAY);
            }
            if (!(mp->flags & 0x130000) && mp->motionId != MOT_13 && mp->motionId != MOT_CROUCH)
            {
                // US0 assumes the current pose name fits in the 64-byte buffer.
                strcpy(wp->marioPrevPoseName, mp->curPoseName);
                marioChgPose("I_2");
            }
            else
                fn_80125BD0();

            // Hold the item above the player's head.
            f32 height = 10.0f + marioGetHeight();
            if (mp->miscFlags & 0x800000)
                height += 30.0f;
            entry->position.x = mp->position.x - height * down.x;
            entry->position.y = mp->position.y - height * down.y;
            entry->position.z = mp->position.z - height * down.z;
            entry->scale = 1.0f;
            entry->flags &= ~(ITEM_FLAG_FLICKER | ITEM_FLAG_PERISHABLE);
            entry->flags &= ~(ITEM_FLAG_GRAV_DOWN | ITEM_FLAG_GRAV_UP | ITEM_FLAG_GRAV_LEFT |
                              ITEM_FLAG_GRAV_RIGHT);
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

            wp->itemGetEff = itemPouchEffect(entry, &down);
            if (fn_800E1398())
            {
                if (entry->icon != NULL)
                    iconFlagOn(entry->name, 0x100);
                if (entry->animPoseId != -1)
                    entry->flags |= ITEM_FLAG_DISPLAY_ANIMPOSE_COLLECTED;
            }
            entry->flags &= ~ITEM_FLAG_SPIN;
            if (entry->icon != NULL)
                entry->icon->rotation.y = 0.0f;

            if (entry->type == ITEM_ID_KEY_STG4_HELMET)
                wp->tutorialMsgWindowId = msgWindow_Entry(msgSearch("mac_4_0_034"), NULL, 0);
            else
            {
                wp->winmgrEntryId = fn_8003B988(&itemGetWindowDesc);
                winMgrOpen(wp->winmgrEntryId);
                fn_8003BA6C(wp->winmgrEntryId, entry);
                fn_8003BB3C(wp->winmgrEntryId, 0);
                // Cards and maps do not show a description box.
                if ((entry->type >= ITEM_ID_CARD_START && entry->type < ITEM_ID_CARD_MAX) ||
                    (entry->type >= ITEM_ID_MAP_START && entry->type < ITEM_ID_MAP_MAX))
                    wp->msgBoxPausewinId = -1;
                else
                {
                    wp->msgBoxPausewinId = pausewinEntry(-262.0f, 124.0f, 524.0f, 80.0f, true, 0, 0,
                                                         fn_801874B4, pausewinMsgBoxMain,
                                                         pausewinMsgBoxDisp, NULL, fn_80187818);
                    pausewinGetEntry(wp->msgBoxPausewinId)->flags |= 0x80;
                    pausewinSetMessage(pausewinGetEntry(wp->msgBoxPausewinId), entry->type, NULL);
                    pausewinAppear(wp->msgBoxPausewinId);
                }

                // Move the windows to the bottom if the player is in the upper part of the screen.
                if ((entry->type >= ITEM_ID_CARD_START && entry->type < ITEM_ID_CARD_MAX) ||
                    (entry->type >= ITEM_ID_MAP_START && entry->type < ITEM_ID_MAP_MAX))
                {
                    if (mp->framebufferPos.y < 300)
                        winMgrSetSize(wp->winmgrEntryId, itemGetWindowDesc.pos.x,
                                      itemGetWindowDesc.pos.y - 245, itemGetWindowDesc.scale.x,
                                      itemGetWindowDesc.scale.y);
                    else
                        winMgrSetSize(wp->winmgrEntryId, itemGetWindowDesc.pos.x,
                                      itemGetWindowDesc.pos.y - 50, itemGetWindowDesc.scale.x,
                                      itemGetWindowDesc.scale.y);
                }
                else if (mp->framebufferPos.y < 300)
                {
                    winMgrSetSize(wp->winmgrEntryId, itemGetWindowDesc.pos.x,
                                  itemGetWindowDesc.pos.y - 245, itemGetWindowDesc.scale.x,
                                  itemGetWindowDesc.scale.y);
                    pausewinGetEntry(wp->msgBoxPausewinId)->pos.y -= 245.0f;
                }
            }

            if (entry->type >= ITEM_ID_FAIRY_START && entry->type < ITEM_ID_FAIRY_MAX)
            {
                spsndBGMOn(18, "BGM_FF_FAIRLIN_GET1");
                itemGetMusicTimer = gp->fps * 3;
            }
            else if (entry->type >= ITEM_ID_KEY_START && entry->type < ITEM_ID_KEY_MAX)
            {
                spsndBGMOn(18, "BGM_FF_KEYITEM_GET1");
                itemGetMusicTimer = gp->fps * 2;
            }
            else if (entry->type >= ITEM_ID_CARD_START && entry->type < ITEM_ID_CARD_MAX)
            {
                spsndBGMOn(18, "BGM_FF_CARD_GET1");
                itemGetMusicTimer = gp->fps / 2 + gp->fps * 2;
            }
            else
            {
                spsndBGMOn(18, "BGM_FF_ITEM_GET1");
                itemGetMusicTimer = gp->fps;
            }
            fn_8023A9F4(0, 0, 250);
            fn_8023A9F4(1, 0, 250);
            fn_80239084(0, 250);
            if (pouchAddItem(entry->type))
                entry->actionState = ITEM_POUCH_WAIT_CLOSE;
            else
                entry->actionState = ITEM_POUCH_FULL;
            break;
        }
        case ITEM_POUCH_WAIT_CLOSE:
            if (entry->type != ITEM_ID_KEY_STG4_HELMET && winMgrAction(wp->winmgrEntryId))
                break;
            if (--itemGetMusicTimer == 0)
            {
                itemFadeCollectMusic();
                itemGetMusicTimer = -1;
            }
            if (entry->type == ITEM_ID_KEY_STG4_HELMET)
            {
                if (windowCheckID(wp->tutorialMsgWindowId))
                    break;
            }
            else if (!(wpadGetButtonsPressed(0) & (WPAD_BTN_A | WPAD_BTN_1 | WPAD_BTN_2)))
                break;
            if (itemGetMusicTimer >= 0)
                itemFadeCollectMusic();
            if (entry->type != ITEM_ID_KEY_STG4_HELMET)
                itemCloseCollectWindows();
            itemFinishPickup(entry);
            if (entry->type >= ITEM_ID_CARD_START && entry->type < ITEM_ID_CARD_MAX &&
                evtGetValue(NULL, 399 - EVTDAT_GSWF_BASE) == 0)
            {
                evtSetValue(NULL, 399 - EVTDAT_GSWF_BASE, 1);
                wp->tutorialMsgWindowId = msgWindow_Entry(msgSearch("kaisetsu_card"), NULL, 0);
                entry->actionState = ITEM_POUCH_CARD_TUTORIAL;
                break;
            }
            itemDelete(entry->name);
            itemEndCollection(mp);
            return 1;
        case ITEM_POUCH_CARD_TUTORIAL:
            if (windowCheckID(wp->tutorialMsgWindowId))
                break;
            itemDelete(entry->name);
            itemEndCollection(mp);
            return 1;
        case ITEM_POUCH_FULL:
            if (winMgrAction(wp->winmgrEntryId))
                break;
            if (--itemGetMusicTimer == 0)
            {
                itemFadeCollectMusic();
                itemGetMusicTimer = -1;
            }
            if (!(wpadGetButtonsPressed(0) & (WPAD_BTN_A | WPAD_BTN_1 | WPAD_BTN_2)))
                break;
            if (itemGetMusicTimer >= 0)
                itemFadeCollectMusic();
            itemCloseCollectWindows();
            wp->invFullSelect = winMgrSelectEntry(1, entry->type, 0x201);
            entry->actionState = ITEM_POUCH_FULL_SELECT;
            break;
        case ITEM_POUCH_FULL_SELECT:
        {
            s32 result = winMgrSelect(wp->invFullSelect);
            s32 index = winMgrSelectGetIndex(wp->invFullSelect);
            if (result == 0)
                break;
            winMgrSelectDelete(wp->invFullSelect);
            if (result == -1 || index == 0)
            {
                // The new item was not kept, so it drops back into the world.
                if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
                {
                    entry->action = ITEM_ACTION_SPACE_ITEM_TOSS;
                    entry->actionState = 0;
                }
                else
                {
                    entry->action = ITEM_ACTION_ITEM_LEAP;
                    entry->actionState = 0;
                    itemCheckNearbyCeiling(entry);
                }
                entry->time_0x68 = (u64) gp->time;
                entry->time_0x60 = (u64) gp->time;
                entry->moveDelta = 0;
                entry->moveTime = 0;
                entry->moveSpeedBounceDecay = 0.8f;
                entry->numLeapSfxPlayed = 0;
                entry->flags &= ~ITEM_FLAG_HIT_WATER_SURFACE;
                if (!(entry->flags & (ITEM_FLAG_SPAWNED_2D | ITEM_FLAG_SPAWNED_3D)))
                {
                    if (camCheck3d(CAM_ID_3D))
                        entry->flags |= ITEM_FLAG_SPAWNED_3D;
                    else
                        entry->flags |= ITEM_FLAG_SPAWNED_2D;
                }
                if (entry->flags & ITEM_FLAG_BACKGROUND)
                    entry->scale = 0.4f;
                if (entry->icon != NULL)
                    iconFlagOff(entry->name, 0x100);
                if (entry->animPoseId != -1)
                    entry->flags &= ~ITEM_FLAG_DISPLAY_ANIMPOSE_COLLECTED;
                entry->flags |= ITEM_FLAG_PERISHABLE | ITEM_FLAG_LOW_PRIO;
                entry->flags |= ITEM_FLAG_LEAP_UNCOLLECTABLE;
                entry->flags &= ~ITEM_FLAG_UNCOLLECTABLE;
                entry->perishTimer = 6000;
                itemEndCollection(mp);
                return 1;
            }

            // Drop the selected item and keep the new one.
            itemFinishPickup(entry);
            itemCheckNearbyCeiling(entry);
            ItemEntry * dropped;
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            {
                if (camCheck3d(CAM_ID_3D))
                    dropped = itemEntry(NULL, result, 16, entry->position.x, entry->position.y,
                                        entry->position.z, NULL, 0);
                else
                    dropped = itemEntry(NULL, result, 15, entry->position.x, entry->position.y,
                                        entry->position.z, NULL, 0);
            }
            else
            {
                if (camCheck3d(CAM_ID_3D))
                    dropped = itemEntry(NULL, result, 11, entry->position.x, entry->position.y,
                                        entry->position.z, NULL, 0);
                else
                    dropped = itemEntry(NULL, result, 10, entry->position.x, entry->position.y,
                                        entry->position.z, NULL, 0);
            }
            dropped->flags |= entry->flags & ITEM_FLAG_BACKGROUND;
            dropped->flags |= entry->flags & (ITEM_FLAG_GRAV_DOWN | ITEM_FLAG_GRAV_UP |
                                              ITEM_FLAG_GRAV_LEFT | ITEM_FLAG_GRAV_RIGHT);
            dropped->scale = entry->scale;
            if (dropped->flags & ITEM_FLAG_BACKGROUND)
                dropped->scale = 0.4f;
            pouchRemoveItem(result);
            pouchAddItem(entry->type);
            itemDelete(entry->name);
            itemEndCollection(mp);
            return 1;
        }
    }
    return 0;
}

EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z);
EffEntry * fn_8025240C(s32 type, f32 x, f32 y, f32 z, f32 scale);

enum
{
    ITEM_COLLECT_TUTORIAL_OPEN = 10
};

// Opens the explanation shown the first time an item is collected.
static inline void itemOpenTutorial(ItemEntry * entry, const char * msgName)
{
    wp->tutorialMsgWindowId = msgWindow_Entry(msgSearch(msgName), NULL, 0);
    entry->actionState = ITEM_COLLECT_TUTORIAL_OPEN;
}

// Records a collected item or coin so that it does not appear again.
static inline void itemRecordCollected(ItemEntry * entry)
{
    itemSetCollectedSwitch(entry);
    if (entry->behaviour == 0 && entry->type == ITEM_ID_WORLD_COIN)
        swGameCoinSet(entry->coinSwId);
    else
        swCoinSet(entry->coinSwId);
}

s32 itemCollect(s32 entryId, ItemEntry * entry)
{
    MarioWork * mp = marioGetPtr();
    switch (entry->actionState)
    {
        case 0:
        {
            s32 type = entry->type;
            if (type == ITEM_ID_WORLD_KINOKO)
            {
                if (evtGetValue(NULL, 392 - EVTDAT_GSWF_BASE) == 0)
                {
                    evtSetValue(NULL, 392 - EVTDAT_GSWF_BASE, 1);
                    itemOpenTutorial(entry, "kaisetsu_kinoko");
                }
            }
            else if (type == ITEM_ID_WORLD_BUNSHIN_KINOKO)
            {
                if (evtGetValue(NULL, 398 - EVTDAT_GSWF_BASE) == 0)
                {
                    evtSetValue(NULL, 398 - EVTDAT_GSWF_BASE, 1);
                    itemOpenTutorial(entry, "kaisetsu_dots");
                }
            }
            else if (type == ITEM_ID_WORLD_DOT_STAR)
            {
                if (evtGetValue(NULL, 393 - EVTDAT_GSWF_BASE) == 0)
                {
                    evtSetValue(NULL, 393 - EVTDAT_GSWF_BASE, 1);
                    itemOpenTutorial(entry, "kaisetsu_star");
                }
            }
            else if (type == ITEM_ID_WORLD_SPEED_FLOWER)
            {
                if (evtGetValue(NULL, 394 - EVTDAT_GSWF_BASE) == 0)
                {
                    evtSetValue(NULL, 394 - EVTDAT_GSWF_BASE, 1);
                    itemOpenTutorial(entry, "kaisetsu_speed");
                }
            }
            else if (type == ITEM_ID_WORLD_SLOW_FLOWER)
            {
                if (evtGetValue(NULL, 395 - EVTDAT_GSWF_BASE) == 0)
                {
                    evtSetValue(NULL, 395 - EVTDAT_GSWF_BASE, 1);
                    itemOpenTutorial(entry, "kaisetsu_slow");
                }
            }
            else if (type == ITEM_ID_WORLD_HAPPY_FLOWER)
            {
                if (evtGetValue(NULL, 396 - EVTDAT_GSWF_BASE) == 0)
                {
                    evtSetValue(NULL, 396 - EVTDAT_GSWF_BASE, 1);
                    itemOpenTutorial(entry, "kaisetsu_happy");
                }
            }
            if (entry->actionState != 0)
            {
                spmarioSystemLevel(2);
                marioKeyOff();
                marioCtrlOff();
                marioAdjustMoveDir();
            }
            break;
        }
    }
    if (entry->actionState == ITEM_COLLECT_TUTORIAL_OPEN)
    {
        if (windowCheckID(wp->tutorialMsgWindowId))
            return 1;
        spmarioSystemLevel(0);
        marioCtrlOn();
        marioKeyOn();
    }

    if (itemDataTable[entry->type].xpGain != 0 && !(entry->flags & ITEM_FLAG_NO_XP_GAIN))
    {
        Vec3 xpPos = {entry->position.x, entry->position.y, entry->position.z};
        s32 multiplier = 1;
        xpPos.y += 5.0f + marioGetHeight();
        // Speed Flower and Slow Flower both triple XP.
        if (mp->statusFlags & 0xc00)
            multiplier = 3;
        if (itemDataTable[entry->type].xpGain > 0)
            pouchAddXp(multiplier * itemDataTable[entry->type].xpGain);
        fn_800D19C4(1, itemDataTable[entry->type].xpGain, multiplier, xpPos.x, xpPos.y, xpPos.z);
    }

    Vec3 pos = {entry->position.x, entry->position.y, entry->position.z};
    fn_80077690(&pos, entry->type);
    itemRecordCollected(entry);

    // In 2D, items at different depths can cover each other. Collect those too.
    if (!camCheck3d(CAM_ID_3D))
    {
        s32 i;
        ItemEntry * other;
        for (i = entryId + 1, other = &wp->entries[entryId + 1]; i < wp->num; i++, other++)
        {
            if ((other->flags & ITEM_FLAG_ACTIVE) && entry->type == other->type &&
                entry->position.x == other->position.x && entry->position.y == other->position.y)
            {
                itemRecordCollected(other);
                itemDelete(other->name);
            }
        }
    }

    if (entry->pickupScript != NULL)
        evtEntry(entry->pickupScript, 0, 0);

    if (entry->type != ITEM_ID_WORLD_COIN && entry->type != ITEM_ID_WORLD_COIN_x3)
    {
        f32 offset = 18.0f * entry->scale / 2.0f;
        if (entry->flags & ITEM_FLAG_GRAV_DOWN)
            fn_8025240C(0, entry->position.x, entry->position.y + offset, entry->position.z,
                        entry->scale);
        else if (entry->flags & ITEM_FLAG_GRAV_UP)
            fn_8025240C(0, entry->position.x, entry->position.y - offset, entry->position.z,
                        entry->scale);
        else if (entry->flags & ITEM_FLAG_GRAV_LEFT)
            fn_8025240C(0, entry->position.x + offset, entry->position.y, entry->position.z,
                        entry->scale);
        else if (entry->flags & ITEM_FLAG_GRAV_RIGHT)
            fn_8025240C(0, entry->position.x - offset, entry->position.y, entry->position.z,
                        entry->scale);
    }
    itemDeleteHappyCoinEff(entry);
    itemDelete(entry->name);
    return 1;
}

bool itemCheckCollected(const char * name)
{
    ItemEntry * entry = itemNameToPtr(name);
    if (entry == NULL)
        return false;
    return entry->action == ITEM_ACTION_POUCH_ITEM_GET;
}

s32 itemTypeNameToId(const char * typeName)
{
    char name[64];
    s32 i;
    // ITEM_ID_USE_MAX also covers cooked items, which have their own prefix below.
    for (i = ITEM_ID_USE_START; i < ITEM_ID_COOK_START; i++)
    {
        strcpy(name, "ITEM_ID_USE_");
        strcat(name, itemDataTable[i].itemName);
        if (strcmp(typeName, name) == 0)
            return i;
    }
    for (i = ITEM_ID_COOK_START; i < ITEM_ID_COOK_MAX; i++)
    {
        strcpy(name, "ITEM_ID_COOK_");
        strcat(name, itemDataTable[i].itemName);
        if (strcmp(typeName, name) == 0)
            return i;
    }
    for (i = ITEM_ID_CARD_START; i < ITEM_ID_CARD_MAX; i++)
    {
        strcpy(name, "ITEM_ID_CARD_");
        strcat(name, itemDataTable[i].itemName);
        if (strcmp(typeName, name) == 0)
            return i;
    }
    return 0;
}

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
    HitCheckRay rays[3];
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

    HitCheckRay * ray = rays;
    HitObj * hit;
    for (s32 i = 0; i < count; i++, ray++)
    {
        offset = (Vec3) {0.0f, 0.01f + i * (height / (count - 1)), 0.0f};
        PSMTXMultVec(rotation, &offset, &offset);
        PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                 &ray->query.targetPos);
        ray->query.singleSided = false;
        ray->query.user0 = mask;
        ray->query.targetDir.x = direction.x;
        ray->query.targetDir.y = direction.y;
        ray->query.targetDir.z = direction.z;
        ray->query.targetDistance = distance + width / 2.0f;
    }
    fn_80070F9C(rays, count, itemCheckValidCollision, width);

    hit = NULL;
    f32 nearest = 10000.0f;
    s32 hitIndex;
    ray = rays;
    for (s32 i = 0; i < count; i++, ray++)
    {
        if (ray->hit != NULL && nearest > ray->query.targetDistance)
        {
            nearest = ray->query.targetDistance;
            hit = ray->hit;
            result.x = ray->query.hitPos.x;
            result.y = ray->query.hitPos.y;
            result.z = ray->query.hitPos.z;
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
    HitCheckRay rays[3];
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

    HitCheckRay * ray = rays;
    for (s32 i = 0; i < count; i++, ray++)
    {
        ray->query.singleSided = false;
        ray->query.user0 = mask;
        if (entry->flags & ITEM_FLAG_SPAWNED_2D)
        {
            offset = (Vec3) {-width / 2.0f + i * (width / (count - 1)), height / 2.0f, 0.0f};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &ray->query.targetPos);
        }
        else
        {
            offset = (Vec3) {0.0f, height / 2.0f, -width / 2.0f + i * (width / (count - 1))};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &ray->query.targetPos);
        }
        ray->query.targetDir.x = down.x;
        ray->query.targetDir.y = down.y;
        ray->query.targetDir.z = down.z;
        ray->query.targetDistance = fabsf(speed) + height / 2.0f;
    }
    fn_80070F9C(rays, count, itemCheckValidCollision, 18.0f * entry->scale);

    f32 nearest = 10000.0f;
    HitObj * hit = NULL;
    ray = rays;
    for (s32 i = 0; i < count; i++, ray++)
    {
        if (ray->hit != NULL && nearest > ray->query.targetDistance)
        {
            nearest = ray->query.targetDistance;
            hit = ray->hit;
            result.x = ray->query.hitPos.x;
            result.y = ray->query.hitPos.y;
            result.z = ray->query.hitPos.z;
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
    HitCheckRay rays[3];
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

    HitCheckRay * ray = rays;
    for (s32 i = 0; i < count; i++, ray++)
    {
        ray->query.singleSided = false;
        ray->query.user0 = mask;
        if (entry->flags & ITEM_FLAG_SPAWNED_2D)
        {
            offset = (Vec3) {-width / 2.0f + i * (width / (count - 1)), height / 2.0f, 0.0f};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &ray->query.targetPos);
        }
        else
        {
            offset = (Vec3) {0.0f, height / 2.0f, -width / 2.0f + i * (width / (count - 1))};
            PSMTXMultVec(rotation, &offset, &offset);
            PSVECAdd(&offset, &(Vec3) {entry->position.x, entry->position.y, entry->position.z},
                     &ray->query.targetPos);
        }
        ray->query.targetDir.x = -down.x;
        ray->query.targetDir.y = -down.y;
        ray->query.targetDir.z = -down.z;
        ray->query.targetDistance = fabsf(speed) + height / 2.0f;
    }
    fn_80070F9C(rays, count, itemCheckValidCollision, 18.0f * entry->scale);

    f32 nearest = 10000.0f;
    HitObj * hit = NULL;
    ray = rays;
    for (s32 i = 0; i < count; i++, ray++)
    {
        if (ray->hit != NULL && nearest > ray->query.targetDistance)
        {
            nearest = ray->query.targetDistance;
            hit = ray->hit;
            result.x = ray->query.hitPos.x;
            result.y = ray->query.hitPos.y;
            result.z = ray->query.hitPos.z;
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

void fn_8007CEA8(MobjEntry * mobj)
{
    Vec3 center, min, max;
    marioGetPtr();
    PSVECAdd(&mobj->pos, &mobj->translation, &center);
    PSVECSubtract(&center, &mobj->objSize, &min);
    PSVECAdd(&center, &mobj->objSize, &max);
    if (!camCheck3d(CAM_ID_3D))
    {
        min.z = -1000.0f;
        max.z = 1000.0f;
    }

    ItemEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & ITEM_FLAG_ACTIVE))
            continue;
        if ((entry->flags & ITEM_FLAG_UNCOLLECTABLE) || (entry->flags & ITEM_FLAG_HAPPY_COIN))
            continue;
        if (!(min.x < entry->position.x && entry->position.x < max.x &&
              min.z < entry->position.z && entry->position.z < max.z &&
              min.y < entry->position.y && entry->position.y < 5.0f + max.y))
            continue;

        switch (entry->type)
        {
            case ITEM_ID_WORLD_COIN:
            case ITEM_ID_WORLD_COIN_x3:
                entry->action = ITEM_ACTION_BLK_COIN_LEAP;
                entry->actionState = 0;
                if (entry->type == ITEM_ID_WORLD_COIN)
                    pouchAddCoin(1);
                else
                    pouchAddCoin(3);
                if (entry->switchNumber != 0)
                {
                    if (entry->switchNumber >= -EVTDAT_GSWF_BASE &&
                        entry->switchNumber <= EVTDAT_GSWF_MAX)
                        swSet(entry->switchNumber + EVTDAT_GSWF_BASE);
                    else if (entry->switchNumber >= -EVTDAT_LSWF_BASE &&
                             entry->switchNumber <= EVTDAT_LSWF_MAX)
                        _swSet(entry->switchNumber + EVTDAT_LSWF_BASE);
                }
                if (entry->behaviour == 0 && entry->type == ITEM_ID_WORLD_COIN)
                    swGameCoinSet(entry->coinSwId);
                else
                    swCoinSet(entry->coinSwId);
                break;
            default:
                entry->moveTime = 0;
                entry->moveSpeed.y = 300.0f;
                break;
        }
    }
}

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
    entry->action = ITEM_ACTION_CAUGHT;
    entry->actionState = 0;
    entry->perishTimer = 0;
    entry->flags |= ITEM_FLAG_CAUGHT;
    entry->flags &= ~(ITEM_FLAG_FLICKER | ITEM_FLAG_PERISHABLE);
    entry->flags &= ~ITEM_FLAG_SPIN;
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
            if (entry != other && entry->type == other->type &&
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
        ItemEntry * other;
        for (i = 0, other = wp->entries; i < wp->num; i++, other++)
        {
            if (!(other->flags & ITEM_FLAG_ACTIVE) || !(other->flags & ITEM_FLAG_FREEZE))
                continue;
            if (other->switchNumber != 0)
            {
                if (other->switchNumber >= -EVTDAT_GSWF_BASE &&
                    other->switchNumber <= EVTDAT_GSWF_MAX)
                    swSet(other->switchNumber + EVTDAT_GSWF_BASE);
                else if (other->switchNumber >= -EVTDAT_LSWF_BASE &&
                         other->switchNumber <= EVTDAT_LSWF_MAX)
                    _swSet(other->switchNumber + EVTDAT_LSWF_BASE);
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

void itemActivateHappyCoin(s32 entryId, HappyCoinEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    CamEntry * cam = camGetPtr(mario->camId);
    s32 group = entryId / 10;
    MapEntry * map = mapGetWork()->entries;
    Vec3 min, max, min2, max2;
    max.x = map->bboxCorners[0][0].x;
    max.y = map->bboxCorners[0][0].y;
    max.z = map->bboxCorners[0][0].z;
    min.x = map->bboxCorners[0][7].x;
    min.y = map->bboxCorners[0][7].y;
    min.z = map->bboxCorners[0][7].z;
    max2.x = map->bboxCorners[1][0].x;
    max2.y = map->bboxCorners[1][0].y;
    max2.z = map->bboxCorners[1][0].z;
    min2.x = map->bboxCorners[1][7].x;
    min2.y = map->bboxCorners[1][7].y;
    min2.z = map->bboxCorners[1][7].z;
    // Keep the depth range that both boxes share.
    if (min.z < min2.z)
    {
        f32 z = min.z;
        min.z = min2.z;
        min2.z = z;
    }
    if (max.z > max2.z)
    {
        f32 z = max.z;
        max.z = max2.z;
        max2.z = z;
    }

    entry->position.x = mario->position.x + (-500.0f + frand(1000.0f));
    entry->position.z = min.z + frand(max.z - min.z);
    const f32 minSpeed = 0.6f;
    entry->fallSpeed = minSpeed + frand(1.0f - minSpeed);
    entry->active = true;
    entry->isBigCoin = false;
    if ((s64) (gp->time - wp->coinRain.time) / OSClockSpeed > 5 && irand(1000) < 50)
        entry->isBigCoin = true;
    if (entry->isBigCoin)
        entry->fallSpeed *= 2.0f;

    if (!camCheck3d(mario->camId))
        entry->position.y = cam->top + (cam->target.y + (200.0f * group +
                            frand(200.0f * (group + 1) - 200.0f * group)));
    else
        entry->position.y = 200.0f + (cam->target.y + (200.0f * group +
                            frand(200.0f * (group + 1) - 200.0f * group)));

    if (entry->eff == NULL)
        entry->eff = fn_8024D1A8(0);
    if (entry->item == NULL)
    {
        // During gameplay both coin ID lookups return -1, so the collected-coin checks pass.
        entry->item = itemEntry(NULL, !entry->isBigCoin ? ITEM_ID_WORLD_COIN : ITEM_ID_WORLD_COIN_x3,
                                0, entry->position.x, entry->position.y, entry->position.z, NULL, 0);
        entry->item->flags |= ITEM_FLAG_HAPPY_COIN;
    }
}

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
