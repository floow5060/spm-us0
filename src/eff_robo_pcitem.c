#include <common.h>
#include <wii/mtx.h>
#include <wii/gx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

void fn_8005F998(GXColor color);
void fn_8005F9C0(GXColor color);

static const char * anims[] = {"A", "B", "C", "D", "E"};

typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 frame;
/* 0x0C */ f32 scale;
/* 0x10 */ Vec3 position;
/* 0x1C */ s32 state;
/* 0x20 */ f32 opacity;
} RoboPcitemWork;
SIZE_ASSERT(RoboPcitemWork, 0x24)

EffEntry * fn_8024F7DC(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8024F910(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_8024F944(EffEntry * entry);
void fn_8024FA3C(s32 cameraId, void * param);

EffEntry * fn_8024F7DC(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_pcitem";
    RoboPcitemWork * work =
        (RoboPcitemWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboPcitemWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024F944;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("robo_PC-item", anims[type]);
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    work->position = (Vec3) {x, y, z};
    work->scale = scale;
    work->state = 0;
    work->opacity = 1.0f;
    return entry;
}

void fn_8024F910(EffEntry * entry, f32 x, f32 y, f32 z)
{
    RoboPcitemWork * work = (RoboPcitemWork *) entry->userWork;
    work->position = (Vec3) {x, y, z};
}

void fn_8024F944(EffEntry * entry)
{
    RoboPcitemWork * work = (RoboPcitemWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->state = 1;
        work->animId = fn_8005FB4C("robo_PC-itemget", "F");
        work->duration = (s32) fn_8005FD6C((u32) work->animId);
        work->frame = 0;
    }
    if (work->state == 1)
    {
        work->opacity -= 1.0f / 30.0f;
        if (work->opacity <= 0.0f)
        {
            effDelete(entry);
            return;
        }
        if (work->frame > work->duration)
        {
            effDelete(entry);
            return;
        }
    }
    work->frame++;
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_8024FA3C, entry);
}

void fn_8024FA3C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    RoboPcitemWork * work = (RoboPcitemWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXTrans(move, 0.0f, 0.0f, 3.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->opacity)});
    fn_8005F9C0((GXColor) {255, 255, 255, (u8) (255.0f * work->opacity)});
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
    fn_8005F9C0((GXColor) {255, 255, 255, 255});
}

}
