/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/spmario.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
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
        strcpy(entry->names[0], ent->name);
        if (hitNameToPtr(ent->name) != NULL)
            hitNameToPtr(ent->name);
    }

    if (ent->name2 != NULL)
    {
        if (strlen(ent->name2) >= 64)
            __assert2(__FILE__, 108, "strlen(ent->name2) < 64", "名前長すぎ\n");
        strcpy(entry->names[1], ent->name2);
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
            if (strlen(entry->names[0]) != 0)
                hitObjAttrOn(false, entry->names[0], 0x8000000);
            if (strlen(entry->names[1]) != 0)
                hitObjAttrOn(false, entry->names[1], 0x8000000);
            break;
        case CASE_SPACE_SWIM_TO:
            if (strlen(entry->names[0]) != 0)
            {
                hitObjAttrOn(false, entry->names[0], 0x80);
                if (hitGetAttr(hitNameToPtr(entry->names[0])) & 0x40000000)
                    hitObjAttrOn(false, entry->names[0], 1);
            }
            if (strlen(entry->names[1]) != 0)
            {
                hitObjAttrOn(false, entry->names[1], 0x80);
                if (hitGetAttr(hitNameToPtr(entry->names[1])) & 0x40000000)
                    hitObjAttrOn(false, entry->names[1], 1);
            }
            break;
    }
    return i;
}

void caseDelete(s32 id)
{
    CaseEntry * check;
    s32 i;
    CaseEntry * entry = &wp->entries[id];
    if (!(entry->flags & CASE_FLAG_IN_USE))
        return;
    entry->flags &= ~CASE_FLAG_IN_USE;

    if (strlen(entry->names[0]) != 0)
    {
        CaseWork * cases = wp;
        check = cases->entries;
        for (i = 0; i < cases->n; i++, check++)
        {
            if (!(check->flags & CASE_FLAG_IN_USE) || entry == check)
                continue;
            if (strcmp(entry->names[0], check->names[0]) == 0 ||
                strcmp(entry->names[0], check->names[1]) == 0)
                break;
        }
        if (i >= wp->n)
            hitObjAttrOff(false, entry->names[0], 0x8000000);
    }

    if (strlen(entry->names[1]) != 0)
    {
        s32 j;
        CaseEntry * other;
        CaseWork * cases = wp;
        other = cases->entries;
        for (j = 0; j < cases->n; j++, other++)
        {
            if (!(other->flags & CASE_FLAG_IN_USE) || entry == other)
                continue;
            if (strcmp(entry->names[1], other->names[1]) == 0 ||
                strcmp(entry->names[1], other->names[0]) == 0)
                break;
        }
        if (j >= wp->n)
            hitObjAttrOff(false, entry->names[1], 0x8000000);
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

s32 fn_80116D88();
NPCEntry * fn_801C2B38(Unk arg);
bool fn_8016FBD4();
bool fn_8005873C();
void fn_800594C4();

// Select the up button for the current gravity and control orientation.
static inline s32 getUpButton()
{
    if (!(marioGetPtr()->statusFlags & 0x10))
    {
        switch (marioGetGravity())
        {
            case MARIO_GRAVITY_DOWN:
                return 2;
            case MARIO_GRAVITY_UP:
                return 1;
            case MARIO_GRAVITY_LEFT:
                return 4;
            case MARIO_GRAVITY_RIGHT:
            default:
                return 8;
        }
    }
    else
    {
        switch (marioGetGravity())
        {
            case MARIO_GRAVITY_DOWN:
                return 1;
            case MARIO_GRAVITY_UP:
                return 2;
            case MARIO_GRAVITY_LEFT:
                return 8;
            case MARIO_GRAVITY_RIGHT:
            default:
                return 4;
        }
    }
}

// Test the named object and its descendants, excluding the root's siblings.
static inline bool isHitBelowName(const char * name, HitObj * hit)
{
    if (name == NULL)
        return false;
    HitObj * root = hitNameToPtr(name);
    if (root == NULL || hit == NULL)
        return false;
    if (root->joint != NULL && hit->joint != NULL &&
        strcmp(root->joint->name, hit->joint->name) == 0)
        return true;
    if (root->child != NULL)
        return fn_80059150(root->child, hit);
    return false;
}

// Checks the condition of every case, then starts the scripts of those that were met.
void fn_800594C4()
{
    CaseEntry * entry;
    s32 i, j, k;
    MarioWork * mp = marioGetPtr();
    u16 buttons = mp->buttonsDelayed;
    s32 vertical = mp->pseudoJoystickY; // Positive is down
    HitObj * push = mp->hitObjPush;

    if (spmarioGetSystemLevel() != 0)
        return;
    if (gp->unknown_0xe0 != 0)
        return;

    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_SLIT)
    {
        buttons = 0;
        push = NULL;
        if (vertical > 0)
            vertical = 0;
    }
    if (fn_80116D88())
    {
        buttons = 0;
        push = NULL;
        vertical = 0;
    }
    if (fn_801C2B38(0) != NULL)
    {
        buttons = 0;
        push = NULL;
        vertical = 0;
    }
    if (mp->flags & 0x40000000)
    {
        buttons = 0;
        push = NULL;
        vertical = 0;
    }
    if (mp->ridePart != NULL)
        return;
    if (fn_8005873C())
        return;

    Vec3 down;
    marioGetGravUnitDown(&down);

    entry = wp->entries;
    for (i = 0; i < wp->n; i++, entry++)
    {
        if (!(entry->flags & CASE_FLAG_IN_USE))
            continue;

        for (j = 0; j < 2; j++)
        {
            char * name = entry->names[j];
            if ((entry->flags & CASE_FLAG_RUN) || (entry->flags & CASE_FLAG_DISABLED))
                continue;
            if ((marioKeyOffChk() || marioCtrlOffChk()) && entry->type != CASE_FLIP_2D &&
                entry->type != CASE_FLIP_3D)
                continue;
            if (strlen(name) == 0 && entry->type != CASE_FLIP_2D && entry->type != CASE_FLIP_3D)
                continue;
            if ((mp->flags & 0x40000000) && entry->type == CASE_HOLD_SIDE)
                continue;

            // Only some cases work while something is caught.
            if (mp->caught.npc != NULL && entry->type != CASE_STAND_ON &&
                entry->type != CASE_RUN_UNTIL_STAND_ON && entry->type != CASE_FLIP_2D &&
                entry->type != CASE_FLIP_3D && entry->type != CASE_SPACE_SHOOT_64 &&
                entry->type != CASE_SPACE_SHOOT_256 && entry->type != CASE_SPACE_HIT &&
                entry->type != CASE_SPACE_SWIM_TO)
                continue;

            if ((entry->flags & 0x40) && !(mp->miscFlags & 0x4000))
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

            switch (entry->type)
            {
                case CASE_STAND_ON:
                    for (k = 0; k < mp->numHitObjRideArray; k++)
                    {
                        HitObj * hit = mp->hitObjRideArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_RUN_UNTIL_STAND_ON:
                    for (k = 0; k < mp->numHitObjRideArray; k++)
                    {
                        HitObj * hit = mp->hitObjRideArray[k];
                        if (hit != NULL)
                        {
                            bool is3d = camCheck3d(CAM_ID_3D);
                            if (strcmp(hitGetName(hit), entry->names[is3d]) == 0)
                                break;
                        }
                    }
                    if (k >= mp->numHitObjRideArray)
                        entry->flags |= CASE_FLAG_RUN;
                    break;

                case CASE_TALK:
                    for (k = 0; k < mp->numHitObjRideArray; k++)
                    {
                        HitObj * hit = mp->hitObjRideArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0 &&
                            (buttons & getUpButton()) && !(buttons & ~getUpButton()))
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_DOWN:
                    for (k = 0; k < mp->numHitObjRideArray; k++)
                    {
                        HitObj * hit = mp->hitObjRideArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                        {
                            if (down.y < 0.0f)
                            {
                                if (vertical > 60)
                                    entry->flags |= CASE_FLAG_RUN;
                            }
                            else
                            {
                                if (vertical < -60)
                                    entry->flags |= CASE_FLAG_RUN;
                            }
                        }
                    }
                    break;

                case CASE_STAND_BY:
                    if (mp->hitObjBalloon != NULL &&
                        strcmp(hitGetName(mp->hitObjBalloon), name) == 0)
                        entry->flags |= CASE_FLAG_RUN;
                    break;

                case CASE_UP:
                    if (!camCheck3d(mp->camId))
                    {
                        if (buttons & getUpButton())
                        {
                            if (mp->hitObjBalloon != NULL &&
                                strcmp(hitGetName(mp->hitObjBalloon), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                            if (mp->hitObjWallBack2D != NULL &&
                                strcmp(hitGetName(mp->hitObjWallBack2D), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                            if (mp->hitObjWallFront2D != NULL &&
                                strcmp(hitGetName(mp->hitObjWallFront2D), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                        }
                    }
                    else if (push != NULL && strcmp(hitGetName(push), name) == 0)
                    {
                        entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_HIT_BOTTOM:
                    for (k = 0; k < mp->numHitObjHeadArray; k++)
                    {
                        HitObj * hit = mp->hitObjHeadArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_HIT_BOTTOM_HOLD_UP:
                    for (k = 0; k < mp->numHitObjHeadArray; k++)
                    {
                        HitObj * hit = mp->hitObjHeadArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                        {
                            if (down.y < 0.0f)
                            {
                                if (vertical < -60)
                                    entry->flags |= CASE_FLAG_RUN;
                            }
                            else
                            {
                                if (vertical > 60)
                                    entry->flags |= CASE_FLAG_RUN;
                            }
                        }
                    }
                    break;

                case CASE_CUDGE_WALL:
                    for (k = 0; k < mp->numHitObjHammerWallArray; k++)
                    {
                        HitObj * hit = mp->hitObjHammerWallArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_CUDGE_FLOOR:
                    if (mp->hitObjHammeredFloor != NULL &&
                        strcmp(hitGetName(mp->hitObjHammeredFloor), name) == 0)
                        entry->flags |= CASE_FLAG_RUN;
                    break;

                case CASE_HOLD_SIDE:
                    if (push != NULL && strcmp(hitGetName(push), name) == 0)
                        entry->flags |= CASE_FLAG_RUN;
                    break;

                case CASE_BOOMER:
                    for (k = 0; k < mp->numHitObjs_0xc44; k++)
                    {
                        HitObj * hit = mp->hitObjs_0xc44[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_FIRE:
                    if (mp->hitObjs2[1] != NULL && strcmp(hitGetName(mp->hitObjs2[1]), name) == 0)
                        entry->flags |= CASE_FLAG_RUN;
                    break;

                case CASE_THUDLEY:
                    for (k = 0; k < mp->numHitObjRideArray; k++)
                    {
                        HitObj * hit = mp->hitObjRideArray[k];
                        if (hit != NULL && strcmp(hitGetName(hit), name) == 0 && fn_8016FBD4())
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;

                case CASE_SPACE_SWIM_TO:
                    if (mp->hitObjInteract != NULL &&
                        strcmp(hitGetName(mp->hitObjInteract), name) == 0)
                        entry->flags |= CASE_FLAG_RUN;
                    if (!(entry->flags & CASE_FLAG_RUN))
                    {
                        for (k = 0; k < mp->numHitObjRideArray; k++)
                        {
                            HitObj * hit = mp->hitObjRideArray[k];
                            if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                        }
                    }
                    if (!(entry->flags & CASE_FLAG_RUN))
                    {
                        for (k = 0; k < mp->numHitObjHeadArray; k++)
                        {
                            HitObj * hit = mp->hitObjHeadArray[k];
                            if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                        }
                    }

                    // US0 assumes a valid collision name for this 2D radius test.
                    if (!(entry->flags & CASE_FLAG_RUN) && !camCheck3d(CAM_ID_3D) &&
                        !(hitNameToPtr(entry->names[j])->flags &
                          (HITOBJ_FLAG_DELETED | HITOBJ_FLAG_DISABLE)))
                    {
                        Vec3 pos, min, max;
                        hitObjGetPos(entry->names[j], &pos);
                        func_80070790(entry->names[j], &min, &max);
                        f32 radius = distABf(pos.x, pos.y, max.x, max.y);
                        if (radius > distABf(pos.x, pos.y, mp->position.x,
                                             marioGetHeight() / 2.0f + mp->position.y))
                            entry->flags |= CASE_FLAG_RUN;
                        if (!fn_80146528())
                            entry->flags &= ~CASE_FLAG_RUN;
                        if (strcmp(gp->mapName, "sp1_06") == 0)
                        {
                            if (strcmp("A2D_h_BH_3", name) == 0)
                            {
                                if (!(mp->flags & 0x2000000))
                                    entry->flags &= ~CASE_FLAG_RUN;
                            }
                            else
                            {
                                if (mp->flags & 0x2000000)
                                    entry->flags &= ~CASE_FLAG_RUN;
                            }
                        }
                    }
                    break;

                case CASE_SPACE_HIT:
                    if (mp->hitObjInteract != NULL &&
                        strcmp(hitGetName(mp->hitObjInteract), name) == 0)
                        entry->flags |= CASE_FLAG_RUN;
                    if (!(entry->flags & CASE_FLAG_RUN))
                    {
                        for (k = 0; k < mp->numHitObjRideArray; k++)
                        {
                            HitObj * hit = mp->hitObjRideArray[k];
                            if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                        }
                    }
                    if (!(entry->flags & CASE_FLAG_RUN))
                    {
                        for (k = 0; k < mp->numHitObjHeadArray; k++)
                        {
                            HitObj * hit = mp->hitObjHeadArray[k];
                            if (hit != NULL && strcmp(hitGetName(hit), name) == 0)
                                entry->flags |= CASE_FLAG_RUN;
                        }
                    }
                    break;

                case CASE_SPACE_SHOOT_64:
                case CASE_SPACE_SHOOT_256:
                {
                    HitObj * hit = hitNameToPtr(entry->names[j]);
                    HitObj * otherHit = hitNameToPtr(entry->names[1 - j]);
                    s32 shots = 0;
                    if (hit != NULL)
                        shots += (s16) hit->unknown_0xe0;
                    if (otherHit != NULL)
                        shots += (s16) otherHit->unknown_0xe0;
                    if (entry->type == CASE_SPACE_SHOOT_64)
                    {
                        if (shots >= 64)
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    else
                    {
                        if (shots >= 256)
                            entry->flags |= CASE_FLAG_RUN;
                    }
                    break;
                }

                case CASE_MEGA_STAR:
                    if (mp->flags & 0x40000000)
                    {
                        for (k = 0; k < mp->numHitObjInteractArray; k++)
                        {
                            HitObj * hit = mp->hitObjInteractArray[k];
                            if (isHitBelowName(entry->names[j], hit))
                            {
                                entry->flags |= CASE_FLAG_RUN;
                                break;
                            }
                        }
                        if (!(entry->flags & CASE_FLAG_RUN))
                        {
                            for (k = 0; k < mp->numHitObjRideArray; k++)
                            {
                                HitObj * hit = mp->hitObjRideArray[k];
                                if (isHitBelowName(entry->names[j], hit))
                                {
                                    entry->flags |= CASE_FLAG_RUN;
                                    break;
                                }
                            }
                        }
                    }
                    break;

                case CASE_FLIP_2D:
                    if (!camCheck3d(mp->camId) && wp->unknown_0x8)
                    {
                        entry->flags |= CASE_FLAG_RUN;
                        wp->unknown_0x8 = 0;
                    }
                    break;

                case CASE_FLIP_3D:
                    if (camCheck3d(mp->camId) && !wp->unknown_0x8)
                    {
                        entry->flags |= CASE_FLAG_RUN;
                        wp->unknown_0x8 = 1;
                    }
                    break;
            }
        }
    }

    entry = wp->entries;
    for (i = 0; i < wp->n; i++, entry++)
    {
        if ((entry->flags & CASE_FLAG_IN_USE) && (entry->flags & CASE_FLAG_RUN))
        {
            if (!evtCheckID(entry->evtId))
                entry->evtId = 0;
            if (entry->evtId == 0)
            {
                EvtEntry * evt = evtEntry(entry->script, (u32) entry->scriptPriority, 32);
                evt->casedrvId = entry->id;
                entry->evtId = evt->id;
                memcpy(evt->lw, entry->lw, sizeof(evt->lw));
            }
            entry->flags &= ~CASE_FLAG_RUN;
        }
    }
}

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

        if (strcmp(hitGetName(hitObj), entry->names[0]) == 0 ||
            strcmp(hitGetName(hitObj), entry->names[1]) == 0)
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

        if (strcmp(hitGetName(hitObj), entry->names[0]) == 0 ||
            strcmp(hitGetName(hitObj), entry->names[1]) == 0)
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
