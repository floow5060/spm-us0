#pragma once

#include <common.h>
#include <spm/pausewin.h>

CPP_WRAPPER(spm::charpixlitemwin)

USING(spm::pausewin::PausewinEntry)

void charPixlItemWinInit();
void charPixlItemWinReInit();
void charPixlItemWinOpen(s32 index, bool move);
UNKNOWN_FUNCTION(func_80195e64)
bool charPixlItemWinIsClosed();
s32 charPixlItemWinGetNextWindow();
UNKNOWN_FUNCTION(func_80196004)
void initCharTab(PausewinEntry * entry);
UNKNOWN_FUNCTION(func_80196174)
UNKNOWN_FUNCTION(func_801969dc)
void dispCharTab(PausewinEntry * entry);
void deleteCharTab(PausewinEntry * entry);
void initPixlTab(PausewinEntry * entry);
UNKNOWN_FUNCTION(func_80196c8c)
UNKNOWN_FUNCTION(func_80197544)
void dispPixlTab(PausewinEntry * entry);
void deletePixlTab(PausewinEntry * entry);
void initItemTab(PausewinEntry * entry);
UNKNOWN_FUNCTION(func_801976e8)
UNKNOWN_FUNCTION(func_80198238)
void dispItemTab(PausewinEntry * entry);
void deleteItemTab(PausewinEntry * entry);
UNKNOWN_FUNCTION(func_80198290)
UNKNOWN_FUNCTION(func_80198294)
UNKNOWN_FUNCTION(func_801982b4)
UNKNOWN_FUNCTION(func_801982c4)
UNKNOWN_FUNCTION(func_801984f4)
UNKNOWN_FUNCTION(func_80198874)
typedef struct MenuTab MenuTab;
void dispTab(PausewinEntry * entry, MenuTab * tab, s32 index);

CPP_WRAPPER_END()
