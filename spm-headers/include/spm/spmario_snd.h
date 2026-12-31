#pragma once

#include <common.h>
#include <nw4r/snd.hpp>
#include <wii/mtx.h>

// TODO: C++

CPP_WRAPPER(spm::spmario_snd)

USING(nw4r::snd::Snd_BasicSound)
USING(wii::mtx::Vec3)

typedef struct Snd_SoundHandle {
    Snd_BasicSound * mSound;
} Snd_SoundHandle;
SIZE_ASSERT(Snd_SoundHandle, 0x4)

typedef struct {
    const char * name;
    short brsarIdx; /* file param 4 */
    u16 brsarIdx3d; /* file param 5 */
    u8 runtimeFlags; /* file param 1 */
    u8 volume; /* file param 2 */
    u8 pan; /* file param 3 */
    u8 reverb; /* file param 6 */
    u8 priority; /* file param 7 */
    u8 setupFlags; /* file param 11 */
    s16 delayMsec; /* file param 8 */
    s16 pitch; /* file param 9 */
    s16 audibleDistance; /* file param 10 */
} SfxEntry;
SIZE_ASSERT(SfxEntry, 0x14)

typedef struct {
    const char * name;
    short brsarIdx; /* file param 6 */
    u16 fileParam1; /* file param 1 */
    u8 volume; /* file param 2 */
    u8 pan; /* file param 3 */
    u8 flags; /* file param 4 */
    u8 otoyaId; /* file param 5 */
} BgmEntry;
SIZE_ASSERT(BgmEntry, 0xc)

typedef struct
{
/* 0x0 */ s16 state;
/* 0x2 */ s16 level; // 256 for each percent
/* 0x4 */ s16 target;
/* 0x6 */ s16 step; // per frame
} SoundFade;
SIZE_ASSERT(SoundFade, 0x8)

typedef struct {
    BgmEntry * bgmEntry;
#if defined(SPM_US0) && defined(__cplusplus)
    nw4r::snd::SoundHandle soundHandle;
#else
    Snd_SoundHandle soundHandle;
#endif
    u8 field2_0x8;
    u8 pan;
    u8 unknown_0xa[0xc - 0xa];
    u16 playbackRate; // in Hz, 22050 is normal speed
    u16 flags;
    SoundFade fade;
    SoundFade fade_0x18;
    SoundFade fade_0x20;
} BgmPlayer;
SIZE_ASSERT(BgmPlayer, 0x28)

typedef struct {
/* 0x00 */ u8 unknown_0x00[0xc];
/* 0x0C */ Vec3 listenerTarget;
/* 0x18 */ Vec3 listenerPos;
/* 0x24 */ f32 listenerAngle;
/* 0x28 */ u8 unknown_0x28[0x60 - 0x28];
/* 0x60 */ s16 bgmCount;
/* 0x62 */ u16 sfxCount;
/* 0x64 */ s16 envCount;
/* 0x66 */ u8 unknown_0x66[0x6c - 0x66];
/* 0x6C */ u16 flags;
/* 0x6E */ u8 unknown_0x6e;
/* 0x6F */ u8 sfxReverbMode;
} SpsndWork;
SIZE_ASSERT(SpsndWork, 0x70)

extern SpsndWork spsnd_work;

extern BgmEntry * spsbgmlist;
extern SfxEntry * spssfxlist;
extern BgmPlayer spsndBgmPlayers[3];

s32 sfxSearch(const char * key, SfxEntry * elem);
const char * wiiMarioSndDatReadStr();
s32 wiiMarioSndDatReadInt();
s32 sfxCompare(SfxEntry * p1, SfxEntry * p2);
void readWiiMarioSndDat();
s32 brsarLoadThreadFunc();
void wpadConnectCb(Unk p1, Unk p2);
void spsndInit();
void spsndMain();
void spsndExit();
UNKNOWN_FUNCTION(spsndPause)
UNKNOWN_FUNCTION(spsndUnpause)
UNKNOWN_FUNCTION(func_8023872c)
#ifdef SPM_US0
void spsndSetPosDirListener(Vec3 * pos, Vec3 * target, f32 angle);
#else
UNKNOWN_FUNCTION(spsndSetPosDirListener)
#endif
void spsndSetSFXReverbMode(s32 mode);
UNKNOWN_FUNCTION(func_80238804)
UNKNOWN_FUNCTION(func_80238868)
void spsndSetFlag(u16 flags);
void spsndClearFlag(u16 flags);
UNKNOWN_FUNCTION(spsndGetFlag)
UNKNOWN_FUNCTION(func_802388f4)
UNKNOWN_FUNCTION(func_80238b04)
UNKNOWN_FUNCTION(spsndSFXMain)
s32 __spsndSFXOn(const char * name, s8 volume, s8 pan, s32 delay, Vec3 * position, u32 param_6);
s32 spsndSFXOn(const char * name);
s32 spsndSFXOnVol(const char * name, s8 volume);
#ifdef SPM_US0
s32 spsndSFXOn_UnkEffect(const char * name, u32 param);
#else
UNKNOWN_FUNCTION(spsndSFXOn_UnkEffect)
#endif
u32 _spsndSFXOn(const char * name, Vec3 * position, u32 param_3);
s32 spsndSFXOn_3D(const char * name, Vec3 * position); // Thunks to _spsndSFXOn, technically void on its own
void spsndSFXOff(s32 player);
void func_8023b38c(u32 sound, s32 msec);
void spsndSetSfxPlayerPos(u32 player, Vec3 * position);
void spsndSFX_vol(s32 sound, s8 volume);
#ifdef SPM_US0
void spsndSFX_pit(s32 player, s16 pitch);
#else
UNKNOWN_FUNCTION(spsndSFX_pit)
#endif
#ifdef SPM_US0
void spsndSFX_delay(s32 player, s32 delay);
#else
UNKNOWN_FUNCTION(spsndSFX_delay)
#endif
void func_8023b680(s32 p1, u32 p2);
void func_8023b77c(u32 p1);
UNKNOWN_FUNCTION(func_8023b858)
UNKNOWN_FUNCTION(func_8023b974)
void spsndSFX_flagOn(u32 player, u32 flags);
UNKNOWN_FUNCTION(spsndSFX_flagOff)
BOOL spsndSFX_chkName(const char * name);
#ifdef SPM_US0
BOOL spsndSFX_chk(s32 player);
#else
UNKNOWN_FUNCTION(spsndSFX_chk)
#endif
#ifdef SPM_US0
s32 spsndSFX_getIdPlayingName(const char * name);
#else
UNKNOWN_FUNCTION(spsndSFX_getIdPlayingName)
#endif
#ifdef SPM_US0
SfxEntry * spsndGetSFXEntry(const char * name);
#else
UNKNOWN_FUNCTION(spsndGetSFXEntry)
#endif
UNKNOWN_FUNCTION(spsndBGMMain)
s32 spsndBGMOn_f_d(u32 flags, const char * name, s32 fadeMsec);
s32 spsndBGMOn(u32 flags, const char * name);
UNKNOWN_FUNCTION(spsndBGMOn_f_d_alt)
bool spsndBGMOff_f_d(s32 player, s32 fadeoutTime);
UNKNOWN_FUNCTION(spsndBGMOff)
bool spsndBGMOff_f_d_alt(s32 player, s32 fadeoutTime);
s32 spsndBGMFadeout(s32 player, s32 fadeMsec);
UNKNOWN_FUNCTION(func_8023cc90)
UNKNOWN_FUNCTION(func_8023cc98)
s32 spsndBGMFadein(s32 player, s32 fadeMsec);
UNKNOWN_FUNCTION(func_8023ce1c)
void func_8023ce20(s32 player, s32 param_2, s32 param_3);
UNKNOWN_FUNCTION(func_8023cf14)
void spsndBGMSetVol(s32 player, s32 volume, u32 fadeMsec);
UNKNOWN_FUNCTION(func_8023d0dc)
bool spsndCheckBgmPlaying(s32 player);
#ifdef SPM_US0
const char * spsndGetBgmName(s32 player);
#else
UNKNOWN_FUNCTION(spsndGetBgmName)
#endif
UNKNOWN_FUNCTION(func_8023d1f8)
UNKNOWN_FUNCTION(func_8023d218)
UNKNOWN_FUNCTION(func_8023d2b8)
UNKNOWN_FUNCTION(spsndENVMain)
UNKNOWN_FUNCTION(spsndENVOn_f_d)
UNKNOWN_FUNCTION(spsndENVOn)
bool func_8023db5c(s32 param_1, s32 param_2);
UNKNOWN_FUNCTION(func_8023dc88)
bool func_8023dc90(s32 param_1, s32 param_2);
UNKNOWN_FUNCTION(func_8023dc94)
UNKNOWN_FUNCTION(func_8023dda4)
UNKNOWN_FUNCTION(func_8023de90)
UNKNOWN_FUNCTION(func_8023dfa0)
UNKNOWN_FUNCTION(func_8023e08c)

CPP_WRAPPER_END()
