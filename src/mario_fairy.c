/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/memory.h>
#include <spm/seqdrv.h>

extern "C" {

bool fn_801303D4(void * data, bool deletionHint);
s32 fn_801303DC(void * data, s32 command);
s32 fn_801303FC(void * data, s32 command);

static MarioFairy * searchFairy;
static s32 searchId;

// US0 walks from firstFairy through prev. The removed slot retains its prev link.
static inline void removeFairy(MarioWork * mp, MarioFairy * fairy, MarioFairy * previous)
{
    if (fairy->data != NULL)
    {
        if (fairy->flags & 2)
            __memFree(HEAP_MAIN, fairy->data);
        else
            __memFree(HEAP_MAP, fairy->data);
        fairy->data = NULL;
    }
    fairy->flags &= ~1;
    if (fairy == mp->lastFairy)
        mp->lastFairy = previous;
    if (previous != NULL)
    {
        previous->prev = fairy->prev;
        fairy->next = previous;
    }
    else
    {
        mp->firstFairy = fairy->prev;
        fairy->next = NULL;
    }
}

void fn_8012FFD4()
{
    MarioWork * mp = marioGetPtr();
    for (s32 i = 0; i < MARIO_FAIRY_MAX; i++)
        mp->fairy[i].slotId = (u8) i;
}

void fn_80130044()
{
    MarioWork * mp = marioGetPtr();
    for (s32 i = 0; i < MARIO_FAIRY_MAX; i++)
        mp->fairy[i].slotId = (u8) i;
}

void fn_801300B4()
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->firstFairy;
    MarioFairy * previous = NULL;
    if (seqGetSeq() != SEQ_GAME)
        return;

    while (fairy != NULL)
    {
        bool hint;
        if (fairy->flags & 0x8000)
        {
            fairy->flags &= ~0x8000;
            hint = true;
        }
        else
            hint = false;
        if (fairy->flagDeleteFunc(fairy->data, hint))
        {
            removeFairy(mp, fairy, previous);
            fairy = fairy->prev;
        }
        else
        {
            previous = fairy;
            fairy = fairy->prev;
        }
    }

    mp = marioGetPtr();
    for (fairy = mp->firstFairy; fairy != NULL; fairy = fairy->prev)
        fairy->mainFunc(fairy->data, 5);
}

void fn_80130204(s32 command)
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->firstFairy;
    MarioFairy * previous = NULL;
    while (fairy != NULL)
    {
        if (fairy->deleteFunc(fairy->data, command))
        {
            removeFairy(mp, fairy, previous);
            fairy = fairy->prev;
        }
        else
        {
            previous = fairy;
            fairy = fairy->prev;
        }
    }
}

void fn_801302E8(s32 id, s32 command)
{
    MarioWork * mp = marioGetPtr();
    MarioFairy * fairy = mp->firstFairy;
    MarioFairy * previous = NULL;
    while (fairy != NULL)
    {
        if (fairy->id == id)
        {
            fairy->deleteFunc(fairy->data, command);
            removeFairy(mp, fairy, previous);
            fairy = fairy->prev;
        }
        else
        {
            previous = fairy;
            fairy = fairy->prev;
        }
    }
}

bool fn_801303D4(void * data, bool deletionHint)
{
    (void) data;
    (void) deletionHint;
    return false;
}

s32 fn_801303DC(void * data, s32 command)
{
    (void) data;
    if (command == 11)
        return true;
    return command == 3;
}

s32 fn_801303FC(void * data, s32 command)
{
    (void) data;
    (void) command;
    return 0;
}

void * fn_80130404(s32 id)
{
    MarioWork * mp = marioGetPtr();
    for (MarioFairy * fairy = mp->firstFairy; fairy != NULL; fairy = fairy->prev)
    {
        if (fairy->id == id)
            return fairy->data;
    }
    return NULL;
}

s32 fn_8013045C(s32 id)
{
    MarioWork * mp = marioGetPtr();
    s32 count = 0;
    for (MarioFairy * fairy = mp->firstFairy; fairy != NULL; fairy = fairy->prev)
    {
        if (fairy->id == id)
            count++;
    }
    return count;
}

// NOT_DECOMPILED fn_801304B0

s32 fn_801305D8(s32 id)
{
    MarioWork * mp = marioGetPtr();
    searchFairy = mp->firstFairy;
    searchId = id;
    for (MarioFairy * fairy = searchFairy; fairy != NULL; fairy = fairy->prev)
    {
        if (fairy->id == id)
        {
            searchFairy = fairy->prev;
            return fairy->slotId;
        }
    }
    searchFairy = NULL;
    return -1;
}

s32 fn_80130648()
{
    marioGetPtr();
    for (MarioFairy * fairy = searchFairy; fairy != NULL; fairy = fairy->prev)
    {
        if (fairy->id == searchId)
        {
            searchFairy = fairy->prev;
            return fairy->slotId;
        }
    }
    searchFairy = NULL;
    return -1;
}

// NOT_DECOMPILED fn_801306A8
// NOT_DECOMPILED fn_80130740
}
