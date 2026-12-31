#include <common.h>
#include <spm/effdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
EffEntry * fn_80091E74(const EffTargetUnion * target, f32 x);

typedef struct
{
/* 0x00 */ EffTargetUnion target;
/* 0x1C */ s32 timer; // frames until the next part
/* 0x20 */ s32 index; // in trailOffsets
} ItemJiwajiwaWork;
SIZE_ASSERT(ItemJiwajiwaWork, 0x24)

EffEntry * fn_800A8314();
void fn_800A839C(EffEntry * entry);

static const f32 trailOffsets[5] = {-1.0f, 1.0f, 0.5f, -0.75f, 0.75f};

EffEntry * fn_800A8314()
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_jiwajiwa";
    ItemJiwajiwaWork * work =
        (ItemJiwajiwaWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemJiwajiwaWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A839C;
    entry->flags |= 2;
    work->timer = 0;
    work->index = 0;
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_800A839C(EffEntry * entry)
{
    ItemJiwajiwaWork * work = (ItemJiwajiwaWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (marioKeyOffChk() || marioCtrlOffChk() || marioGetPtr()->motionId == MOT_BOTTOMLESS)
        return;

    Vec3 pos;
    f32 scaleX, scaleY, angleY, angleZ;
    if (fn_80061DA0(&work->target, 1, &pos.x, &pos.y, &pos.z, NULL, &scaleX, &scaleY,
                    NULL, &angleY, &angleZ, 0.0f, 0.5f))
    {
        if (work->timer > 0)
        {
            work->timer--;
        }
        else
        {
            fn_80091E74(&work->target, 0.5f * trailOffsets[work->index]);
            work->index++;
            if (work->index >= 5)
                work->index = 0;
            work->timer = 18;
        }
    }
}

}
