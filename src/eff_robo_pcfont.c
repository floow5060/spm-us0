#include <common.h>
#include <wii/mtx.h>
#include <spm/spmario.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

static const char * anims[8][5] =
{
    {"A", "B", "C", "D", "E"},
    {"A_2", "B_2", "C_2", "D_2", "E_2"},
    {"A_3", "B_3", "C_3", "D_3", "E_3"},
    {"A_4", "B_4", "C_4", "D_4", "E_4"},
    {"A_5", "B_5", "C_5", "D_5", "E_5"},
    {"A_6", "B_6", "C_6", "D_6", "E_6"},
    {"A_7", "B_7", "C_7", "D_7", "E_7"},
    {"A_8", "B_8", "C_8", "D_8", "E_8"}
};

typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 frame;
/* 0x0C */ f32 scale;
/* 0x10 */ Vec3 position;
} RoboPcfontWork;
SIZE_ASSERT(RoboPcfontWork, 0x1c)

EffEntry * fn_8024F25C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8024F394(EffEntry * entry);
void fn_8024F41C(s32 cameraId, void * param);

EffEntry * fn_8024F25C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_pcfont";
    RoboPcfontWork * work =
        (RoboPcfontWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboPcfontWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024F394;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("robo_PC-font", anims[gp->language][type]);
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    work->position = (Vec3) {x, y, z};
    work->scale = scale;
    return entry;
}

void fn_8024F394(EffEntry * entry)
{
    RoboPcfontWork * work = (RoboPcfontWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_8024F41C, entry);
}

void fn_8024F41C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    RoboPcfontWork * work = (RoboPcfontWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXTrans(move, 0.0f, 0.0f, 3.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
