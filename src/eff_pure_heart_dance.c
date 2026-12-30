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

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
} PureHeartDanceWork;
SIZE_ASSERT(PureHeartDanceWork, 0x20)

void fn_800ADD2C(s32 cameraId, void * param);
void fn_800ADC80(EffEntry * entry);

// NOT_DECOMPILED fn_800ADB9C

void fn_800ADC80(EffEntry * entry)
{
    PureHeartDanceWork * work = (PureHeartDanceWork *) entry->userWork;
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
    dispEntry(CAM_ID_7, 13, dispCalcZ(&pos), fn_800ADD2C, entry);
}

// NOT_DECOMPILED fn_800ADD2C

}
