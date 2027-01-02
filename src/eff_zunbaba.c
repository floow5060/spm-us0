#include <common.h>
#include <spm/camdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>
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
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 frame;
} ZunbabaWork;
SIZE_ASSERT(ZunbabaWork, 0x20)

extern const char * const lbl_803C9BC8[]; // zunbaba_cloud1 to 3, then smoke1 two times
void fn_8005FA44(s32 param_1);
void fn_80093494(EffEntry * entry);
EffEntry * fn_80093368(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8009369C(s32 cameraId, void * param);

EffEntry * fn_80093368(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "zunbaba";
    ZunbabaWork * work = (ZunbabaWork *) __memAlloc(HEAP_EFFECT, sizeof(ZunbabaWork));
    entry->userWork = work;
    entry->mainFunc = fn_80093494;
    entry->flags |= 2;
    work->animId = fn_8005FB4C(lbl_803C9BC8[type], NULL);
    work->position.x = x;
    work->position.y = y - 2.0f;
    work->position.z = z;
    work->type = type;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    work->scale = scale;
    if (type == 3 || type == 4)
        work->duration += 360;
    return entry;
}

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

void fn_80093494(EffEntry * entry)
{
    ZunbabaWork * work = (ZunbabaWork *) entry->userWork;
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

    Mtx34 rotation;
    Vec3 pos, offset;
    if ((work->type == 3 || work->type == 4) && (work->frame & 63) == 0)
    {
        f32 scale = work->scale;
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(CAM_ID_3D)->targetAngle), rotation, 'y');
        if (work->type == 3)
        {
            offset.x = 100.0f * (-0.4f * work->scale);
            offset.y = 0.0f;
            offset.z = 1.0f;
            PSMTXMultVec(rotation, &offset, &offset);
            fn_800C7B40(24, work->position.x + offset.x, work->position.y + offset.y,
                        work->position.z + offset.z, 3.5f * scale);
        }
        if (work->type == 4)
        {
            offset.x = 100.0f * (0.4f * work->scale);
            offset.y = 0.0f;
            offset.z = 1.0f;
            PSMTXMultVec(rotation, &offset, &offset);
            fn_800C7B40(24, work->position.x + offset.x, work->position.y + offset.y,
                        work->position.z + offset.z, 3.5f * scale);
        }
    }
    work->frame++;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->type == 3 || work->type == 4)
        return;
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_8009369C, entry);
}

void fn_8009369C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ZunbabaWork * work = (ZunbabaWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    // US0 moves by the scale here and does not scale
    PSMTXTrans(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    fn_8005FA44(1);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA44(2);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA44(-1);
}

}
