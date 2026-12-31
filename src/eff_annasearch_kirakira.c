#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

#define ANNA_SEARCH_PARTICLE_COUNT 4

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
s32 fn_800622E0(EffTargetUnion * target, s32 param_2, Mtx34 mtx, void * param_4, void * param_5,
                f32 param_6, f32 param_7, f32 param_8, f32 scaleX, f32 scaleY, f32 scaleZ);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_80063178(EffTargetUnion * target, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);

typedef struct
{
/* 0x00 */ u16 active;
/* 0x02 */ s16 frame;
/* 0x04 */ Mtx34 mtx;
} AnnaSearchKirakiraParticle;
SIZE_ASSERT(AnnaSearchKirakiraParticle, 0x34)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s16 type; // only 0 is valid
/* 0x006 */ s16 timer; // until the next particle
/* 0x008 */ s16 duration; // in frames
/* 0x00C */ AnnaSearchKirakiraParticle particles[ANNA_SEARCH_PARTICLE_COUNT];
/* 0x0DC */ EffTargetUnion target;
} AnnaSearchKirakiraWork;
SIZE_ASSERT(AnnaSearchKirakiraWork, 0xf8)

typedef struct
{
/* 0x00 */ s32 base;
/* 0x04 */ s32 range; // of the random part
} AnnaSearchKirakiraTiming;
SIZE_ASSERT(AnnaSearchKirakiraTiming, 0x8)

typedef struct
{
/* 0x00 */ const char * name;
/* 0x04 */ const char * anim;
} AnnaSearchKirakiraAnim;
SIZE_ASSERT(AnnaSearchKirakiraAnim, 0x8)

extern AnnaSearchKirakiraTiming lbl_804A5C40[6];
extern AnnaSearchKirakiraAnim lbl_804A5C70[1];

EffEntry * fn_8024B1E8(s32 type);
void fn_8024B2E4(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
void fn_8024B2F0(EffEntry * entry);
void fn_8024B57C(s32 cameraId, void * param);

EffEntry * fn_8024B1E8(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "annasearch_kirakira";
    AnnaSearchKirakiraWork * work =
        (AnnaSearchKirakiraWork *) __memAlloc(HEAP_EFFECT, sizeof(AnnaSearchKirakiraWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024B2F0;
    entry->flags |= 2;
    work->type = (s16) type;
    work->animId = fn_8005FB4C(lbl_804A5C70[type].name, lbl_804A5C70[type].anim);
    work->duration = (s16) fn_8005FD6C((u32) work->animId);
    for (s32 i = 0; i < ANNA_SEARCH_PARTICLE_COUNT; i++)
        work->particles[i].active = 0;
    work->timer = (s16) (lbl_804A5C40[work->type].base + irand(lbl_804A5C40[work->type].range));
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_8024B2E4(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz)
{
    fn_80063178(&((AnnaSearchKirakiraWork *) entry->userWork)->target, x, y, z, dx, dy, dz);
}

// Adds particles at random places on the target and advances the active ones
void fn_8024B2F0(EffEntry * entry)
{
    s32 i;
    AnnaSearchKirakiraWork * work =
        (AnnaSearchKirakiraWork *) entry->userWork;
    // Never changed, so the drawing order doesn't depend on the target
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    if (--work->timer <= 0)
    {
        bool found = false;
        for (i = 0; i < ANNA_SEARCH_PARTICLE_COUNT; i++)
        {
            if (!work->particles[i].active)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            // MWCC evaluates the random y argument before x, as in eff_kirakira.
            if (fn_800622E0(&work->target, 0, work->particles[i].mtx, NULL, NULL,
                            frand(1.0f) - 0.5f, frand(1.0f), 0.5f, 1.0f, 1.0f, 1.0f))
            {
                work->particles[i].active = 1;
                work->particles[i].frame = 0;
            }
            work->timer =
                (s16) (lbl_804A5C40[work->type].base + irand(lbl_804A5C40[work->type].range));
        }
    }

    for (i = 0; i < ANNA_SEARCH_PARTICLE_COUNT; i++)
    {
        if (work->particles[i].active)
        {
            if (work->particles[i].frame > work->duration)
            {
                work->particles[i].active = 0;
            }
            else
            {
                work->particles[i].frame++;
                activeCount++;
            }
        }
    }
    if (activeCount != 0)
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8024B57C, entry);
}

void fn_8024B57C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    AnnaSearchKirakiraWork * work =
        (AnnaSearchKirakiraWork *) entry->userWork;
    for (s32 i = 0; i < ANNA_SEARCH_PARTICLE_COUNT; i++)
    {
        if (work->particles[i].active)
        {
            fn_8005F714(work->animId, work->particles[i].mtx,
                        (f32) (work->particles[i].frame - 1));
        }
    }
}

}
