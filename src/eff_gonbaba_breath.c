/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff/eff_gonbaba_breathe.h>
#include <spm/system.h>

extern "C" {

extern GXColor * lbl_803CAA24[9];

void fn_800C6194(EffGonbabaBreath * work, s32 index, s32 type);
void fn_800C67BC(EffEntry * entry);
void fn_800C7074(s32 cameraId, void * param);
void fn_800C77C4(EffEntry * effect, s32 index);
void fn_800C780C(EffEntry * effect, Vec3 * direction);
void fn_800C7940(EffEntry * effect, Mtx34 mtx);
f32 fn_800C7A44(EffEntry * effect, s32 index, Mtx34 base, Mtx34 mtx);

static inline void setParticleColors(EffGonbabaBreath * work, s32 type)
{
    s32 palette = type % 10;
    work->red = lbl_803CAA24[palette][3].r;
    work->green = lbl_803CAA24[palette][3].g;
    work->blue = lbl_803CAA24[palette][3].b;
    work->targetRed = lbl_803CAA24[palette][0].r;
    work->targetGreen = lbl_803CAA24[palette][0].g;
    work->targetBlue = lbl_803CAA24[palette][0].b;
}

static inline void advanceFlame(EffGonbabaBreath * work, f32 growth)
{
    work->duration--;
    if (work->duration < 32)
        work->alpha = work->duration * 8;
    if (work->scale < 1.4f)
        work->scale += (1.5f - work->scale) / 4.0f;
    else
        work->scale *= growth;
    work->velocityX *= 0.995f;
    work->velocityY *= 1.05f;
    work->position.x += work->velocityX;
    work->position.y += work->velocityY;
}

static inline void updateSpark(EffGonbabaBreath * work, s32 lifetime)
{
    work->velocityX *= 0.9f;
    work->velocityY *= 0.9f;
    work->position.x += work->velocityX;
    work->position.y += work->velocityY;
    work->red = (s32) intplGetValue(11, (f32) work->red, (f32) work->targetRed,
                                    lifetime - work->duration, lifetime);
    work->green = (s32) intplGetValue(11, (f32) work->green, (f32) work->targetGreen,
                                      lifetime - work->duration, lifetime);
    work->blue = (s32) intplGetValue(11, (f32) work->blue, (f32) work->targetBlue,
                                     lifetime - work->duration, lifetime);
}

void fn_800C6194(EffGonbabaBreath * work, s32 index, s32 type)
{
    work->type = type;
    switch (type)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        work->delay = (s16) (index * 4);
        work->position.x = 0.0f;
        work->position.y = 0.0f;
        work->position.z = 0.0f;
        work->scale = 0.0f;
        work->velocityX = -2.4f;
        work->velocityY = 0.1f;
        work->duration = 64;
        work->alpha = 255;
        break;
    case 7:
        work->delay = (s16) (index * 8);
        work->position.x = 0.0f;
        work->position.y = 0.0f;
        work->position.z = 0.0f;
        work->scale = 0.0f;
        work->velocityX = -2.0f;
        work->velocityY = 0.1f;
        work->duration = 64;
        work->alpha = 255;
        break;
    case 8:
        work->delay = (s16) (index * 6);
        work->position.x = 0.0f;
        work->position.y = 0.0f;
        work->position.z = 0.0f;
        work->scale = 0.0f;
        work->velocityX = -3.0f;
        work->velocityY = -1.0f;
        work->duration = 42;
        work->alpha = 255;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    {
        f32 speed;
        f32 angle = 240.0f + (f32) irand(60);
        speed = (f32) (irand(50) + 10) / 10.0f;
        speed *= 1.5f;
        work->delay = (s16) index;
        work->position.x = 0.0f;
        work->position.y = 0.0f;
        work->position.z = 0.0f;
        work->velocityX = speed * sinf(DEG_TO_RAD(angle));
        work->velocityY = speed * cosf(DEG_TO_RAD(angle));
        work->scale = 1.0f;
        work->duration = 30;
        work->alpha = 255;
        setParticleColors(work, type);
        break;
    }
    case 17:
    case 18:
    {
        f32 speed;
        f32 angle = 225.0f + (f32) irand(90);
        speed = (f32) (irand(50) + 10) / 10.0f;
        speed *= 1.5f;
        work->delay = (s16) irand(100);
        work->position.x = 0.0f;
        work->position.y = 0.0f;
        work->position.z = 0.0f;
        work->velocityX = speed * sinf(DEG_TO_RAD(angle));
        work->velocityY = speed * cosf(DEG_TO_RAD(angle));
        work->scale = 1.0f;
        work->duration = 60;
        work->alpha = 255;
        setParticleColors(work, type);
        break;
    }
    }
    work->angle = 0.0f;
    work->angularVelocity = 5.0f + frand(10.0f);
    if (irand(1000) < 500)
        work->angularVelocity *= -1.0f;
}

// NOT_DECOMPILED fn_800C659C
void fn_800C67BC(EffEntry * entry)
{
    s32 remaining;
    EffGonbabaBreath * work = (EffGonbabaBreath *) entry->userWork;
    Vec3 pos;
    pos.x = work->position.x;
    pos.y = work->position.y;
    pos.z = work->position.z;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        if (work->type == 8 || work->type == 18)
            work->duration = 24;
        else
            work->duration = 32;
        if (work->secondEffect != NULL)
            effSoftDelete(work->secondEffect);
    }
    if (work->duration < 1000)
        work->duration--;
    if (work->duration < 32)
        work->alpha = work->duration * 8;
    remaining = work->duration;
    if (work->type != 8 && remaining < 0)
    {
        effDelete(entry);
        return;
    }

    // The first record controls the emitter. The rest are individual particles.
    work++;
    for (s32 i = 1; i < entry->count; i++, work++)
    {
        if (work->delay != 0)
        {
            if ((work->type == 8 || work->type == 18) && remaining < 24)
            {
                work->duration = 0;
                work->delay = 1;
            }
            work->delay--;
            continue;
        }

        switch (work->type)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (work->duration == 0)
            {
                fn_800C6194(work, i, work->type);
                continue;
            }
            advanceFlame(work, 1.05f);
            break;
        case 7:
            if (work->duration == 0)
            {
                fn_800C6194(work, 0, work->type);
                continue;
            }
            advanceFlame(work, 1.03f);
            break;
        case 8:
            if (remaining > 24)
            {
                if (work->duration == 0)
                {
                    fn_800C6194(work, 0, work->type);
                    continue;
                }
            }
            else if (work->duration == 0)
                continue;
            work->duration--;
            if (work->alpha > 0 && work->duration < 21)
                work->alpha = work->duration * 12;
            if (work->scale < 1.4f)
                work->scale += (1.5f - work->scale) / 2.6f;
            else
                work->scale *= 1.035f;
            if (work->alpha == 0)
            {
                work->angle += work->angularVelocity;
                continue;
            }
            work->velocityX *= 0.993f;
            if (work->velocityY < 0.1f)
                work->velocityY += 0.144f;
            else if (work->velocityY < 1.0f)
                work->velocityY *= 1.08f;
            else
                work->velocityY *= 1.015f;
            work->position.x += work->velocityX;
            work->position.y += work->velocityY;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if (work->duration == 0)
            {
                fn_800C6194(work, i, work->type);
                continue;
            }
            work->duration--;
            if (work->duration < 16)
                work->alpha = work->duration * 16;
            if (work->scale < 1.4f)
                work->scale += (1.5f - work->scale) / 8.0f;
            else
                work->scale *= 1.03f;
            updateSpark(work, 30);
            break;
        case 17:
        case 18:
            if (work->type == 18 && remaining <= 24 && work->duration == 0)
                continue;
            if (work->duration == 0)
            {
                fn_800C6194(work, 0, work->type);
                continue;
            }
            work->duration--;
            if (work->duration < 32)
                work->alpha = work->duration * 8;
            if (work->scale < 1.4f)
                work->scale += (1.5f - work->scale) / 8.0f;
            else
                work->scale *= 1.03f;
            updateSpark(work, 60);
            break;
        }
        work->angle += work->angularVelocity;
    }

    work = (EffGonbabaBreath *) entry->userWork;
    if (work->type == 8)
    {
        if (work->duration < 24)
        {
            s32 finished = 1;
            work++;
            for (s32 i = 1; i < entry->count; i++, work++)
            {
                if (work->duration == 0)
                    finished++;
            }
            if (finished == entry->count)
            {
                effDelete(entry);
                return;
            }
        }
        dispEntry(CAM_ID_3D, 7, dispCalcZ(&pos), fn_800C7074, entry);
    }
    else
        dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800C7074, entry);
}
// NOT_DECOMPILED fn_800C7074

void fn_800C77C4(EffEntry * effect, s32 index)
{
    EffGonbabaBreath * work = (EffGonbabaBreath *) effect->userWork;
    if (work->type != 8)
        return;
    if (index <= 0)
        return;

    for (s32 i = 0; i < effect->count; i++, work++)
    {
        if (i == index)
            work->alpha = 0;
    }
}

#define ROUND_DIRECTION(x) ((s32) (1000.0f * (x) + ((x) >= 0.0f ? 0.5f : -0.5f)) / 1000.0f)

void fn_800C780C(EffEntry * effect, Vec3 * direction)
{
    EffGonbabaBreath * work = (EffGonbabaBreath *) effect->userWork;
    Mtx34 rotation;
    f32 sine, cosine;
    sincosf(ROUND_DIRECTION(270.0f - work->direction + camGetPtr(CAM_ID_3D)->targetAngle),
            &sine, &cosine);
    *direction = (Vec3) {sine, 0.0f, cosine};
    PSMTXRotRad(DEG_TO_RAD(work->rotationZ), rotation, 'z');
    PSMTXMultVec(rotation, direction, direction);
}

void fn_800C7940(EffEntry * effect, Mtx34 mtx)
{
    EffGonbabaBreath * work = (EffGonbabaBreath *) effect->userWork;
    Mtx34 trans, rotY, scale, rotZ;
    PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
    f32 angle = work->direction + (-camGetPtr(CAM_ID_3D)->targetAngle);
    PSMTXRotRad(DEG_TO_RAD(angle), rotY, 'y');
    PSMTXRotRad(DEG_TO_RAD(work->rotationZ), rotZ, 'z');
    PSMTXConcat(rotZ, rotY, rotY);
    if (work->direction > 90.0f && work->direction < 270.0f)
        PSMTXScale(scale, work->scale, work->scale, -work->scale);
    else
        PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(trans, rotY, trans);
    PSMTXConcat(trans, scale, mtx);
}

f32 fn_800C7A44(EffEntry * effect, s32 index, Mtx34 base, Mtx34 mtx)
{
    EffGonbabaBreath * work = (EffGonbabaBreath *) effect->userWork;
    // US0 uses the original field name in the assertion text.
    if ((0 < index && index < effect->count) == false)
        __assert("eff_gonbaba_breath.c", 801, "0 < index && index < efp->n");
    EffGonbabaBreath * particle = &work[index];
    f32 radius = 7.0f * particle->scale;
    Mtx34 trans, scale;
    PSMTXTrans(trans, particle->position.x, particle->position.y, particle->position.z);
    PSMTXScale(scale, radius, radius, radius);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(base, trans, mtx);
    return radius * work->scale;
}

}
