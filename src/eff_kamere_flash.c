#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario.h>
#include <spm/gxsub.h>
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
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 animId;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ bool unknown_0x18; // if true, the time goes on at every system level
/* 0x19 */ GXColor color; // of the whole screen
} KamereFlashWork;
SIZE_ASSERT(KamereFlashWork, 0x20)
EffEntry * fn_8009A318(f32 x, f32 y, f32 z);
void fn_8009A414(EffEntry * entry);
void fn_8009A594(s32 cameraId, void * param);
void fn_8009A634(s32 cameraId, void * param);

EffEntry * fn_8009A318(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "kamere_flash";
    KamereFlashWork * work = (KamereFlashWork *) __memAlloc(HEAP_EFFECT, sizeof(KamereFlashWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009A414;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("kamere_flash", NULL);
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = 300;
    work->color = (GXColor) {200, 200, 200, 0};
    work->unknown_0x18 = false;
    return entry;
}

void fn_8009A414(EffEntry * entry)
{
    KamereFlashWork * work = (KamereFlashWork *) entry->userWork;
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
    if (work->frame < 5)
        work->color.a = (u8) (255 * work->frame / 5);
    else if (work->frame < 60)
        work->color.a = 255;
    else if (work->frame < 300)
        work->color.a = (u8) (255 - 255 * (work->frame - 60) / 240);
    else
        work->color.a = 0;
    if (work->unknown_0x18 || spmarioGetSystemLevel() == 0)
        work->frame++;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009A594, entry);
    if (work->color.a != 0)
        dispEntry(CAM_ID_2D, 4, 800.0f, fn_8009A634, entry);
}

void fn_8009A594(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    KamereFlashWork * work = (KamereFlashWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

void fn_8009A634(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    KamereFlashWork * work = (KamereFlashWork *) entry->userWork;
    CamEntry * camera = camGetPtr(cameraId);
    // The effect uses the framebuffer width for the vertical span.
    f32 height = (f32) gp->framebufferWidth;
    f32 width = height * camera->aspect;
    gxsubInit_Cam(camera);
    gxsubDrawQuad(-width / 2.0f, height / 2.0f, width, height, work->color);
}

}
