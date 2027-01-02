/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>

#include <spm/dispdrv.h>
#include <spm/spmario_snd.h>

extern "C" {

#define SHEEP_COUNT 100

EffEntry * fn_800615C4();
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800C9978(EffEntry * entry, s32 cameraId);

// The first record contains the values of the whole effect.
typedef struct
{
/* 0x00 */ s32 type; // of a sheep: 1 if it has a duration and a vertical speed
/* 0x04 */ Vec3 position; // of a sheep: relative to the effect
/* 0x10 */ f32 scale;
/* 0x14 */ s32 duration;
/* 0x18 */ f32 velocityY;
/* 0x1C */ f32 gravity;
/* 0x20 */ s32 animPoseId; // only the one of the first record is drawn
/* 0x24 */ s32 state;
/* 0x28 */ s32 delay;
/* 0x2C */ f32 speed;
/* 0x30 */ s32 soundId;
} SheepWork;
SIZE_ASSERT(SheepWork, 0x34)

EffEntry * fn_800CCE68(s32 type, f32 x, f32 y, f32 z);
void fn_800CD1A0(EffEntry * entry);
void fn_800CD63C(s32 cameraId, void * param);

EffEntry * fn_800CCE68(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "sheep";
    entry->count = 1 + SHEEP_COUNT;
    SheepWork * work =
        (SheepWork *) __memAlloc(HEAP_EFFECT, entry->count * sizeof(SheepWork));
    entry->userWork = work;
    entry->mainFunc = fn_800CD1A0;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->state = 0;
    work->animPoseId = -1;

    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        work->type = irand(100) < 20;
        work->position.x = -400.0f;
        work->position.y = -200.0f + frand(400.0f);
        work->position.z = 0.0f;
        work->animPoseId = -1;
        work->state = 0;
        work->scale = 1.5f * ((irand(5) + 8) / 10.0f);
        work->speed = (irand(20) + 30) / 10.0f;
        work->delay = i + irand(40);
        work->position.z = 100 - irand(200);
        if (work->type != 0)
        {
            // The vertical movement is back at its start after this duration
            work->duration = (s32) ((25 + irand(25)) / work->speed);
            work->gravity = 0.1f;
            work->velocityY = work->gravity * work->duration / 2.0f;
        }
        if (entry->count - 1 == i)
        {
            // The last sheep comes late and through the middle
            work->position.y = 0.0f;
            work->position.z = 0.0f;
            work->type = 0;
            work->scale = 1.0f;
            work->delay = entry->count + 200;
        }
        CamEntry * camera = camGetPtr(CAM_ID_2D);
        work->position.x *= gp->framebufferHeight * camera->aspect / 608.0f;
    }
    return entry;
}

// The sheep cross the screen from left to right. Some of them jump. The first and the last one
// have a sound that follows them.
void fn_800CD1A0(EffEntry * entry)
{
    SheepWork * work;
    s32 i;
    s32 finished = 0;
    SheepWork * root = (SheepWork *) entry->userWork;
    s32 context = gp->unknown_0xc4 != 0;
    Vec3 origin = {root->position.x, root->position.y, root->position.z};
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        if (root->animPoseId != -1)
            animPoseRelease(root->animPoseId);
        spsndSFXOff(((SheepWork *) entry->userWork)[1].soundId);
        s32 last = entry->count - 1;
        spsndSFXOff(((SheepWork *) entry->userWork)[last].soundId);
        effDelete(entry);
        return;
    }

    if (!animGroupBaseAsync("EFF_hituji", context, NULL))
        return;
    if (root->animPoseId == -1)
    {
        root->animPoseId = animPoseEntry("EFF_hituji", context);
        animPoseSetAnim(root->animPoseId, "A_1", true);
        animPoseSetMaterialFlagOn(root->animPoseId, 0x60000000);
    }
    if (root->animPoseId != -1)
        animPoseMain(root->animPoseId);

    work = root + 1;
    for (i = 1; i < entry->count; i++, work++)
    {
        switch (work->state)
        {
            case 0: // waits
                if (--work->delay < 0)
                {
                    work->delay = 0;
                    if (i == 1)
                    {
                        Vec3 pos;
                        pos.x = origin.x + work->position.x;
                        pos.y = origin.y + work->position.y;
                        pos.z = origin.z + work->position.z;
                        work->soundId = spsndSFXOn_3D("SFX_I_NEMURE_HITUGI1", &pos);
                    }
                    else if (i == entry->count - 1)
                    {
                        Vec3 pos;
                        pos.x = origin.x + work->position.x;
                        pos.y = origin.y + work->position.y;
                        pos.z = origin.z + work->position.z;
                        work->soundId = spsndSFXOn_3D("SFX_I_NEMURE_HITUGI2", &pos);
                    }
                    work->state++;
                }
                break;
            case 1: // crosses the screen
                if (i == 1 || i == entry->count - 1)
                {
                    Vec3 pos;
                    pos.x = origin.x + work->position.x;
                    pos.y = origin.y + work->position.y;
                    pos.z = origin.z + work->position.z;
                    spsndSetSfxPlayerPos((u32) work->soundId, &pos);
                }
                if (work->position.x < 500.0f)
                {
                    work->position.x += work->speed;
                    if (work->type == 1)
                    {
                        work->position.y += work->velocityY;
                        work->velocityY -= work->gravity;
                        if (work->position.y < 0.0f)
                        {
                            work->position.y = 0.0f;
                            work->velocityY *= -1.0f;
                        }
                    }
                }
                else
                {
                    work->state++;
                }
                if ((gp->frameCounter + (u32) i) % 10 == 0)
                {
                    fn_800C9978(fn_800C7B40(0, origin.x + work->position.x,
                                            10.0f + (origin.y + work->position.y),
                                            origin.z + work->position.z,
                                            0.3f + irand(30) / 100.0f), CAM_ID_2D);
                }
                break;
            case 2: // has left the screen
                if (i == entry->count - 2)
                    spsndSFXOff(((SheepWork *) entry->userWork)[1].soundId);
                if (i == entry->count - 1)
                    spsndSFXOff(work->soundId);
                work->state++;
                break;
            case 3:
                finished++;
                break;
        }
    }

    if (finished >= entry->count - 1)
    {
        work = (SheepWork *) entry->userWork;
        if (work->animPoseId != -1)
            animPoseRelease(work->animPoseId);
        effDelete(entry);
        return;
    }
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_800CD63C, entry);
}

void fn_800CD63C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SheepWork * work = (SheepWork *) entry->userWork;
    s32 i;
    s32 animPoseId = work->animPoseId;
    if (animPoseId != -1)
    {
        Mtx34 mtx, scale, base;
        PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
        work++;
        for (i = 1; i < entry->count; i++, work++)
        {
            PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
            PSMTXScale(scale, work->scale, work->scale, work->scale);
            PSMTXConcat(mtx, scale, mtx);
            PSMTXConcat(base, mtx, mtx);
            animPoseDrawMtx(animPoseId, mtx, 1, 0.0f, 10.0f);
            animPoseDrawMtx(animPoseId, mtx, 2, 0.0f, 10.0f);
            animPoseDrawMtx(animPoseId, mtx, 3, 0.0f, 10.0f);
        }
    }
}

}
