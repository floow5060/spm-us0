/* This file is not linked into the final DOL. */

#include <common.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <wii/mtx.h>
#include <spm/eff_sub.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/acdrv.h>
#include <wii/gx.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F984(EffSubCallback * callback, void * param);
void fn_8005FA50(s32 value);
void fn_800CC67C(Mtx34 mtx, s32 param_2, s32 amount, u8 alpha, s32 param_5);

typedef struct
{
/* 0x00 */ s32 animId;
/* 0x04 */ s32 secondAnimId;
/* 0x08 */ Vec3 position;
/* 0x14 */ s16 type;
/* 0x16 */ s16 frame;
/* 0x18 */ s16 duration;
/* 0x1C */ s32 damage;
/* 0x20 */ u8 gravity;
/* 0x21 */ bool flip;
} DamageStarWork;
SIZE_ASSERT(DamageStarWork, 0x24)

void fn_800BCB94(EffEntry * entry, const Vec3 * pos);
void fn_800BCD34(EffEntry * entry);
void fn_800BCD64(EffEntry * entry);
void fn_800BCE24(s32 mode, Mtx34 src, void * param, f32 time);
void fn_800BCF1C(s32 cameraId, void * param);
void fn_800BD120(s32 cameraId, void * param);

EffEntry * damageEffect(f32 x, f32 y, f32 z, int type, s32 damage)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "damage_star";
    DamageStarWork * work = (DamageStarWork *) __memAlloc(HEAP_EFFECT, sizeof(DamageStarWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BCD64;
    entry->flags |= 2;
    work->type = (s16) type;
    if (type == 0)
    {
        work->animId = fn_8005FB4C("damage_star", "A");
        work->secondAnimId = fn_8005FB4C("damage_star", "C");
    }
    else
    {
        work->animId = fn_8005FB4C("damage_star", "B");
        work->secondAnimId = 0;
    }
    work->position = (Vec3) {x, y, z};
    work->frame = 0;
    work->duration = (s16) fn_8005FD6C((u32) work->animId);
    if (work->secondAnimId && work->duration < (s16) fn_8005FD6C((u32) work->secondAnimId))
        work->duration = (s16) fn_8005FD6C((u32) work->secondAnimId);
    work->damage = damage;
    work->gravity = MARIO_GRAVITY_DOWN;
    work->flip = false;
    return entry;
}

void fn_800BCB94(EffEntry * entry, const Vec3 * pos)
{
    DamageStarWork * work = (DamageStarWork *) entry->userWork;
    MarioWork * mp = marioGetPtr();
    work->gravity = (u8) marioGetGravity();
    work->flip = false;
    if (pos == NULL)
        return;

    if (camCheck3d(CAM_ID_3D))
    {
        switch (work->gravity)
        {
            case MARIO_GRAVITY_DOWN:
                if (mp->position.z < pos->z)
                    work->flip = true;
                break;
            case MARIO_GRAVITY_UP:
                if (mp->position.z > pos->z)
                    work->flip = true;
                break;
            case MARIO_GRAVITY_LEFT:
                if (mp->position.z > pos->z)
                    work->flip = true;
                break;
            case MARIO_GRAVITY_RIGHT:
                if (mp->position.z < pos->z)
                    work->flip = true;
                break;
        }
    }
    else
    {
        switch (work->gravity)
        {
            case MARIO_GRAVITY_DOWN:
                if (mp->position.x < pos->x)
                    work->flip = true;
                break;
            case MARIO_GRAVITY_UP:
                if (mp->position.x > pos->x)
                    work->flip = true;
                break;
            case MARIO_GRAVITY_LEFT:
                if (mp->position.y > pos->y)
                    work->flip = true;
                break;
            case MARIO_GRAVITY_RIGHT:
                if (mp->position.y < pos->y)
                    work->flip = true;
                break;
        }
    }
}

void fn_800BCD34(EffEntry * entry)
{
    DamageStarWork * work = (DamageStarWork *) entry->userWork;
    work->gravity = (u8) marioGetGravity();
}

void fn_800BCD64(EffEntry * entry)
{
    DamageStarWork * work = (DamageStarWork *) entry->userWork;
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
    if (acIsRunning())
        dispEntry(CAM_ID_2D, 13, dispCalcZ(&work->position), fn_800BD120, entry);
    else
        dispEntry(CAM_ID_9, 13, dispCalcZ(&work->position), fn_800BCF1C, entry);
}

void fn_800BCE24(s32 mode, Mtx34 src, void * param, f32 time)
{
    (void) time;
    EffEntry * entry = (EffEntry *) param;
    DamageStarWork * work = (DamageStarWork *) entry->userWork;
    if (mode == 1)
    {
        Mtx34 scale, mtx;
        PSMTXScale(scale, work->flip ? -0.124f : 0.124f, 0.124f, 0.124f);
        PSMTXConcat(src, scale, mtx);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(true);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(false, GX_ALWAYS, false);
        if (work->type == 0)
            fn_800CC67C(mtx, 4, work->damage, 255, 0);
        else
            fn_800CC67C(mtx, 2, work->damage, 255, 0);
    }
}

void fn_800BCF1C(s32 cameraId, void * param)
{
    static const f32 angles[MARIO_GRAVITY_MAX] = {0.0f, 180.0f, -90.0f, 90.0f};
    EffEntry * entry = (EffEntry *) param;
    DamageStarWork * work = (DamageStarWork *) entry->userWork;
    Mtx34 mtx, temp, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    if (work->type == 0 && (marioGetPtr()->flags & MARIO_FLAG_BG_MODE))
    {
        PSMTXScale(temp, 0.6f, 0.6f, 1.0f);
        PSMTXConcat(mtx, temp, mtx);
    }
    PSMTXRotRad(DEG_TO_RAD(angles[work->gravity]), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->flip)
    {
        PSMTXScale(temp, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, temp, mtx);
    }
    fn_8005FA50(0);
    fn_8005F714(work->animId, mtx, work->frame - 1);
    if (work->damage >= 0)
    {
        fn_8005F984(fn_800BCE24, param);
        fn_8005F714(work->animId, mtx, work->frame - 1);
        fn_8005F984(NULL, NULL);
    }
    if (work->secondAnimId)
        fn_8005F714(work->secondAnimId, mtx, work->frame - 1);
    fn_8005FA50(-1);
}

void fn_800BD120(s32 cameraId, void * param)
{
    (void) cameraId;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    Mtx34 view;
    f32 projection[7];
    GXGetProjectionv(projection);
    GXSetProjection(cam->projMtx, cam->projectionType);
    PSMTXCopy(camGetCurPtr()->viewMtx, view);
    PSMTXCopy(cam->viewMtx, camGetCurPtr()->viewMtx);
    fn_800BCF1C(CAM_ID_3D, param);
    GXSetProjectionv(projection);
    PSMTXCopy(view, camGetCurPtr()->viewMtx);
}

}
