/*
    This file is not linked into the final DOL.
*/

#include <common.h>
#include <spm/camdrv.h>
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
/* 0x0 */ bool active;
/* 0x4 */ s32 animId;
/* 0x8 */ s32 frame;
/* 0xC */ s32 duration; // in frames
} CheriShellAnim;
SIZE_ASSERT(CheriShellAnim, 0x10)

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scale;
/* 0x10 */ f32 angleY; // in degrees
/* 0x14 */ s32 type; // 0 to 2, selects the animations
/* 0x18 */ s32 state;
/* 0x1C */ u8 unknown_0x1c[0x24 - 0x1c]; // not used by these functions
/* 0x24 */ s32 endMode; // The effect heap initializes this to zero.
/* 0x28 */ CheriShellAnim anims[3];
/* 0x58 */ EffTargetUnion target;
} CheriShellWork;
SIZE_ASSERT(CheriShellWork, 0x74)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
EffEntry * fn_80252AE4(s32 type, f32 x, f32 y, f32 z);
void fn_80252C9C(EffEntry * entry, s32 evtId, const char * name);
void fn_80252CA8(EffEntry * entry, s32 mode);
void fn_80252CB8(EffEntry * entry);
void fn_80252EA0(s32 cameraId, void * param);

EffEntry * fn_80252AE4(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "cheri_shell";
    CheriShellWork * work = (CheriShellWork *) __memAlloc(HEAP_EFFECT, sizeof(CheriShellWork));
    entry->userWork = work;
    entry->mainFunc = fn_80252CB8;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleY = 0.0f;
    work->state = 0;

    work->anims[0].active = true;
    work->anims[0].animId = fn_8005FB4C("cheri_shell", type == 0 ? "A1" : type == 1 ? "B1" : "C1");
    work->anims[0].frame = 0;
    work->anims[0].duration = (s32) fn_8005FD6C((u32) work->anims[0].animId);

    work->anims[1].active = false;
    work->anims[1].animId = fn_8005FB4C("cheri_shell", type == 0 ? "A2" : type == 1 ? "B2" : "C2");
    work->anims[1].frame = 0;
    work->anims[1].duration = 0;

    work->anims[2].active = false;
    work->anims[2].animId = fn_8005FB4C("cheri_shell", type == 0 ? "A3" : type == 1 ? "B3" : "C3");
    work->anims[2].frame = 0;
    work->anims[2].duration = (s32) fn_8005FD6C((u32) work->anims[2].animId);

    fn_80063080(&work->target);
    return entry;
}

void fn_80252C9C(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((CheriShellWork *) entry->userWork)->target, evtId, name);
}

void fn_80252CA8(EffEntry * entry, s32 mode)
{
    ((CheriShellWork *) entry->userWork)->endMode = mode + 1;
}

void fn_80252CB8(EffEntry * entry)
{
    CheriShellWork * work = (CheriShellWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->endMode = 1;
    }
    switch (work->state)
    {
        case 0:
            if (work->anims[0].frame > work->anims[0].duration)
            {
                work->state++;
                work->anims[0].active = false;
                work->anims[1].active = true;
            }
            break;
        case 1:
            if (work->endMode == 1)
            {
                work->state = 2;
                work->anims[1].active = false;
                work->anims[2].active = true;
            }
            else if (work->endMode == 2)
            {
                work->scale -= 1.0f / 60.0f;
                if (work->scale < 0.0f)
                {
                    effDelete(entry);
                    return;
                }
            }
            break;
        case 2:
            if (work->anims[2].frame > work->anims[2].duration)
            {
                effDelete(entry);
                return;
            }
            break;
    }
    if (work->anims[0].active)
        work->anims[0].frame++;
    if (work->anims[1].active)
        work->anims[1].frame++;
    if (work->anims[2].active)
        work->anims[2].frame++;

    f32 scaleX, scaleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &angleZ, 0.0f, 0.5f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80252EA0, entry);
}

void fn_80252EA0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    CheriShellWork * work = (CheriShellWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    if (work->anims[0].active)
        fn_8005F714(work->anims[0].animId, mtx, (f32) (work->anims[0].frame - 1));
    if (work->anims[1].active)
        fn_8005F714(work->anims[1].animId, mtx, (f32) (work->anims[1].frame - 1));
    if (work->anims[2].active)
        fn_8005F714(work->anims[2].animId, mtx, (f32) (work->anims[2].frame - 1));
}

}
