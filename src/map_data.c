/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/map_data.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

// US0 stores a null sentinel after the MAP_ID_MAX map pointers.
extern MapData * lbl_803C3B98[MAP_ID_MAX + 1];

MapData * mapDataPtr(const char * mapName)
{
    MapData * map;
    MapData ** table;
    s32 i;
    s32 n = 0;
    while (lbl_803C3B98[n] != NULL)
        n++;
    SPM_ASSERT_(2948, n == MAP_ID_MAX, "テーブル確認")
    for (i = 0, table = lbl_803C3B98; i < MAP_ID_MAX; i++, table++)
    {
        map = *table;
        if (strcmp(map->name, mapName) == 0)
            return map;
    }
    return NULL;
}

EvtScriptCode * mapDataEvtPtr(const char * mapName)
{
    MapData * map = mapDataPtr(mapName);
    if (map != NULL)
        return map->initScript;
    return NULL;
}

}
