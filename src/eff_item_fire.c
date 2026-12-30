#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario_snd.h>
#include <spm/eff/eff_spm_hit.h>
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
/* 0x00 */ s16 type; // 0 one flame, 1 starts explosions
/* 0x02 */ s16 scissorId; // -1 for none
/* 0x04 */ u8 hitParam; // for effSpmHitEntry
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 scale;
/* 0x18 */ f32 angleZ; // of the target, in degrees
/* 0x1C */ s32 animIds[2];
/* 0x24 */ s32 duration; // in frames
/* 0x28 */ s32 frame;
/* 0x2C */ s32 count; // spawn limit for type 1
/* 0x30 */ s32 spawned;
/* 0x34 */ s32 timer;
/* 0x38 */ s32 interval; // in frames
/* 0x3C */ EffTargetUnion target;
} ItemFireWork;
SIZE_ASSERT(ItemFireWork, 0x58)

EffEntry * fn_80098A38(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80098C10(EffEntry * entry, s32 scissorId);

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005FA50(s32 param_1);
EffEntry * fn_800A0FB8(s16 type, s32 count, s32 interval, u8 hitParam, f32 x, f32 y, f32 z, f32 scale);
void fn_800A110C(EffEntry * entry);
void fn_800A1118(EffEntry * entry, s32 evtId, const char * name);
void fn_800A1124(EffEntry * entry, s32 scissorId);
void fn_800A1130(EffEntry * entry);
void fn_800A1398(s32 cameraId, void * param);

EffEntry * fn_800A0FB8(s16 type, s32 count, s32 interval, u8 hitParam, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_fire";
    ItemFireWork * work = (ItemFireWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemFireWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A1130;
    entry->flags |= 2;
    work->type = type;
    work->animIds[0] = fn_8005FB4C("item_fire", "A");
    work->animIds[1] = fn_8005FB4C("item_fire", "B");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleZ = 0.0f;
    work->scale = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->count = count;
    work->timer = interval;
    work->interval = interval;
    work->spawned = 0;
    work->frame = 0;
    work->hitParam = hitParam;
    fn_80063080(&work->target);
    fn_800A110C(entry);
    work->scissorId = -1;
    return entry;
}

void fn_800A110C(EffEntry * entry)
{
    fn_80063094(&((ItemFireWork *) entry->userWork)->target);
}

void fn_800A1118(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((ItemFireWork *) entry->userWork)->target, evtId, name);
}

void fn_800A1124(EffEntry * entry, s32 scissorId)
{
    ((ItemFireWork *) entry->userWork)->scissorId = (s16) scissorId;
}

void fn_800A1130(EffEntry * entry)
{
    ItemFireWork * work = (ItemFireWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (work->type)
    {
        case 0:
        {
            if (work->frame > work->duration)
            {
                effDelete(entry);
                return;
            }
            f32 scaleX, scaleY, angleY;
            fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                        NULL, &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.3f);
            Vec3 pos;
            pos = (Vec3) {work->position.x, work->position.y, work->position.z};
            if (work->frame == 0)
                spsndSFXOn_3D("SFX_I_FIRE1_1", &pos);
            work->frame++;
            dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A1398, entry);
            break;
        }
        case 1:
            if (work->spawned >= work->count)
            {
                effDelete(entry);
                return;
            }
            if (++work->timer >= work->interval)
            {
                work->timer = 0;
                work->spawned++;
                f32 x, y, z, scaleX, scaleY, angleY, angleZ;
                if (fn_80061DA0(&work->target, 1, &x, &y, &z, NULL, &scaleX, &scaleY,
                                NULL, &angleY, &angleZ, frand(1.0f) - 0.5f, frand(1.0f)))
                {
                    EffEntry * explosion = fn_80098A38(0, x, y, z, work->scale);
                    fn_80098C10(explosion, work->scissorId);
                    effSpmHitEntry(x, y, z, 1, work->hitParam);
                    spsndSFXOn_3D("SFX_I_FIRE1", &(Vec3) {x, y, z});
                }
                else
                {
                    effDelete(entry);
                }
            }
            break;
    }
}

void fn_800A1398(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemFireWork * work = (ItemFireWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005FA50(0);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
    fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    fn_8005FA50(-1);
}

}
