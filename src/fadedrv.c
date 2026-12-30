/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/fadedrv.h>
#include <spm/imgdrv.h>
#include <msl/string.h>

extern "C" {

static FadeWork * wp;
void fn_80066440(f32 x, f32 y, f32 z);
bool fn_8006770C(s32 index);
void fn_80067724(s32 index);
void fn_800678C0();

// NOT_DECOMPILED fadeInit

// NOT_DECOMPILED fadeEntry

void fn_80066440(f32 x, f32 y, f32 z)
{
    FadeEntry * entry = &wp->entries[0];
    entry->fadeCenterPosition.x = x;
    entry->fadeCenterPosition.y = y;
    entry->fadeCenterPosition.z = z;
}

// NOT_DECOMPILED fn_80066454

// NOT_DECOMPILED fn_80066D34

// NOT_DECOMPILED fn_80067470

// NOT_DECOMPILED fadeIsFinish

bool fn_8006770C(s32 index)
{
    return (wp->entries[index].flags & 2) != 0;
}

void fn_80067724(s32 index)
{
    FadeEntry * entry = &wp->entries[index];
    if (entry->unkAnimposeId >= 0)
        animPoseRelease(entry->unkAnimposeId);
    if (entry->unkAnimPaperPoseId >= 0)
        animPaperPoseRelease(entry->unkAnimPaperPoseId);
    // The field named animPoseAnimName is passed as the release type in US0.
    if (entry->ip != NULL)
        fn_80077070((ImgEntry *) entry->ip, entry->animPoseAnimName);

    memset(entry, 0, sizeof(*entry));
    entry->unkAnimposeId = -1;
    entry->unkAnimPaperPoseId = -1;
    entry->fadeCenterPosition.x = 0.0f;
    entry->fadeCenterPosition.y = 0.0f;
    entry->fadeCenterPosition.z = 0.0f;
}

s32 fadeGetMapChangeInTransition()
{
    return wp->mapChangeInTransition;
}

s32 fadeGetMapChangeOutTransition()
{
    return wp->mapChangeOutTransition;
}

void fadeSetMapChangeTransition(s32 in, s32 out)
{
    wp->mapChangeInTransition = in;
    wp->mapChangeOutTransition = out;
}

s32 fadeGetFadeOutLength()
{
    return wp->fadeOutTime;
}

s32 fadeGetFadeInLength()
{
    return wp->fadeInTime;
}

void fadeSetTransitionLengths(s32 out, s32 in)
{
    wp->fadeOutTime = out;
    wp->fadeInTime = in;
}

// NOT_DECOMPILED fn_80067810

// NOT_DECOMPILED fn_800678B8

void fn_800678C0()
{
    FadeEntry * entry = wp->entries;
    for (s32 i = 0; i < 4; i++, entry++)
    {
        if ((entry->flags & 1) && (entry->flags & 4))
            fn_80067724(i);
    }
}

}
