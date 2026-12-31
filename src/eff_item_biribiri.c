#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005AF70(s32 scissorId);
EffEntry * effSpmVoltEntry(f32 dx, f32 dy, const EffTargetUnion * target, s32 scissorId);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);

typedef struct
{
/* 0x00 */ EffTargetUnion target;
/* 0x1C */ s16 type; // 0 to 2
/* 0x1E */ s16 unknown_0x1e; // 0 or 1, see fn_800A895C
/* 0x20 */ s32 animId;
/* 0x24 */ s32 frame;
/* 0x28 */ f32 scale;
/* 0x2C */ f32 angleZ;
/* 0x30 */ s32 timer;
/* 0x34 */ s32 index;
/* 0x38 */ Vec3 position;
/* 0x44 */ Vec3 offset;
/* 0x50 */ Vec3 itemPosition;
/* 0x5C */ s32 duration; // in frames
/* 0x60 */ bool flip;
/* 0x64 */ s32 scissorId; // -1 if none
} ItemBiribiriWork;
SIZE_ASSERT(ItemBiribiriWork, 0x68)

EffEntry * fn_800A84BC(s32 type);
void fn_800A859C(EffEntry * entry);
void fn_800A85A4(EffEntry * entry, s32 evtId, const char * name);
void fn_800A85AC(EffEntry * entry, s32 scissorId);
void fn_800A85B8(EffEntry * entry);
void fn_800A895C(EffEntry * entry, s32 enable);
void fn_800A8980(EffEntry * entry);
void fn_800A880C(s32 cameraId, void * param);
void fn_800A8B3C(s32 cameraId, void * param);

// The electric effect. The status uses type 0 for Mario, the item event uses type 2.
EffEntry * fn_800A84BC(s32 type)
{
    static const char * anims[3] = {"A", "A", "B"};
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_biribiri";
    ItemBiribiriWork * work =
        (ItemBiribiriWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemBiribiriWork));
    entry->userWork = work;
    entry->mainFunc = type <= 1 ? fn_800A85B8 : fn_800A8980;
    entry->flags |= 2;
    work->type = (s16) type;
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    work->animId = fn_8005FB4C("item_biribiri", anims[type]);
    work->frame = 0;
    work->timer = 0;
    work->index = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->scissorId = -1;
    return entry;
}

void fn_800A859C(EffEntry * entry)
{
    fn_80063094(&((ItemBiribiriWork *) entry->userWork)->target);
}

void fn_800A85A4(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((ItemBiribiriWork *) entry->userWork)->target, evtId, name);
}

void fn_800A85AC(EffEntry * entry, s32 scissorId)
{
    ((ItemBiribiriWork *) entry->userWork)->scissorId = scissorId;
}

void fn_800A85B8(EffEntry * entry)
{
    ItemBiribiriWork * work = (ItemBiribiriWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->type == 0 && work->unknown_0x1e == 0)
    {
        if (marioKeyOffChk() || marioCtrlOffChk() || marioGetPtr()->motionId == MOT_BOTTOMLESS)
            return;
    }
    if (work->target.npc.type == TARGET_NPC && work->target.npc.npcEntry != NULL &&
        work->target.npc.npcEntry->flippedTo3d == 1 &&
        camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC &&
        !(work->target.npc.npcEntry->unknown_0x654 & 1))
        return;

    Vec3 pos;
    f32 scaleX, scaleY, angleY, angleZ;
    f32 dx = frand(0.5f) - 0.25f;
    f32 dy = 0.25f + frand(0.5f);
    if (!fn_80061DA0(&work->target, 1, &pos.x, &pos.y, &pos.z, NULL, &scaleX, &scaleY,
                     NULL, &angleY, &angleZ, dx, dy))
        return;
    if (work->timer > 0)
        work->timer--;
    else
    {
        effSpmVoltEntry(dx, dy, &work->target, -1);
        work->index++;
        if (work->index >= 5)
            work->index = 0;
        work->timer = 18;
    }
    if (work->type != 1)
    {
        fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                    &work->offset, &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.5f);
        work->scale = scaleX > scaleY ? scaleX : scaleY;
        work->frame++;
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800A880C, entry);
    }
}

void fn_800A880C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemBiribiriWork * work = (ItemBiribiriWork *) entry->userWork;
    if (marioGetPtr()->dispFlags & 0x40)
        return;
    if (work->type == 1)
    {
        GXColor color;
        mapGetBlend(&color);
        if (color.a == 0)
            return;
    }
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, work->offset.x, work->offset.y, work->offset.z);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

void fn_800A895C(EffEntry * entry, s32 enable)
{
    ItemBiribiriWork * work = (ItemBiribiriWork *) entry->userWork;
    if (enable)
        work->unknown_0x1e = 1;
    else
        work->unknown_0x1e = 0;
}

void fn_800A8980(EffEntry * entry)
{
    ItemBiribiriWork * work = (ItemBiribiriWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    f32 scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &work->itemPosition.x, &work->itemPosition.y,
                &work->itemPosition.z, NULL, &scaleX, &scaleY, NULL, &angleY,
                &work->angleZ, 0.0f, 0.5f);
    work->flip = false;
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
    work->scale = 0.5f * (scaleX + scaleY);
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->itemPosition.x, work->itemPosition.y, work->itemPosition.z};
    if (work->target.npc.type == TARGET_NPC && work->target.npc.npcEntry != NULL &&
        work->target.npc.npcEntry->flippedTo3d == 1 &&
        camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC &&
        !(work->target.npc.npcEntry->unknown_0x654 & 1))
        return;
    if (work->scissorId >= 0)
        fn_8005AF70(work->scissorId);
    dispEntry(CAM_ID_7, 10, dispCalcZ(&pos), fn_800A8B3C, entry);
}

void fn_800A8B3C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemBiribiriWork * work = (ItemBiribiriWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->itemPosition.x, work->itemPosition.y, work->itemPosition.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->flip)
    {
        PSMTXScale(move, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
