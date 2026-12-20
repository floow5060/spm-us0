/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/casedrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

static CaseWork work;
static CaseWork * wp = &work;

void caseInit()
{
    wp->n = 128;
    wp->entries = (CaseEntry *) __memAlloc(HEAP_MAIN, sizeof(CaseEntry) * wp->n);
    wp->unknown_0x8 = 0;
}

void caseReInit()
{
    CaseEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->n; i++, entry++)
        entry->flags &= ~CASE_FLAG_IN_USE;
    wp->unknown_0x8 = 0;
}

s32 caseEntry(CaseEntDef * ent)
{
    CaseWork * cases = wp;
    CaseEntry * entry = cases->entries;
    s32 i;
    for (i = 0; i < cases->n; i++, entry++)
    {
        if (!(entry->flags & CASE_FLAG_IN_USE))
            break;
    }
    if (i >= wp->n)
        __assert2(__FILE__, 79, "i < wp->n", "casedrv:Entry Over\n");

    memset(entry, 0, sizeof(*entry));
    entry->id = i;
    entry->flags = 0;
    entry->type = ent->flags & ~0xc700;
    if (ent->flags & 0x8000)
        entry->flags |= 2;
    if (ent->flags & 0x4000)
        entry->flags |= 0x40;
    if (ent->flags & 0x100)
        entry->flags |= 0x100;
    if (ent->flags & 0x200)
        entry->flags |= 0x200;
    if (ent->flags & 0x400)
        entry->flags |= 0x400;
    entry->flags |= CASE_FLAG_IN_USE;

    // US0 repeats each successful lookup and discards the second result.
    if (ent->name != NULL)
    {
        if (strlen(ent->name) >= 64)
            __assert2(__FILE__, 99, "strlen(ent->name) < 64", "名前長すぎ\n");
        strcpy(entry->name, ent->name);
        if (hitNameToPtr(ent->name) != NULL)
            hitNameToPtr(ent->name);
    }

    if (ent->name2 != NULL)
    {
        if (strlen(ent->name2) >= 64)
            __assert2(__FILE__, 108, "strlen(ent->name2) < 64", "名前長すぎ\n");
        strcpy(entry->name2, ent->name2);
        if (hitNameToPtr(ent->name2) != NULL)
            hitNameToPtr(ent->name2);
    }

    entry->def_0xc = ent->unknown_0xc;
    entry->script = ent->script;
    entry->scriptPriority = ent->scriptPriority;
    entry->evtId = 0;
    memcpy(entry->lw, ent->lw, sizeof(entry->lw));

    switch (entry->type)
    {
        case CASE_TALK:
        case CASE_UP:
            if (strlen(entry->name) != 0)
                hitObjAttrOn(false, entry->name, 0x8000000);
            if (strlen(entry->name2) != 0)
                hitObjAttrOn(false, entry->name2, 0x8000000);
            break;
        case CASE_SPACE_SWIM_TO:
            if (strlen(entry->name) != 0)
            {
                hitObjAttrOn(false, entry->name, 0x80);
                if (hitGetAttr(hitNameToPtr(entry->name)) & 0x40000000)
                    hitObjAttrOn(false, entry->name, 1);
            }
            if (strlen(entry->name2) != 0)
            {
                hitObjAttrOn(false, entry->name2, 0x80);
                if (hitGetAttr(hitNameToPtr(entry->name2)) & 0x40000000)
                    hitObjAttrOn(false, entry->name2, 1);
            }
            break;
    }
    return i;
}

void caseDelete(s32 id)
{
    CaseEntry * entry = &wp->entries[id];
    if (!(entry->flags & CASE_FLAG_IN_USE))
        return;
    entry->flags &= ~CASE_FLAG_IN_USE;

    if (strlen(entry->name) != 0)
    {
        CaseWork * cases = wp;
        CaseEntry * check = cases->entries;
        s32 i;
        for (i = 0; i < cases->n; i++, check++)
        {
            if (!(check->flags & CASE_FLAG_IN_USE) || entry == check)
                continue;
            if (strcmp(entry->name, check->name) == 0 ||
                strcmp(entry->name, check->name2) == 0)
                break;
        }
        if (i >= wp->n)
            hitObjAttrOff(false, entry->name, 0x8000000);
    }

    if (strlen(entry->name2) != 0)
    {
        CaseWork * cases = wp;
        CaseEntry * check = cases->entries;
        s32 i;
        for (i = 0; i < cases->n; i++, check++)
        {
            if (!(check->flags & CASE_FLAG_IN_USE) || entry == check)
                continue;
            if (strcmp(entry->name2, check->name2) == 0 ||
                strcmp(entry->name2, check->name) == 0)
                break;
        }
        if (i >= wp->n)
            hitObjAttrOff(false, entry->name2, 0x8000000);
    }
}

bool fn_80059150(HitObj * hit, HitObj * target)
{
    if (hit == NULL || target == NULL)
        return false;
    if (hit->joint != NULL && target->joint != NULL &&
        strcmp(hit->joint->name, target->joint->name) == 0)
        return true;

    // The original follows the child exclusively when both links exist.
    if (hit->child != NULL)
        return fn_80059150(hit->child, target);
    if (hit->nextSibling != NULL)
        return fn_80059150(hit->nextSibling, target);
    return false;
}

// NOT_DECOMPILED fn_800594C4

CaseEntry * caseCheckHitObj(HitObj * hitObj)
{
    CaseEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->n; i++, entry++)
    {
        if (!(entry->flags & CASE_FLAG_IN_USE) || (entry->flags & CASE_FLAG_DISABLED))
            continue;

        switch (marioGetGravity())
        {
            case MARIO_GRAVITY_UP:
                if (!(entry->flags & 0x100))
                    continue;
                break;
            case MARIO_GRAVITY_LEFT:
                if (!(entry->flags & 0x200))
                    continue;
                break;
            case MARIO_GRAVITY_RIGHT:
                if (!(entry->flags & 0x400))
                    continue;
                break;
            default:
                if (entry->flags & 0x700)
                    continue;
                break;
        }

        if (strcmp(hitGetName(hitObj), entry->name) == 0 ||
            strcmp(hitGetName(hitObj), entry->name2) == 0)
            return entry;
    }
    return NULL;
}

CaseEntry * caseCheckHitObj2(HitObj * hitObj)
{
    CaseEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->n; i++, entry++)
    {
        if (!(entry->flags & CASE_FLAG_IN_USE) || (entry->flags & CASE_FLAG_DISABLED))
            continue;

        if (entry->type != CASE_STAND_ON && entry->type != CASE_TALK &&
            entry->type != CASE_DOWN && entry->type != CASE_THUDLEY)
            continue;

        if (strcmp(hitGetName(hitObj), entry->name) == 0 ||
            strcmp(hitGetName(hitObj), entry->name2) == 0)
            return entry;
    }
    return NULL;
}

CaseEntry * caseIdToPtr(s32 id)
{
    CaseEntry * entry = &wp->entries[id];
    if (entry->flags & CASE_FLAG_IN_USE)
        return entry;
    return NULL;
}

void fn_8005ACD4(s32 index)
{
    wp->entries[index].flags |= CASE_FLAG_DISABLED;
}

void fn_8005ACF0(s32 index)
{
    wp->entries[index].flags &= ~CASE_FLAG_DISABLED;
}

void fn_8005AD0C()
{
    CaseEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->n; i++, entry++)
    {
        if (entry->flags & CASE_FLAG_IN_USE)
            entry->flags |= CASE_FLAG_DISABLED;
    }
}

void fn_8005AD4C()
{
    CaseEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->n; i++, entry++)
    {
        if (entry->flags & CASE_FLAG_IN_USE)
            entry->flags &= ~CASE_FLAG_DISABLED;
    }
}

}
