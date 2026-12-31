/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <evt_cmd.h>
#include <spm/item_data_ids.h>
#include <spm/itemdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/parse.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/string.h>
#include <wii/cx.h>

extern "C" {

#define TREASUREMAP_MAX 72

typedef struct
{
    char name[8];
    Vec3 camAt;
    Vec3 camPt;
    Vec3 pos;
    s32 itemId;
} TreasureMapEntry;
SIZE_ASSERT(TreasureMapEntry, 0x30)

typedef struct
{
    TreasureMapEntry * entries;
    s32 num;
    u32 appeared[3];
    u8 unknown_0x14[4];
} TreasureMapWork;
SIZE_ASSERT(TreasureMapWork, 0x18)

static TreasureMapWork work;
static TreasureMapWork * wp = &work;
extern const u8 lbl_803677D0[];
EffEntry * fn_800BD574(s32 type, f32 x, f32 y, f32 z);
void fn_8019B030();
void fn_8019B3B0();
s32 fn_8019B198(EvtEntry * script, bool isFirstCall);
void fn_8019B4B8(s32 index, Vec3 * camAt, Vec3 * camPt, Vec3 * pos);

void fn_8019B030()
{
    wp->num = 0;
    wp->entries = (TreasureMapEntry *) __memAlloc(HEAP_MAIN,
                                                 TREASUREMAP_MAX * sizeof(TreasureMapEntry));
    TreasureMapEntry * entry = wp->entries;
    CXParsedHeader header = CXGetCompressionHeader(lbl_803677D0);
    char * text = (char *) __memAlloc(HEAP_MAIN, header.decompSize);
    CXUncompressLZ(lbl_803677D0, text);
    parseInit(text, header.decompSize);
    while (parsePush("<Tizu>"))
    {
        char itemName[64];
        parseTagGet1("<name>", PARSE_VALUE_TYPE_STRING, entry->name);
        parseTagGet1("<camAt>", PARSE_VALUE_TYPE_VEC3, &entry->camAt);
        parseTagGet1("<camPt>", PARSE_VALUE_TYPE_VEC3, &entry->camPt);
        parseTagGet1("<pos>", PARSE_VALUE_TYPE_VEC3, &entry->pos);
        parseTagGet1("<item>", PARSE_VALUE_TYPE_STRING, itemName);
        entry->itemId = itemTypeNameToId(itemName);
        parsePopNext();
        wp->num++;
        entry++;
        SPM_ASSERT_(66, wp->num < TREASUREMAP_MAX, "地図データが溢れました");
    }
    parsePop();
    __memFree(HEAP_MAIN, text);
}

s32 fn_8019B198(EvtEntry * script, bool isFirstCall)
{
    // US0 reads these values even though the spawn position comes from the map.
    marioGetPtr();
    evtGetFloat(script, LW(0));
    evtGetFloat(script, LW(1));
    s32 itemId = script->lw[3] >> 8;
    s32 index = script->lw[3] & 0xff;
    s32 word = index / 32;
    s32 bit = index % 32;
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        script->tempS[1] = 0;
    }
    if (!pouchCheckHaveItem(ITEM_ID_MAP_NO01 + index))
        return EVT_RET_CONTINUE;

    TreasureMapEntry * entry = &wp->entries[index];
    f32 x = entry->pos.x;
    f32 y = entry->pos.y;
    f32 z = entry->pos.z;
    if (strcmp(gp->mapName, "mac_03") == 0)
        z = 60.0f;

    switch (script->tempS[0])
    {
        case 0:
            if (!(wp->appeared[word] & (1u << bit)))
                fn_800BD574(0, x, y, z);
            script->tempS[0]++;
            break;

        case 1:
            if (++script->tempS[1] >= 30)
            {
                if (!(wp->appeared[word] & (1u << bit)))
                {
                    wp->appeared[word] |= 1u << bit;
                    Vec3 pos = {x, y, z};
                    spsndSFXOn_3D("SFX_I_MAP_APPEAR1", &pos);
                    ItemEntry * item = itemEntry(NULL, itemId, 1, x, y, z, NULL, GSWF(190 + index));
                    if (item != NULL)
                        item->flags &= ~ITEM_FLAG_PERISHABLE;
                }
                return EVT_RET_CONTINUE;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

EVT_BEGIN(lbl_803EA760)
    USER_FUNC(fn_8019B198)
    RETURN()
EVT_END()

// Registers the treasures of the current map that have not been collected yet.
void fn_8019B3B0()
{
    s32 i, j;
    TreasureMapEntry * entry;
    MarioWork * mp = marioGetPtr();
    memset(wp->appeared, 0, sizeof(wp->appeared));
    entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (strcmp(entry->name, gp->mapName) == 0 && evtGetValue(NULL, GSWF(190 + i)) == 0)
        {
            for (j = 0; j < MARIO_REVERSEEVT_MAX; j++)
            {
                if (mp->reverseEvts[j].script == NULL)
                {
                    mp->reverseEvts[j].position = entry->pos;
                    mp->reverseEvts[j].script = lbl_803EA760;
                    mp->reverseEvts[j].param = (entry->itemId << 8) | i;
                    break;
                }
            }
        }
    }
}

void fn_8019B4B8(s32 index, Vec3 * camAt, Vec3 * camPt, Vec3 * pos)
{
    *camAt = wp->entries[index].camAt;
    *camPt = wp->entries[index].camPt;
    *pos = wp->entries[index].pos;
}

}
