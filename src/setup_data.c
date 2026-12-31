/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/item_data_ids.h>
#include <spm/itemdrv.h>
#include <spm/setup_data.h>

extern "C" {

void fn_80029564(s32 count, SetupItem * items);

SetupItemTemplate setupItemTemplates[1] = {
    {0, ITEM_ID_WORLD_COIN},
};

static inline SetupItemTemplate * findItemTemplate(s32 type)
{
    for (s32 i = 0; i < (s32) (sizeof(setupItemTemplates) / sizeof(setupItemTemplates[0])); i++)
    {
        if (setupItemTemplates[i].id == type)
            return &setupItemTemplates[i];
    }
    return NULL;
}

void fn_80029564(s32 count, SetupItem * items)
{
    for (s32 i = 0; i < count; i++, items++)
    {
        if ((items->flags & 1) && (items->flags & 0x10))
        {
            SetupItemTemplate * itemTemplate = findItemTemplate(items->type);
            if (itemTemplate != NULL)
                itemEntry(NULL, itemTemplate->itemTeplateId, 0, items->pos.x, items->pos.y,
                          items->pos.z, NULL, 0);
        }
    }
}

// NOT_DECOMPILED fn_80029614

}
