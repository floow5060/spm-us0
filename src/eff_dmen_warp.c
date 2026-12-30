#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario.h>
#include <msl/string.h>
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
/* 0x00 */ s32 type; // 0 small, others large
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 animIds[2];
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 frame;
} DmenWarpWork;
SIZE_ASSERT(DmenWarpWork, 0x20)

void fn_8005FACC(bool enable);
void fn_8005F998(GXColor color);
void fn_8005FB24(s32 mode);
EffEntry * fn_800A0780(s32 type, f32 x, f32 y, f32 z);
void fn_800A089C(EffEntry * entry);
void fn_800A0948(s32 cameraId, void * param);

EffEntry * fn_800A0780(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_warp";
    DmenWarpWork * work = (DmenWarpWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenWarpWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A089C;
    entry->flags |= 2;
    if (type == 0)
    {
        work->animIds[0] = fn_8005FB4C("dmen_warp-S", "A");
        work->animIds[1] = fn_8005FB4C("dmen_warp-S", "B");
    }
    else
    {
        work->animIds[0] = fn_8005FB4C("dmen_warp-L", "A");
        work->animIds[1] = fn_8005FB4C("dmen_warp-L", "B");
    }
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->frame = 0;
    return entry;
}

void fn_800A089C(EffEntry * entry)
{
    DmenWarpWork * work = (DmenWarpWork *) entry->userWork;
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
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A0948, entry);
}

void fn_800A0948(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DmenWarpWork * work = (DmenWarpWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005FACC(true);
    fn_8005F998((GXColor) {0, 0, 0, 255});
    // The first animation is white in these maps
    const char * name = gp->mapName;
    if ((strncmp(name, "ls", 2) == 0 && strcmp(name, "ls4_12") != 0) || strcmp(name, "sp4_17") == 0)
        fn_8005F998((GXColor) {255, 255, 255, 255});
    fn_8005FB24(5);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {0, 0, 0, 255});
    fn_8005FB24(1);
    fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    fn_8005FACC(false);
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}
