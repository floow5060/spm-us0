#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/npcdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ f32 angle;
/* 0x1C */ Vec3 offset;
/* 0x28 */ s32 frame;
/* 0x2C */ s32 duration; // in frames
/* 0x30 */ s32 animId;
/* 0x34 */ EffTargetUnion target;
/* 0x50 */ bool invert; // toggled by fn_80097790
/* 0x51 */ bool flipX;
/* 0x52 */ bool unknown_0x52;
} SpmSweatWork;
SIZE_ASSERT(SpmSweatWork, 0x54)

void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
f32 fn_801C2834(NPCEntry * npc);
s32 fn_80062FA0(EffTargetUnion * target, s32 param_2, const char * name, Mtx34 mtx);
EffEntry * fn_80097620(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80097778(EffEntry * entry);
void fn_80097784(EffEntry * entry, s32 evtId, const char * name);
void fn_80097790(EffEntry * entry);
void fn_800977B0(EffEntry * entry);
void fn_80097A30(s32 cameraId, void * param);
void fn_80097B78(s32 cameraId, void * param);

EffEntry * fn_80097620(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_sweat";
    SpmSweatWork * work = (SpmSweatWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmSweatWork));
    entry->userWork = work;
    entry->mainFunc = fn_800977B0;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("sweat", NULL);
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->offset = (Vec3) {0.0f, 0.0f, 0.0f};
    work->angle = 0.0f;
    work->scaleY = scale;
    work->scaleX = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animId | 0xffff);
    fn_80063080(&work->target);
    work->invert = false;
    work->flipX = false;
    work->unknown_0x52 = true;
    return entry;
}

void fn_80097778(EffEntry * entry)
{
    fn_80063094(&((SpmSweatWork *) entry->userWork)->target);
}

void fn_80097784(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((SpmSweatWork *) entry->userWork)->target, evtId, name);
}

void fn_80097790(EffEntry * entry)
{
    SpmSweatWork * work = (SpmSweatWork *) entry->userWork;
    work->invert ^= 1;
}

void fn_800977B0(EffEntry * entry)
{
    SpmSweatWork * work = (SpmSweatWork *) entry->userWork;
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
    work->frame++;
    work->flipX = false;
    if (work->invert)
        work->flipX ^= 1;

    f32 angleY;
    if (fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                    &work->offset, &work->scaleX, &work->scaleY, NULL, &angleY, &work->angle,
                    0.5f, 1.0f))
    {
        if (work->target.npc.type == TARGET_NPC && work->target.npc.npcEntry != NULL)
        {
            NPCEntry * npc = work->target.npc.npcEntry;
            switch (npc->tribeId)
            {
                case NPC_BULLET_BILL:
                    work->scaleX = work->scaleY = 0.75f;
                    break;
                case NPC_EELIGON:
                case NPC_HOOLIGON:
                case NPC_DARK_EELIGON:
                    work->scaleX = work->scaleY = 0.9f;
                    break;
                case NPC_PIGARITHM:
                case NPC_HOGARITHM:
                case NPC_DARK_PIGARITHM:
                    if (npc->gravRotation == 180.0f)
                        work->position.y += fn_801C2834(npc);
                    break;
            }
        }
        // Both get the smaller one
        if (work->scaleX > work->scaleY)
            work->scaleX = work->scaleY;
        else
            work->scaleY = work->scaleX;
        if (angleY > 90.0f || angleY < -90.0f)
            work->flipX ^= 1;
        if ((work->angle == -90.0f || work->angle == 180.0f) && !camCheck3d(CAM_ID_3D))
            work->flipX ^= 1;
    }

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), work->type == 0 ? fn_80097A30 : fn_80097B78, entry);
}

void fn_80097A30(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmSweatWork * work = (SpmSweatWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->flipX)
    {
        PSMTXScale(move, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    PSMTXTrans(move, work->offset.x, work->offset.y, 3.0f + work->offset.z);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

void fn_80097B78(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SpmSweatWork * work = (SpmSweatWork *) entry->userWork;
    Mtx34 mtx, move;
    if (fn_80062FA0(&work->target, -1, NULL, mtx))
    {
        PSMTXTrans(move, -20.0f, 80.0f, 0.0f);
        PSMTXConcat(mtx, move, mtx);
        PSMTXScale(move, 1.5f, 1.5f, 1.0f);
        PSMTXConcat(mtx, move, mtx);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
}

}
