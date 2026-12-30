/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
EffEntry * fn_800AB4E8(s32 type, f32 x, f32 y, f32 z);
void fn_800AB5EC(EffEntry * entry, s32 cameraId);
void fn_800AB5F8(EffEntry * entry, Vec3 * pos);
void fn_80095F84(s32 cameraId, void * param);

typedef struct
{
    bool active;
    f32 x, y;
    f32 dx, dy;
    s32 frame;
} HeartParticle;
SIZE_ASSERT(HeartParticle, 0x18)

typedef struct
{
    bool active;
    Vec3 angle;
    Vec3 speed;
    s32 frame;
} HeartRotation;
SIZE_ASSERT(HeartRotation, 0x20)

typedef struct
{
    bool active;
    s32 frame;
} HeartTimer;
SIZE_ASSERT(HeartTimer, 8)

typedef struct
{
    s32 type;
    s32 colourIndex;
    s32 state;
    bool start;
    Vec3 pos;
    u8 unknown_0x1c[4];
    s32 animIds[6];
    bool active;
    s32 frame;
    HeartParticle particles[3];
    HeartRotation rotations[12];
    HeartTimer timers[2];
    f32 scale;
    s32 cameraId;
    bool fadeIn;
    f32 alpha;
    f32 targetLayerScale;
    f32 layerScale;
    f32 angle;
    f32 speed;
    f32 targetAngle;
    bool fadeInTimers;
    f32 timerAlpha;
    bool restoreColour;
    f32 colourFactor;
    s32 mode;
    s32 stage;
    f32 layer1;
    f32 layer2;
    f32 intensity;
    f32 timerIntensity;
    EffEntry * child;
} PureHeartWork;
SIZE_ASSERT(PureHeartWork, 0x268)
OFFSET_ASSERT(PureHeartWork, rotations, 0x88)
OFFSET_ASSERT(PureHeartWork, cameraId, 0x21c)

static inline void initParticle(HeartParticle * particle, s32 frame)
{
    particle->frame = frame;
    f32 angle = frand(360.0f);
    f32 radius = 10.0f;
    f32 t = particle->frame / 60.0f;
    f32 s, c;
    sincosf(angle, &s, &c);
    particle->x = t * (s * radius);
    particle->y = t * (c * radius);
    particle->dx = (s * radius) / 60.0f;
    particle->dy = (c * radius) / 60.0f;
}

static inline void initRotation(HeartRotation * rotation, s32 frame)
{
    rotation->frame = frame;
    rotation->angle.x = frand(360.0f);
    rotation->angle.y = frand(360.0f);
    rotation->angle.z = frand(360.0f);
    rotation->speed.x = frand(3.0f) - 1.5f;
    rotation->speed.y = frand(3.0f) - 1.5f;
    rotation->speed.z = frand(3.0f) - 1.5f;
}

static inline void removeChild(PureHeartWork * work)
{
    if (work->child != NULL)
    {
        effSoftDelete(work->child);
        work->child = NULL;
    }
}

static inline void advanceLayer(PureHeartWork * work, f32 * layer, bool increase)
{
    switch (work->stage)
    {
        case 0:
            work->stage++;
            break;
        case 1:
            if (increase)
            {
                *layer += 1.0f / 120.0f;
                if (*layer > 1.0f)
                {
                    *layer = 1.0f;
                    work->stage++;
                }
            }
            else
            {
                *layer -= 1.0f / 120.0f;
                if (*layer < 0.0f)
                {
                    *layer = 0.0f;
                    work->stage++;
                }
            }
            break;
    }
}
EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_8009550C(EffEntry * entry, s32 * type);
void fn_8009551C(EffEntry * entry, u32 alpha);
void fn_8009556C(EffEntry * entry, s32 cameraId);
void fn_80095578(EffEntry * entry);
void fn_80095590(EffEntry * entry, f32 value);
void fn_800955A0(EffEntry * entry, bool enable);
void fn_800955AC(EffEntry * entry, bool rotate);
void fn_8009563C(EffEntry * entry, bool enable);
void fn_80095648(EffEntry * entry, bool enable);
void fn_80095654(EffEntry * entry, bool enable);
void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour);
void fn_800956D8(EffEntry * entry, s32 mode);
void fn_800957FC(EffEntry * entry);

EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "pure_heart";
    PureHeartWork * work = (PureHeartWork *) __memAlloc(HEAP_EFFECT, sizeof(PureHeartWork));
    entry->userWork = work;
    entry->mainFunc = fn_800957FC;
    entry->flags |= 2;
    work->cameraId = CAM_ID_3D;
    work->type = type;
    work->state = 0;
    if (work->type < 8)
        work->start = true;
    else if (work->type < 16)
        work->start = false;
    else
        work->start = true;

    if (work->type < 16)
        work->colourIndex = type % 8;
    else
        work->colourIndex = 8;
    if (work->type == 16)
    {
        work->animIds[0] = fn_8005FB4C("pure_heart", "A");
        work->animIds[1] = fn_8005FB4C("chaos", "A");
        work->animIds[2] = fn_8005FB4C("chaos", "C");
        work->animIds[3] = fn_8005FB4C("chaos", "D");
        work->animIds[4] = fn_8005FB4C("chaos", "E");
        work->animIds[5] = fn_8005FB4C("pure_heart", "E");
    }
    else
    {
        work->animIds[0] = fn_8005FB4C("pure_heart", "A");
        work->animIds[1] = fn_8005FB4C("pure_heart", "B");
        work->animIds[2] = fn_8005FB4C("pure_heart", "C");
        work->animIds[3] = fn_8005FB4C("pure_heart", "D");
        work->animIds[4] = fn_8005FB4C("pure_heart", "E");
    }

    work->frame = 0;
    work->pos.x = x;
    work->pos.y = y;
    work->pos.z = z;
    work->angle = 0.0f;
    work->speed = 2.0f;
    for (i = 0; i < 3; i++)
        initParticle(&work->particles[i], i * 20);
    for (i = 0; i < 12; i++)
        initRotation(&work->rotations[i], (i / 3) * 30);
    work->timers[0].frame = 0;
    work->timers[1].frame = 30;
    work->active = false;
    for (i = 0; i < 3; i++)
        work->particles[i].active = false;
    for (i = 0; i < 12; i++)
        work->rotations[i].active = true;
    work->timers[0].active = false;
    work->timers[1].active = false;
    work->scale = 1.0f;
    work->fadeIn = true;
    work->alpha = 1.0f;
    work->targetLayerScale = 1.0f;
    work->layerScale = 1.0f;
    work->targetAngle = -1.0f;
    work->fadeInTimers = true;
    work->timerAlpha = 1.0f;
    work->restoreColour = true;
    work->colourFactor = 1.0f;
    work->mode = -1;
    work->stage = 0;
    work->layer1 = 1.0f;
    work->layer2 = 1.0f;
    work->intensity = 1.0f;
    work->timerIntensity = 1.0f;
    work->child = NULL;
    return entry;
}

void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->pos.x = x;
    work->pos.y = y;
    work->pos.z = z;
}

void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    *x = work->pos.x;
    *y = work->pos.y;
    *z = work->pos.z;
}

void fn_8009550C(EffEntry * entry, s32 * type)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    *type = work->type;
}

void fn_8009551C(EffEntry * entry, u32 alpha)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->alpha = alpha / 255.0f;
    work->scale = alpha / 255.0f;
}

void fn_8009556C(EffEntry * entry, s32 cameraId)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->cameraId = cameraId;
}

void fn_80095578(EffEntry * entry)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->start = true;
    work->scale = 0.0f;
}

void fn_80095590(EffEntry * entry, f32 value)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->layerScale = value;
    work->targetLayerScale = value;
}

void fn_800955A0(EffEntry * entry, bool enable)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->fadeIn = enable;
}

void fn_800955AC(EffEntry * entry, bool rotate)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    if (rotate)
        work->targetAngle = -1.0f;
    else if (work->targetAngle < 0.0f)
        work->targetAngle = (s32) (180.0f + work->angle) / 180 * 180;
}

void fn_8009563C(EffEntry * entry, bool enable)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->fadeInTimers = enable;
}

void fn_80095648(EffEntry * entry, bool enable)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->restoreColour = enable;
}

void fn_80095654(EffEntry * entry, bool enable)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    work->targetLayerScale = enable ? 1.0f : 0.0f;
}

void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    if (hide)
    {
        work->fadeIn = false;
        work->alpha = 0.0f;
    }
    if (hideTimers)
    {
        work->fadeInTimers = false;
        work->timerAlpha = 0.0f;
    }
    if (stop)
    {
        work->targetAngle = 0.0f;
        work->angle = 0.0f;
    }
    if (clearColour)
    {
        work->restoreColour = false;
        work->colourFactor = 0.0f;
    }
}

void fn_800956D8(EffEntry * entry, s32 mode)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    switch (mode)
    {
        case 5:
            removeChild(work);
            work->child = fn_800AB4E8(1, work->pos.x, work->pos.y, work->pos.z);
            fn_800AB5EC(work->child, work->cameraId);
            return;
        case 1:
            removeChild(work);
            work->child = fn_800AB4E8(0, work->pos.x, work->pos.y, work->pos.z);
            fn_800AB5EC(work->child, work->cameraId);
            break;
        // US0 dispatches mode 3 separately from modes 2 and 4.
        case 3:
            removeChild(work);
            break;
        case 2:
        case 4:
            removeChild(work);
            break;
        case 7:
            work->timerIntensity = 0.2f;
            break;
        case 8:
            work->timerIntensity = 1.0f;
            break;
    }
    work->mode = mode;
    work->stage = 0;
}

void fn_800957FC(EffEntry * entry)
{
    PureHeartWork * work = (PureHeartWork *) entry->userWork;
    s32 i;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    switch (work->state)
    {
        case 0:
            if (work->start)
            {
                work->active = true;
                for (i = 0; i < 3; i++)
                    work->particles[i].active = true;
                for (i = 0; i < 12; i++)
                    work->rotations[i].active = true;
                for (i = 0; i < 2; i++)
                    work->timers[i].active = true;
                work->state++;
            }
            break;
        case 1:
            work->scale += 1.0f / 120.0f;
            if (work->scale > 1.0f)
                work->scale = 1.0f;
            break;
    }

    if (work->fadeIn)
    {
        work->alpha += 1.0f / 120.0f;
        if (work->alpha > 1.0f)
            work->alpha = 1.0f;
    }
    else
    {
        work->alpha -= 1.0f / 120.0f;
        if (work->alpha < 0.0f)
            work->alpha = 0.0f;
    }

    for (i = 0; i < 3; i++)
    {
        if (work->particles[i].active)
        {
            if (work->particles[i].frame > 60)
                initParticle(&work->particles[i], 0);
            work->particles[i].x += work->particles[i].dx;
            work->particles[i].y += work->particles[i].dy;
            work->particles[i].frame++;
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (work->timers[i].active)
        {
            if (work->timers[i].frame > 60)
                work->timers[i].frame = 0;
            work->timers[i].frame++;
        }
    }

    for (i = 0; i < 12; i++)
    {
        if (work->rotations[i].active)
        {
            if (work->rotations[i].frame > 120)
                initRotation(&work->rotations[i], 0);
            work->rotations[i].angle.x += work->rotations[i].speed.x;
            work->rotations[i].angle.y += work->rotations[i].speed.y;
            work->rotations[i].angle.z += work->rotations[i].speed.z;
            work->rotations[i].frame++;
        }
    }

    if (work->targetAngle >= 0.0f)
    {
        f32 step = 0.2f + work->speed * (work->targetAngle - work->angle) / 90.0f;
        if (step > work->speed)
            step = work->speed;
        work->angle += step;
        if (work->angle > work->targetAngle)
            work->angle = work->targetAngle;
    }
    else
    {
        work->angle += work->speed;
    }

    if (work->fadeInTimers)
    {
        work->timerAlpha += 1.0 / 120.0;
        if (work->timerAlpha > 1.0f)
            work->timerAlpha = 1.0f;
    }
    else
    {
        work->timerAlpha -= 1.0 / 120.0;
        if (work->timerAlpha < 0.0f)
            work->timerAlpha = 0.0f;
    }
    if (work->restoreColour)
    {
        work->colourFactor += 1.0 / 120.0;
        if (work->colourFactor > 1.0f)
            work->colourFactor = 1.0f;
    }
    else
    {
        work->colourFactor -= 1.0 / 120.0;
        if (work->colourFactor < 0.0f)
            work->colourFactor = 0.0f;
    }

    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->pos.x, work->pos.y, work->pos.z};
    if (work->child != NULL)
        fn_800AB5F8(work->child, &pos);

    switch (work->mode)
    {
        case 0:
            work->layer1 = 0.0f;
            work->layer2 = 0.0f;
            break;
        case 1:
            advanceLayer(work, &work->layer2, true);
            break;
        case 2:
            advanceLayer(work, &work->layer2, false);
            break;
        case 3:
            advanceLayer(work, &work->layer1, true);
            break;
        case 4:
            advanceLayer(work, &work->layer1, false);
            break;
        case 6:
            switch (work->stage)
            {
                case 0:
                    work->intensity = 0.0f;
                    work->layer2 = 1.0f;
                    work->layer1 = 1.0f;
                    work->stage++;
                    break;
                case 1:
                    work->intensity += 0.3f;
                    if (work->intensity > 1.0f)
                    {
                        work->intensity = 1.0f;
                        work->stage++;
                    }
                    break;
                case 2:
                    work->intensity -= 0.05f;
                    if (work->intensity < 0.0f)
                    {
                        work->intensity = 0.0f;
                        effDelete(entry);
                        return;
                    }
                    break;
            }
            break;
    }

    if ((work->layer1 != 0.0f || work->layer2 != 0.0f) && work->intensity != 0.0f)
        dispEntry(work->cameraId, 10, dispCalcZ(&pos), fn_80095F84, entry);
}

// NOT_DECOMPILED fn_80095F84

}
