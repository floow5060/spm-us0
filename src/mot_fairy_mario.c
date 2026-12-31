#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/fairy.h>
#include <spm/framedrv.h>
#include <spm/guide.h>
#include <spm/hitdrv.h>
#include <spm/item_data_ids.h>
#include <spm/itemdrv.h>
#include <spm/mario_fairy.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mobjdrv.h>
#include <spm/mot_fairy_enemy.h>
#include <spm/mot_fairy_mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <wii/wpad.h>

extern "C" {

typedef struct
{
/* 0x0 */ f32 unknown_0x0; // starts at 600
/* 0x4 */ f32 standTimer;
} DottieWork;
SIZE_ASSERT(DottieWork, 0x8)

s32 fn_80169874(s32 itemId, s32 command);
bool fn_80169908(void * data, bool init);
s32 fn_801699F4(void * data, s32 command);
s32 fn_80169B98();
BOOL fn_80169BC0();
void fn_80169C30(const char * name, s32 x, s32 y, s32 width, s32 height);
s32 fn_8016AF50(s32 itemId, s32 command);

static const char * frameName = "mfMarioFrm";

void fn_801BB550(Unk param, NPCEntry * npc, NPCPart * part);
s32 fn_801CEB18(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);
void fn_801D03FC(NPCEntry * npc, Vec3 * pos);
void fn_80166BBC(void * object, s32 type, Vec3 * point);
BOOL fn_801CEEB0(NPCPart * part);
void fn_801695C4(MarioWork * mp);
void fn_8016A3BC(MarioWork * mp);
void fn_80112AC8();
void fn_8016BC24();
f32 fn_80143764(s32 paramType);
bool fn_80173CAC();
void fn_80165F60(f32 * x, f32 * y);
s32 fn_80166080(s32 arg);
s32 fn_801665D4(s32 itemId, s32 command);
void fn_801666C4();
s32 fn_8016BBA0(s32 itemId, s32 command);
s32 fn_8016BFD8(void * data, s32 command);
void fn_8016C0EC();
void fn_8016CBE8(MarioWork * mp);
s32 fn_801666F8();
s32 fn_8016674C();
s32 fn_8016AFD0();
void fn_8016BA34();
f32 fn_8016BA74();
s32 fn_8016BAC0();
void fn_8016C6C4(MarioWork * mp);

void fn_80165F60(f32 * x, f32 * y)
{
    MarioWork * mp = marioGetPtr();
    f32 dash = mp->dashSpeed;
    f32 maxY = fn_80143764(8);
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        dash = 0.4f * dash;
        maxY = 0.48f * maxY;
    }

    f32 speed = mp->xzSpeed;
    if (speed > dash)
        speed = dash;
    *x = 50.0f * (speed / dash) + 100.0f;

    if ((mp->flags & 0x10000) && fn_80173CAC())
    {
        fn_801443F0(&mp->jumpFallPara);
        f32 speedY = mp->jumpFallPara.nextSpeedY;
        if (speedY > maxY)
            speedY = maxY;
        if (speedY < 1.0f)
            *y = 10.0f;
        else
            *y = 10.0f + 25.0f * speedY / maxY;
    }
    else
        *y = 5.0f;
}

// NOT_DECOMPILED fn_80166080

static inline BOOL canUseThrowPixl()
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_THROW);
    if (fairy == NULL)
        return false;
    if (fairy->unknown_0xcc != NULL)
    {
        if (fairy->moveState == 0)
            return false;
        return true;
    }
    return true;
}

s32 fn_801665D4(s32 itemId, s32 command)
{
    (void) itemId;
    (void) command;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_JUMP &&
        mp->motionId != MOT_FALL && mp->motionId != MOT_11)
        return false;

    if (!canUseThrowPixl())
        return false;

    if (mp->caught.npc == NULL)
    {
        marioChgMot(MOT_GRAB);
        return true;
    }
    return fn_80166080(1);
}

void fn_801666C4()
{
    if (marioGetPtr()->caught.npc != NULL)
        fn_80166080(0);
}

s32 fn_801666F8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GRAB)
        return false;
    if (mp->subMotionId < 20 || mp->subMotionId >= 40)
        return false;
    return true;
}

s32 fn_8016674C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GRAB)
        return true;
    if (mp->trigFlags & 1)
        return true;
    return mp->motTempS[1] != 3;
}

// NOT_DECOMPILED fn_801667A8

// Takes hold of the object that Thoreau hit. For an NPC, point receives its position.
void fn_80166BBC(void * object, s32 type, Vec3 * point)
{
    MarioWork * mp = marioGetPtr();
    mp->motTempPtr[0] = object;
    mp->motTempS[1] = type;
    switch (type)
    {
        case 1:
            ((BombWork *) object)->flags &= ~3;
            break;

        case 2:
        {
            NPCPart * part = (NPCPart *) object;
            NPCEntry * owner = part->owner;
            mp->motTempPtr[0] = owner;
            mp->motTempPtr[2] = part;
            s32 result = fn_801CEB18(owner, part, &mp->motTempPtr[0], &mp->motTempPtr[2]);
            switch (result)
            {
                case 2:
                    fn_801C6E84((NPCEntry *) mp->motTempPtr[0]);
                    fn_801BB550(0, (NPCEntry *) mp->motTempPtr[0], (NPCPart *) mp->motTempPtr[2]);
                    if (!marioCheck3d())
                    {
                        // Move the NPC along the view direction to the depth of the point.
                        NPCEntry * npc = (NPCEntry *) mp->motTempPtr[0];
                        CamEntry * cam = camGetPtr(CAM_ID_3D);
                        Vec3 dir, offset, pos;
                        dir.x = cam->viewMtx[2][0];
                        dir.y = cam->viewMtx[2][1];
                        dir.z = cam->viewMtx[2][2];
                        f32 depth = PSVECDotProduct(&dir, point);
                        f32 distance = depth - PSVECDotProduct(&dir, &npc->position);
                        PSVECScale(&dir, &offset, distance);
                        PSVECAdd(&npc->position, &offset, &pos);
                        fn_801D03FC(npc, &pos);
                        point->x = npc->position.x;
                        point->y = npc->position.y;
                        point->z = npc->position.z;
                    }
                    else
                    {
                        NPCEntry * npc = (NPCEntry *) mp->motTempPtr[0];
                        point->x = npc->position.x;
                        point->y = npc->position.y;
                        point->z = npc->position.z;
                    }
                    break;

                case 3:
                    mp->motTempS[1] = result;
                    itemCatch((ItemEntry *) mp->motTempPtr[0]);
                    break;

                case -1:
                    mp->motTempS[1] = 0;
                    mp->motTempPtr[0] = NULL;
                    mp->motTempPtr[2] = NULL;
                    break;
            }
            break;
        }

        case 3:
            itemCatch((ItemEntry *) mp->motTempPtr[0]);
            break;

        case 4:
            fn_8002E824((MobjEntry *) mp->motTempPtr[0]);
            break;

        case 5:
            mp->hitObjs2[0] = (HitObj *) mp->motTempPtr[0];
            break;
    }
}

// NOT_DECOMPILED fn_80166DB4
// NOT_DECOMPILED fn_801670CC
// NOT_DECOMPILED fn_801672CC
// NOT_DECOMPILED fn_801677A4

static inline void deleteFrame(const char * name)
{
    BOOL hasFrame = frameNameToPtr(name) != NULL;
    if (hasFrame)
        frameDeleteEntry(name);
}

// Lets go of whatever Thoreau was still bringing back.
static inline BOOL canReleaseBomb(BombWork * bomb)
{
    if (fn_8013045C(0) == 0)
        return false;
    else
        return !(bomb->flags & 0x20);
}

void fn_801695C4(MarioWork * mp)
{
    const char * frame = frameName;
    if (mp->trigFlags & 1)
        return;

    mp->flags &= ~0x80;
    mp->flags &= ~0x400;
    mp->flags &= ~0x100;
    mp->flags &= ~0x2000;
    mp->miscFlags &= ~0x20;
    mp->miscFlags &= ~0x100000;

    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_THROW);
    if (fairy != NULL)
    {
        if (fairy->unknown_0xcc != NULL)
            fairyEnterRunMode(fairy, 6);
        else
        {
            fairyEnterRunMode(fairy, 2);
            fairy->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
            fairy->unknown_0x8c = (Vec3) {0.0f, 0.0f, 0.0f};
        }
    }
    deleteFrame(frame);

    if (mp->motTempPtr[0] == NULL)
        return;
    switch (mp->motTempS[1])
    {
        case 1:
            if (canReleaseBomb((BombWork *) mp->motTempPtr[0]))
                fn_801632F0((BombWork *) mp->motTempPtr[0]);
            break;

        case 3:
            itemDropFromCatch((ItemEntry *) mp->motTempPtr[0]);
            break;

        case 2:
        {
            fn_801C6E94((NPCEntry *) mp->motTempPtr[0]);
            NPCEntry * npc = (NPCEntry *) mp->motTempPtr[0];
            npc->unknown_0x338 = (s32) mp->unknown_0x18;
            npc->unknown_0x33c = (s32) mp->unknown_0x18;
            mp->caught.npc = npc;
            npcDropFromCatch(0);
            if (mp->motTempPtr[2] != NULL && !fn_801CEEB0((NPCPart *) mp->motTempPtr[2]))
            {
                npc->hitDelta.x += npc->grabPosition.x - npc->position.x;
                npc->hitDelta.y += npc->grabPosition.y - npc->position.y;
                npc->hitDelta.z += npc->grabPosition.z - npc->position.z;
            }
            break;
        }

        case 4:
            mobjDropFromCatch((MobjEntry *) mp->motTempPtr[0]);
            break;
    }
}

// NOT_DECOMPILED fn_801697E8

static inline BOOL growMario()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & 0x4000))
        return false;
    marioChgMot(MOT_GROW);
    return true;
}

s32 fn_80169874(s32 itemId, s32 command)
{
    (void) itemId;
    (void) command;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->miscFlags & 0x4000)
        return growMario();
    marioChgMot(MOT_SHRINK);
    return true;
}


// Returns true once Mario is no longer small, which deletes the companion.
bool fn_80169908(void * data, bool init)
{
    DottieWork * work = (DottieWork *) data;
    MarioWork * mp = marioGetPtr();
    if (init)
    {
        work->unknown_0x0 = 600.0f;
        work->standTimer = 0.0f;
    }
    if (!marioChkKey() || !marioCtrlOnChk())
        return false;

    if (work->standTimer < 30.0f)
    {
        if (mp->motionId == MOT_STAY && mp->hitObjRide != NULL &&
            (hitGetAttr(mp->hitObjRide) & 0x200))
            work->standTimer += fn_801213F4();
        else
            work->standTimer = 0.0f;
    }
    else if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
        work->standTimer = 0.0f;
    return !(mp->miscFlags & 0x4000);
}

// The Dottie callbacks assume companions are available. While the party is hidden,
// fairyIdToPtr returns NULL even for an index below the current count.
static inline void resetCompanionScale(GuideWork * guide)
{
    guide->scale.x = guide->scale.y = guide->scale.z = 1.0f;
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (s32 i = 0; i < count; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        fairy->unknown_0x80.x = fairy->unknown_0x80.y = fairy->unknown_0x80.z = 1.0f;
    }
}

// Restores normal size. Returns true if the companion should be deleted.
s32 fn_801699F4(void * data, s32 command)
{
    (void) data;
    MarioWork * mp = marioGetPtr();
    GuideWork * guide = guideGetWork();
    switch (command)
    {
        case 2:
        case 11:
            mp->miscFlags &= ~0x4000;
            marioUpdateCharProperties();
            // US0 tests for command 7 here, although this case never receives it.
            if (command == 7)
            {
                f32 scale;
                if (fn_8012B67C(marioGetHitboxWidthRaw(), &scale))
                {
                    mp->scale.x = mp->scale.z = scale;
                    mp->flags |= 0x80000000;
                }
                if (fn_8012B70C(marioGetHitboxHeight_BowserSpecial(), &scale))
                {
                    mp->scale.y = scale;
                    mp->flags |= 0x80000000;
                }
            }
            resetCompanionScale(guide);
            return true;

        case 12:
            mp->miscFlags &= ~0x4000;
            marioUpdateCharProperties();
            resetCompanionScale(guide);
            return true;
    }
    return false;
}

s32 fn_80169B98()
{
    return (marioGetPtr()->miscFlags & 0x4000) != 0;
}

BOOL fn_80169BC0()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->miscFlags & 0x4000))
        return false;
    if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
        return false;
    DottieWork * work = (DottieWork *) fn_80130404(2);
    if (work != NULL && work->standTimer < 30.0f)
        return true;
    return false;
}


void fn_80169C30(const char * name, s32 x, s32 y, s32 width, s32 height)
{
    FrameEntry * frame = frameNameToPtr(name);
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x + width > 608)
        width = 608 - x;
    if (y + height > 480)
        height = 480 - y;
    x -= 304;
    y = 240 - y;
    frame->screenPos.x = x;
    frame->screenPos.y = y;
    frame->size.x = width;
    frame->size.y = height;
}

// NOT_DECOMPILED fn_80169D24

void fn_8016A3BC(MarioWork * mp)
{
    if (!(mp->trigFlags & 1) && !(mp->miscFlags & 0x4000))
    {
        GuideWork * guide = guideGetWork();
        FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MINI_MINI);
        deleteFrame(frameName);
        if ((u32) mp->motTempS[4] != 0xffffffff)
        {
            spsndSFXOff(mp->motTempS[4]);
            mp->motTempS[4] = -1;
        }

        // The update resets the scale, so the saved one is applied afterwards.
        marioUpdateCharProperties();
        mp->scale.x = mp->motTempF[1];
        mp->scale.y = mp->motTempF[2];
        mp->scale.z = mp->motTempF[1];
        if (mp->motTempU[3] & 0x80000000)
            mp->flags |= 0x80000000;

        resetCompanionScale(guide);
        fairyEnterRunMode(fairy, 2);
        fairy->unknown_0x8 = CAM_ID_3D;
        fairy->flag0 &= ~0x10;
        mp->flags &= ~0x300;
    }
}

// NOT_DECOMPILED fn_8016A520
// NOT_DECOMPILED fn_8016AD0C

s32 fn_8016AF50(s32 itemId, s32 command)
{
    (void) itemId;
    (void) command;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_JUMP && mp->motionId != MOT_FALL && mp->motionId != MOT_11 &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_GLIDE)
        return false;
    marioChgMot(MOT_BARRY);
    return true;
}


s32 fn_8016AFD0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_BARRY)
        return false;
    return !(mp->motTime > 30.0f);
}

// NOT_DECOMPILED fn_8016B020
// NOT_DECOMPILED fn_8016B414
// NOT_DECOMPILED fn_8016B4D8
// NOT_DECOMPILED mot_spindash
// NOT_DECOMPILED mot_spindash_post

void fn_8016BA34()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_SPINDASH && mp->subMotionId < 20)
        mp->subMotionId = 20;
}

f32 fn_8016BA74()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPINDASH)
        return mp->dispDirectionTarget;
    if (mp->trigFlags & 1)
        return mp->dispDirectionTarget;
    return mp->motTempF[1];
}

s32 fn_8016BAC0()
{
    MarioWork * mp = marioGetPtr();
    if (!marioChkKey() || !marioCtrlOnChk() || (mp->flags & MARIO_FLAG_MOVE_POS))
        return false;
    if (mp->flags & 0x4000)
        return false;
    if (mp->miscFlags & (0x10000 | 2))
        return false;
    if (mp->flags & 0x40000000)
        return false;
    if (mp->motionId >= MOT_35 && mp->motionId <= MOT_67)
        return false;
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_SPIN_DASH))
        return false;
    if (mp->flags & 0x40000000)
        return false;
    return (mp->buttonsHeld & WPAD_BTN_1) != 0;
}

s32 fn_8016BBA0(s32 itemId, s32 command)
{
    (void) itemId;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->miscFlags & 0x800000)
        return false;
    mp->unknown_0xe7c = command;
    marioChgMot(MOT_CARRIE_MOUNT);
    return true;
}

void fn_8016BC24()
{
    MarioWork * mp = marioGetPtr();
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MOVE);
    if (mp->miscFlags & 0x800000)
    {
        BOOL dismounting = true;
        if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            marioChgMot(MOT_CARRIE_DISMOUNT);
        else if (mp->hitObjRide != NULL)
            marioChgMot(MOT_CARRIE_DISMOUNT);
        else
        {
            mp->modelTranslation = (Vec3) {0.0f, 0.0f, 0.0f};
            mp->miscFlags &= ~0x800000;
            if (fairy != NULL)
            {
                fairy->flag0 &= ~0x10;
                fairyEnterRunMode(fairy, 2);
            }
            dismounting = false;
        }

        if (!dismounting)
        {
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
            else if (mp->trigFlags & 0x10)
                mp->trigFlags &= ~0x10;
            else if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                fn_80112AC8();
        }
    }
}

// NOT_DECOMPILED fn_8016BD70

// Partial view of the Carrie companion work. Only the fairy pointer is known.
typedef struct
{
/* 0x0 */ u8 unknown_0x0[4];
/* 0x4 */ FairyEntry * fairy;
} CarrieWork;
OFFSET_ASSERT(CarrieWork, fairy, 0x4)

static inline void releaseCarrie(MarioWork * mp, FairyEntry * fairy)
{
    mp->modelTranslation = (Vec3) {0.0f, 0.0f, 0.0f};
    mp->miscFlags &= ~0x800000;
    fairy->flag0 &= ~0x10;
    fairyEnterRunMode(fairy, 2);
}

s32 fn_8016BFD8(void * data, s32 command)
{
    MarioWork * mp = marioGetPtr();
    FairyEntry * fairy = ((CarrieWork *) data)->fairy;
    switch (command)
    {
        case 1:
        case 2:
        case 3:
        case 5:
        case 12:
            releaseCarrie(mp, fairy);
            return true;
        case 7:
        case 11:
            if (mp->motionId != MOT_CARRIE_DISMOUNT)
                releaseCarrie(mp, fairy);
            return true;
    }
    return false;
}

void fn_8016C0EC()
{
    fn_8016BC24();
    fn_801302E8(3, 11);
}

// NOT_DECOMPILED fn_8016C118

void fn_8016C6C4(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MOVE);
    animPoseSetLocalTimeRate(fairy->animPoseId, 1.0f);
    if (!(mp->miscFlags & 0x800000))
    {
        mp->flags &= ~0x100;
        mp->modelTranslation = (Vec3) {0.0f, 0.0f, 0.0f};
        fairy->flag0 &= ~0x10;
        fairyEnterRunMode(fairy, 2);
    }
}

// NOT_DECOMPILED fn_8016C764

void fn_8016CBE8(MarioWork * mp)
{
    mp->trigFlags &= ~(0x100000 | 0x10);
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MOVE);
    fairy->flag0 &= ~0x10;
    fairyEnterRunMode(fairy, 2);
    animPoseSetLocalTimeRate(fairy->animPoseId, 1.0f);
    mp->modelTranslation = (Vec3) {0.0f, 0.0f, 0.0f};
    mp->miscFlags &= ~0x800000;
    if ((mp->trigFlags & 0x200000) && mp->motionId != MOT_FAIRY_CHANGE)
    {
        mp->trigFlags &= ~0x200000;
        marioChgMotSub(MOT_FAIRY_CHANGE, 0);
        mp->flags |= 0x10000000;
    }
}

}
