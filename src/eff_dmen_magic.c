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
/* 0x00 */ s32 state; // 0 first animation, 1 second animation, 2 falling
/* 0x04 */ s32 active;
/* 0x08 */ s32 frame;
/* 0x0C */ f32 angleX; // in degrees, like the next five
/* 0x10 */ f32 angleZ;
/* 0x14 */ f32 angleY;
/* 0x18 */ f32 angleSpeedX;
/* 0x1C */ f32 angleSpeedZ;
/* 0x20 */ f32 angleSpeedY;
/* 0x24 */ Vec2 position;
/* 0x2C */ Vec2 velocity; // for the fall
} DmenMagicPart;
SIZE_ASSERT(DmenMagicPart, 0x34)

typedef struct
{
/* 0x000 */ s32 state; // 0 start, 1 loop, 2 end
/* 0x004 */ Vec3 position;
/* 0x010 */ f32 scale;
/* 0x014 */ f32 angleY; // of the target, in degrees
/* 0x018 */ s32 animIds[3]; // AB1, AB2, AB3, by the state
/* 0x024 */ s32 animIdC;
/* 0x028 */ s32 animIdsD[2]; // D1, D2
/* 0x030 */ s32 command; // 0 none, 1 end, 2 shrink
/* 0x034 */ s32 frame; // of the current state
/* 0x038 */ s32 durations[3]; // of AB1, AB2, AB3, in frames
/* 0x044 */ f32 rotation; // in degrees
/* 0x048 */ f32 rotationSpeed;
/* 0x04C */ s32 activeC;
/* 0x050 */ s32 frameC;
/* 0x054 */ s32 durationC;
/* 0x058 */ DmenMagicPart parts[3];
/* 0x0F4 */ s32 durationD; // of D1
/* 0x0F8 */ EffTargetUnion target;
} DmenMagicWork;
SIZE_ASSERT(DmenMagicWork, 0x114)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005FACC(bool enable);
void fn_8005F998(GXColor color);
EffEntry * fn_8009A6F0(f32 x, f32 y, f32 z);
void fn_8009A944(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_8009A958(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_8009A978(EffEntry * entry, s32 evtId, const char * name);
void fn_8009A984(EffEntry * entry, s32 value);
void fn_8009A994(EffEntry * entry);
void fn_8009ACFC(s32 cameraId, void * param);

EffEntry * fn_8009A6F0(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_magic";
    DmenMagicWork * work = (DmenMagicWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenMagicWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009A994;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("dmen_magic", "AB1");
    work->animIds[1] = fn_8005FB4C("dmen_magic", "AB2");
    work->animIds[2] = fn_8005FB4C("dmen_magic", "AB3");
    work->animIdC = fn_8005FB4C("dmen_magic", "C");
    work->animIdsD[0] = fn_8005FB4C("dmen_magic", "D1");
    work->animIdsD[1] = fn_8005FB4C("dmen_magic", "D2");
    work->state = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleY = 0.0f;
    work->rotation = 0.0f;
    work->rotationSpeed = -2.0f;
    work->frame = 0;
    work->durations[0] = (s32) fn_8005FD6C((u32) work->animIds[0]);
    work->durations[1] = (s32) fn_8005FD6C((u32) work->animIds[1]);
    work->durations[2] = (s32) fn_8005FD6C((u32) work->animIds[2]);
    work->activeC = 1;
    work->frameC = 0;
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdC);
    work->durationD = (s32) fn_8005FD6C((u32) work->animIdsD[0]);

    work->parts[0].angleX = 0.0f;
    work->parts[0].angleY = 0.0f;
    work->parts[0].angleZ = 0.0f;
    work->parts[0].angleSpeedX = 0.0f;
    work->parts[0].angleSpeedY = 0.0f;
    work->parts[0].angleSpeedZ = 3.0f;
    work->parts[1].angleX = 40.0f;
    work->parts[1].angleY = 30.0f;
    work->parts[1].angleZ = 10.0f;
    work->parts[1].angleSpeedX = 0.0f;
    work->parts[1].angleSpeedY = 0.0f;
    work->parts[1].angleSpeedZ = -3.0f;
    work->parts[2].angleX = 60.0f;
    work->parts[2].angleY = 10.0f;
    work->parts[2].angleZ = 90.0f;
    work->parts[2].angleSpeedX = 0.0f;
    work->parts[2].angleSpeedY = 0.0f;
    work->parts[2].angleSpeedZ = 2.0f;
    for (s32 i = 0; i < 3; i++)
    {
        work->parts[i].state = 0;
        work->parts[i].active = 0;
        work->parts[i].position.x = 0.0f;
        work->parts[i].position.y = 0.0f;
        work->parts[i].velocity.x = frand(10.0f) - 5.0f;
        work->parts[i].velocity.y = 6.0f + frand(2.0f);
    }
    work->command = 0;
    work->scale = 1.0f;
    fn_80063080(&work->target);
    return entry;
}

void fn_8009A944(EffEntry * entry, f32 x, f32 y, f32 z)
{
    DmenMagicWork * work = (DmenMagicWork *) entry->userWork;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
}

void fn_8009A958(EffEntry * entry, f32 * x, f32 * y, f32 * z)
{
    DmenMagicWork * work = (DmenMagicWork *) entry->userWork;
    *x = work->position.x;
    *y = work->position.y;
    *z = work->position.z;
}

void fn_8009A978(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((DmenMagicWork *) entry->userWork)->target, evtId, name);
}

void fn_8009A984(EffEntry * entry, s32 value)
{
    ((DmenMagicWork *) entry->userWork)->command = value + 1;
}

void fn_8009A994(EffEntry * entry)
{
    DmenMagicWork * work = (DmenMagicWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->command = 1;
    }
    switch (work->state)
    {
        case 0:
            if (work->frame > work->durations[0])
            {
                work->frame = 0;
                work->state++;
            }
            break;
        case 1:
            if (work->command == 1)
            {
                work->frame = 0;
                work->state++;
                break;
            }
            if (!work->parts[0].active && work->frame > 8)
                work->parts[0].active = true;
            if (!work->parts[1].active && work->frame > 16)
                work->parts[1].active = true;
            if (!work->parts[2].active && work->frame > 24)
                work->parts[2].active = true;
            break;
        case 2:
            if (work->frame > work->durations[2] + 60)
            {
                effDelete(entry);
                return;
            }
            break;
    }
    if (work->command == 2)
    {
        work->scale -= 0.1f;
        if (work->scale <= 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    work->frame++;
    work->rotation += work->rotationSpeed;
    if (work->activeC)
    {
        if (work->frameC > work->durationC)
            work->activeC = false;
        work->frameC++;
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (!work->parts[i].active)
            continue;
        switch (work->parts[i].state)
        {
            case 0:
                if (work->parts[i].frame > work->durationD)
                {
                    work->parts[i].frame = 0;
                    work->parts[i].state++;
                }
                break;
            case 1:
                if (work->command == 1)
                {
                    work->parts[i].angleSpeedX = 0.0f;
                    work->parts[i].angleSpeedY = 0.0f;
                    work->parts[i].angleSpeedZ = 0.0f;
                    work->parts[i].state++;
                }
                break;
            case 2:
                work->parts[i].position.x += work->parts[i].velocity.x;
                work->parts[i].position.y += work->parts[i].velocity.y;
                work->parts[i].velocity.y -= 0.2f;
                work->parts[i].frame--; // the animation stands still
                break;
        }
        work->parts[i].frame++;
        work->parts[i].angleX += work->parts[i].angleSpeedX;
        work->parts[i].angleY += work->parts[i].angleSpeedY;
        work->parts[i].angleZ += work->parts[i].angleSpeedZ;
    }

    f32 scaleX, scaleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &angleZ, 0.0f, 0.5f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009ACFC, entry);
}

void fn_8009ACFC(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    DmenMagicWork * work = (DmenMagicWork *) entry->userWork;
    Mtx34 mtx, move, part;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 0.1f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->rotation), move, 'z');
    PSMTXConcat(mtx, move, move);
    fn_8005F714(work->animIds[work->state], move, (f32) (work->frame - 1));
    if (work->activeC)
    {
        fn_8005FACC(true);
        fn_8005F998((GXColor) {0, 0, 0, 255});
        fn_8005F714(work->animIdC, mtx, (f32) (work->frameC - 1));
        fn_8005FACC(false);
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
    for (s32 i = 0; i < 3; i++)
    {
        if (!work->parts[i].active)
            continue;
        PSMTXTrans(move, work->parts[i].position.x, work->parts[i].position.y, 0.0f);
        PSMTXConcat(mtx, move, part);
        PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleX), move, 'x');
        PSMTXConcat(part, move, part);
        PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleY), move, 'y');
        PSMTXConcat(part, move, part);
        PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleZ), move, 'z');
        PSMTXConcat(part, move, part);
        fn_8005F714(work->animIdsD[work->parts[i].state != 0], part,
                    (f32) (work->parts[i].frame - 1));
    }
}

}
