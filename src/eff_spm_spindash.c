#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/eff/eff_spm_spindash.h>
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
/* 0x18 */ f32 angle; // in degrees
/* 0x1C */ s32 frame;
/* 0x20 */ s32 duration; // in frames
/* 0x24 */ s32 animId;
/* 0x28 */ EffTargetUnion target;
} SpmSpindashWork;
SIZE_ASSERT(SpmSpindashWork, 0x44)

void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_8009746C(EffEntry * entry);
void fn_80097564(s32 cameraId, void * param);

EffEntry * effSpmSpindashEntry(f32 x, f32 y, f32 z, f32 scale, s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_spindash";
    SpmSpindashWork * work = (SpmSpindashWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmSpindashWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009746C;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("spindash", NULL);
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angle = 0.0f;
    work->scaleX = scale;
    work->scaleY = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animId | 0xffff);
    fn_80063080(&work->target);
    return entry;
}

void effSpmSpindashSetTargetMario(EffEntry * eff)
{
    fn_80063094(&((SpmSpindashWork *) eff->userWork)->target);
}

void fn_8009746C(EffEntry * entry)
{
    SpmSpindashWork * work = (SpmSpindashWork *) entry->userWork;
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
    // Without a target, the values of the entry function stay
    f32 angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &work->scaleX, &work->scaleY, NULL, &angleY, &work->angle, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80097564, entry);
}

void fn_80097564(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SpmSpindashWork * work = (SpmSpindashWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scaleX, work->scaleY, work->scaleX);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
