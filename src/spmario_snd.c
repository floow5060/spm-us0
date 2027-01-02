#include <common.h>
#include <msl/math.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>

// Partial NW4R interfaces adapted from doldecomp/forecast (CC0, see libs/forecast).
namespace nw4r {
namespace snd {

enum AuxBus
{
    AUX_A,
    AUX_B,
    AUX_C,
    AUX_BUS_NUM
};

typedef void (*RemoteSpeakerCallback)(s32 chan, s32 result);

class RemoteSpeaker
{
public:
    bool Setup(RemoteSpeakerCallback pCallback);
    void Shutdown(RemoteSpeakerCallback pCallback);
};

class SoundPlayer
{
public:
    void PauseAllSound(bool flag, int frames);
};

class SoundArchivePlayer
{
public:
    SoundPlayer& GetSoundPlayer(u32 idx);
    void Update();

    u32 GetSoundPlayerCount() const
    {
        return mSoundPlayerCount;
    }

    u8 unknown_0x0[0x70];
    u32 mSoundPlayerCount;
};
OFFSET_ASSERT(SoundArchivePlayer, mSoundPlayerCount, 0x70)

namespace detail {

class RemoteSpeakerManager
{
public:
    static RemoteSpeakerManager& GetInstance();

    RemoteSpeaker& GetRemoteSpeaker(int idx);
};

class AxManager
{
public:
    static AxManager& GetInstance();

    void PrepareReset();
    void ClearEffect(AuxBus bus, int frame);
};

} // namespace detail
} // namespace snd
} // namespace nw4r

extern "C" {

void fn_80235FF0();
void fn_80236AD4();
void fn_80239684();
void fn_8023ADF0();

extern nw4r::snd::SoundArchivePlayer lbl_804EFEB8;

#define WPAD_ERR_OK 0
#define WPAD_ERR_NO_CONTROLLER -1

struct EnvPlayer;

void fn_80305064();
void fn_80235C7C(s32 chan, s32 result);
void fn_80235FC8();
extern char lbl_804F0BF8[]; // last string read by fn_80235478
extern u8 * lbl_8056DA44; // read position in the sound list

const char * fn_80235478();
s32 fn_80235518();

s32 fn_80238B3C(const char * name, Vec3 * pos, s32 param);
s32 fn_8023B134(s32 player, const char * name, s32 fadeMsec);
void * bsearch(const void * key, const void * base, size_t count, size_t width,
               int (*compare)(const void *, const void *));
int fn_80235440(const void * key, const void * elem);
int fn_802355C4(const void * key, const void * elem);
void fn_80236130();
void fn_80236208();
void fn_8023626C(s32 fadeMsec);
u16 fn_802362E8();
void fn_80239084(s32 volume, s32 msec);
void fn_80239180(s32 msec);
void fn_8023925C(s32 sound, s32 volume, s32 msec);
void fn_80239378(s32 sound, s32 msec);
void fn_802394AC(u32 sound, u32 flags);
s32 fn_8023A348(u32 flags, const char * name, s32 fadeMsec);
bool fn_8023A4AC(s32 player);
s32 fn_8023A4B8(s32 player, s32 msec);
s32 fn_8023A694(s32 player);
s32 fn_8023A69C(s32 player, s32 fadeMsec);
s32 fn_8023A6A0(s32 player, s32 msec);
s32 fn_8023A820(s32 player);
s32 fn_8023A828(s32 player, s32 fadeMsec);
void fn_8023A920(s32 player, s32 msec);
void fn_8023A9F4(s32 player, s32 volume, s32 msec);
void fn_8023AAE8(s32 player, s32 msec);
void fn_8023AC04(s32 player, u8 value);
void fn_8023AC24(s32 player, s32 rate);
u8 fn_8023ACC4(EnvPlayer * player);
s32 fn_8023B564(s32 player, const char * name, s32 fadeMsec);
bool fn_8023B568(u32 id, s32 msec);
bool fn_8023B694(s32 player);
void fn_8023B7B0(s32 id, s32 msec);
void fn_8023B9AC(s32 id, s32 msec);

struct EnvPlayer
{
/* 0x00 */ struct EnvEntry * envEntry; // NULL if unused
/* 0x04 */ u8 unknown_0x4[0x8 - 0x4];
/* 0x08 */ u8 volume;
/* 0x09 */ u8 id;
/* 0x0A */ u8 unknown_0xa[0xc - 0xa];
/* 0x0C */ SoundFade fade;
/* 0x14 */ SoundFade fade_0x14;
/* 0x1C */ SoundFade fade_0x1c;
/* 0x24 */ SoundFade fade_0x24;
/* 0x2C */ SoundFade fade_0x2c;
};
SIZE_ASSERT(EnvPlayer, 0x34)

// Only the volume offset is established.
struct EnvEntry
{
/* 0x0 */ u8 unknown_0x0[0x8];
/* 0x8 */ s8 volume;
};

extern EnvPlayer lbl_804F07E0[10];

struct SfxPlayer
{
/* 0x00 */ SfxEntry * sfxEntry; // NULL if unused
/* 0x04 */ nw4r::snd::SoundHandle soundHandle;
/* 0x08 */ nw4r::snd::SoundHandle soundHandle3d; // used if the entry has brsarIdx3d
/* 0x0C */ u8 volume;
/* 0x0D */ u8 volumePercent;
/* 0x0E */ u8 unknown_0xe[4];
/* 0x12 */ s16 delayFrames;
/* 0x14 */ s16 pitch;
/* 0x16 */ u8 unknown_0x16[0x1a - 0x16];
/* 0x1A */ s16 audibleDistance;
/* 0x1C */ u16 generation; // upper half of the sound id
/* 0x1E */ u16 flags;
/* 0x20 */ Vec3 position;
/* 0x2C */ SoundFade fade;
/* 0x34 */ SoundFade fade_0x34;
};
SIZE_ASSERT(SfxPlayer, 0x3c)

// Sound handles use a slot index in the low half and a generation in the high half.
// A generation of 0xffff selects the current sound in a slot.
extern SfxPlayer lbl_804F0060[32];
extern SfxEntry * lbl_8056DA3C; // Sorted sound effect entries for bsearch

// Levels are percentages with eight fractional bits. Timed fades require a positive duration.
static inline void soundFadeDown(SoundFade * fade, s32 level, s32 msec)
{
    if (fade->state == 0)
        fade->level = 25600;
    if (fade->level < (s16) level)
        fade->level = (s16) level;
    fade->state = 2;
    fade->target = (s16) level;
    fade->step = (s16) ((fade->target - fade->level) / (msec / (1000.0f / gp->fps)));
    if (fade->step >= 0)
    {
        fade->step = 0;
        fade->level = fade->target;
    }
}

static inline void soundFadeBack(SoundFade * fade, s32 msec)
{
    fade->state = 1;
    fade->target = 25600;
    fade->step = (s16) ((fade->target - fade->level) / (msec / (1000.0f / gp->fps)));
    if (fade->step <= 0)
    {
        fade->step = 0;
        fade->level = fade->target;
    }
}

int fn_80235440(const void * key, const void * elem)
{
    int result = strcmp((const char *) key, ((const SfxEntry *) elem)->name);
    return result > 0 ? 1 : result < 0 ? -1 : 0;
}

// Control bytes in the original sound list.
#define SOUND_CR 0x0d
#define SOUND_LF 0x0a
#define SOUND_EOF 0x1a

// Reads the next line without its spaces. The result is valid until the next call.
const char * fn_80235478()
{
    char * dest = lbl_804F0BF8;
    while (*lbl_8056DA44 == ' ' || *lbl_8056DA44 == SOUND_CR || *lbl_8056DA44 == SOUND_LF)
        lbl_8056DA44++;
    while (*lbl_8056DA44 != SOUND_LF && *lbl_8056DA44 != SOUND_EOF)
    {
        if (*lbl_8056DA44 != SOUND_CR && *lbl_8056DA44 != ' ')
            *dest++ = (char) *lbl_8056DA44++;
        else
            lbl_8056DA44++;
    }
    lbl_8056DA44++;
    *dest = '\0';
    return lbl_804F0BF8;
}

// Non-digits within a field are ignored. The list supplies values within the s32 range.
s32 fn_80235518()
{
    s32 number, sign;
    sign = 1;
    number = 0;
    while (*lbl_8056DA44 == ' ' || *lbl_8056DA44 == SOUND_CR || *lbl_8056DA44 == SOUND_LF)
        lbl_8056DA44++;
    if (*lbl_8056DA44 == '-')
    {
        sign = -1;
        lbl_8056DA44++;
    }
    while (*lbl_8056DA44 != SOUND_LF && *lbl_8056DA44 != SOUND_EOF && *lbl_8056DA44 != ',')
    {
        s32 digit = *lbl_8056DA44++ - '0';
        if (digit < 0 || digit > 9)
            continue;
        number = number * 10 + digit;
    }
    lbl_8056DA44++;
    return number * sign;
}

int fn_802355C4(const void * key, const void * elem)
{
    int result = strcmp(((const SfxEntry *) key)->name, ((const SfxEntry *) elem)->name);
    return result > 0 ? 1 : result < 0 ? -1 : 0;
}

// NOT_DECOMPILED fn_80235600
// NOT_DECOMPILED fn_80235AE8
// Controller connect callback. Turns the speaker on or off.
void fn_80235C7C(s32 chan, s32 result)
{
    if (result == WPAD_ERR_OK)
    {
        nw4r::snd::detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(chan).Setup(NULL);
    }
    else if (result == WPAD_ERR_NO_CONTROLLER)
    {
        nw4r::snd::detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(chan).Shutdown(
            NULL);
    }
}
// NOT_DECOMPILED fn_80235CE0
void spsndMain()
{
    if (spsnd_work.flags & 8)
    {
        // The archive still updates while playback is paused.
        if (!(spsnd_work.flags & 0x800))
        {
            fn_80239684();
            fn_80236AD4();
            fn_8023ADF0();
        }
        lbl_804EFEB8.Update();
    }
}
void fn_80235FC8()
{
    nw4r::snd::detail::AxManager::GetInstance().PrepareReset();
    fn_80305064();
}
// Pauses all sounds and removes the effects. fn_802360A0 resumes them.
void fn_80235FF0()
{
    for (u32 i = 0; i < lbl_804EFEB8.GetSoundPlayerCount(); i++)
        lbl_804EFEB8.GetSoundPlayer(i).PauseAllSound(true, 18);
    nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_A, 250);
    nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_B, 250);
    nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_C, 250);
    spsnd_work.flags |= 0x800;
}
// NOT_DECOMPILED fn_802360A0

void fn_80236130()
{
    spsndBGMOff_f_d(0, 500);
    spsndBGMOff_f_d(1, 500);
    spsndBGMOff_f_d(2, 500);
    fn_8023B568(0, 500);
    fn_8023B568(1, 500);
    fn_8023B568(2, 500);
    for (s32 i = 0; i < 32; i++)
        func_8023b38c(i | 0xffff0000, 500);
}

void spsndSetPosDirListener(Vec3 * pos, Vec3 * target, f32 angle)
{
    spsnd_work.listenerPos = *pos;
    spsnd_work.listenerTarget = *target;
    spsnd_work.listenerAngle = angle;
}

void spsndSetSFXReverbMode(s32 mode)
{
    spsnd_work.sfxReverbMode = (u8) mode;
}

void fn_80236208()
{
    spsnd_work.sfxReverbMode = 0;
    fn_8023B568(0, 500);
    fn_8023B568(1, 500);
    fn_8023B568(2, 500);
    spsnd_work.flags &= ~0x7f0;
}

void fn_8023626C(s32 fadeMsec)
{
    for (s32 i = 0; i < 32; i++)
        func_8023b38c(0xffff0000 | i, fadeMsec);
}

void spsndSetFlag(u16 flags)
{
    spsnd_work.flags |= flags;
}

void spsndClearFlag(u16 flags)
{
    spsnd_work.flags &= ~flags;
}

u16 fn_802362E8()
{
    return spsnd_work.flags;
}

// NOT_DECOMPILED fn_802362F8

// fn_80236AD4 consumes the first three bytes of the packed return value.
struct SfxMix
{
    u8 volume;
    u8 pan;
    u8 depth;
    u8 unknown_0x3;
};
SIZE_ASSERT(SfxMix, 4)

extern SfxMix lbl_8056DA48;
s8 fn_802362F8(SfxPlayer * player);
SfxMix fn_80236508(SfxPlayer * player);

// The mixer rounds each trig result to single precision before the rotation.
static inline f32 soundSin(f32 radians)
{
    return sinf(radians);
}

static inline f32 soundCos(f32 radians)
{
    return cosf(radians);
}

static inline f32 soundDistance(const Vec3 & a, const Vec3 & b)
{
    f32 y = a.y - b.y;
    f32 x = a.x - b.x;
    f32 z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

static inline f32 outsideRadius(const Vec3 & position, const Vec3 & center, f32 radius)
{
    f32 distance = soundDistance(position, center) - radius;
    if (distance < 0.0f && distance > -radius)
        distance = 0.0f;
    if (distance <= -radius)
        distance += radius;
    return distance;
}

SfxMix fn_80236508(SfxPlayer * player)
{
    MarioWork * mp = marioGetPtr();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    Vec3 listener, target;
    target.x = spsnd_work.listenerTarget.x;
    target.y = spsnd_work.listenerTarget.y;
    target.z = spsnd_work.listenerTarget.z;
    listener.x = spsnd_work.listenerPos.x;
    listener.y = spsnd_work.listenerPos.y;
    listener.z = spsnd_work.listenerPos.z;
    f32 angle = spsnd_work.listenerAngle;
    Vec3 position;
    position.x = player->position.x;
    position.y = player->position.y;
    position.z = player->position.z;
    s32 volume, pan, depth;

    if (player->flags & 0x40)
    {
        pan = 64;
        depth = 64;
        volume = fn_802362F8(player);
    }
    else
    {
        f32 range = player->audibleDistance;
        bool wide = true;
        if (!camCheck3d(CAM_ID_3D))
        {
            range = 60.0f * range / 100.0f;
            if ((s32) angle < 2 || (s32) angle > 358)
            {
                if (!(player->flags & 0x1000))
                    position.z = target.z;
            }
            else if ((s32) angle < 182 && (s32) angle > 178)
            {
                if (!(player->flags & 0x1000))
                    position.z = target.z;
            }
            else if ((s32) angle < 92 && (s32) angle > 88)
            {
                if (!(player->flags & 0x1000))
                    position.x = target.x;
            }
            else if ((s32) angle < 272 && (s32) angle > 268)
            {
                if (!(player->flags & 0x1000))
                    position.x = target.x;
            }
            if (cam->unknown_0xec < 0.9f)
                wide = false;
        }

        Vec3 center;
        center.x = target.x + (listener.x - target.x) / 2.0f;
        center.y = target.y + (listener.y - target.y) / 2.0f;
        center.z = target.z + (listener.z - target.z) / 2.0f;
        f32 xDistance = target.x - listener.x;
        f32 yDistance = target.y - listener.y;
        f32 zDistance = target.z - listener.z;
        f32 distance = sqrtf(xDistance * xDistance + yDistance * yDistance + zDistance * zDistance);
        if (distance < 660.0f)
            distance = 660.0f;
        f32 width = 300.0f * distance / 660.0f;
        f32 dx = position.x - center.x;
        f32 dz = position.z - center.z;
        f32 x, z;
        f32 radians = DEG_TO_RAD(angle);
        x = dx * soundCos(radians) + dz * soundSin(radians);
        z = -dx * soundSin(radians) + dz * soundCos(radians);
        pan = (s32) (64.0f + 64.0f * x / width);
        depth = (s32) (64.0f + 64.0f * z / width);
        if (pan < 0)
            pan = 0;
        if (pan > 127)
            pan = 127;
        if (depth < 0)
            depth = 0;
        if (depth > 127)
            depth = 127;
        if (mp->flags & 0x40000000)
        {
            f32 percent;
            switch (mp->character)
            {
                case PLAYER_MARIO: percent = 200.0f; break;
                case PLAYER_LUIGI: percent = 200.0f; break;
                case PLAYER_PEACH: percent = 300.0f; break;
                case PLAYER_BOWSER: percent = 500.0f; break;
                default: percent = 100.0f; break;
            }
            range = range * percent / 100.0f;
        }

        volume = fn_802362F8(player);
        f32 offset;
        if (!camCheck3d(CAM_ID_3D) && wide)
            offset = outsideRadius(position, center, 350.0f);
        else
            offset = outsideRadius(position, center, 150.0f);
        if (player->audibleDistance != 0)
        {
            if (offset < 0.0f)
                offset = -offset;
            if (offset > range)
                offset = range;
            volume = (s32) (volume * (127.0f * (range - offset) / range) / 127.0f);
            if (volume > 127)
                volume = 127;
            if (volume < 0)
                volume = 0;
        }
    }

    lbl_8056DA48.volume = (u8) volume;
    lbl_8056DA48.pan = (u8) pan;
    lbl_8056DA48.depth = (u8) depth;
    return lbl_8056DA48;
}
// NOT_DECOMPILED fn_80236AD4
// NOT_DECOMPILED __spsndSFXOn

s32 spsndSFXOn(const char * name)
{
    return __spsndSFXOn(name, -1, -1, 0, NULL, 0);
}

s32 spsndSFXOnVol(const char * name, s8 volume)
{
    return __spsndSFXOn(name, volume, -1, 0, NULL, 0);
}

s32 spsndSFXOn_UnkEffect(const char * name, u32 param)
{
    return __spsndSFXOn(name, -1, -1, 0, NULL, param);
}

// NOT_DECOMPILED fn_80238B3C

s32 spsndSFXOn_3D(const char * name, Vec3 * position)
{
    return fn_80238B3C(name, position, 0);
}

void spsndSFXOff(s32 sound)
{
    if ((u32) sound == 0xffffffffu)
        return;
    SfxEntry * entry;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    entry = player->sfxEntry;
    if (entry == NULL)
        return;
    u32 generation = (u32) sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    if (player->flags & 0x200)
        return;
    if (player->flags & 1)
    {
        player->sfxEntry = NULL;
        return;
    }
    if (player->soundHandle.IsAttachedSound())
        player->soundHandle.Stop(1);
    if (entry->brsarIdx3d != 0 && player->soundHandle3d.IsAttachedSound())
        player->soundHandle3d.Stop(1);
    player->sfxEntry = NULL;
}

void func_8023b38c(u32 sound, s32 msec)
{
    if (sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    if (player->flags & 0x200)
        return;
    if (player->flags & 1)
    {
        player->sfxEntry = NULL;
        return;
    }
    if (msec != 0)
    {
        if (player->fade.state != 2)
            player->fade.level = 25600;
        player->fade.state = 2;
        player->fade.target = 0;
        player->fade.step = (s16) (-player->fade.level / (msec / (1000.0f / gp->fps)));
        if (player->fade.step >= 0)
        {
            player->fade.step = 0;
            player->fade.level = player->fade.target;
        }
    }
    else
    {
        player->fade.state = 2;
        player->fade.level = 25600;
        player->fade.target = 0;
        player->fade.step = -25600;
    }
}

void spsndSetSfxPlayerPos(u32 sound, Vec3 * position)
{
    if (sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    player->position.x = position->x;
    player->position.y = position->y;
    player->position.z = position->z;
}

void spsndSFX_vol(s32 sound, s8 volume)
{
    if ((u32) sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = (u32) sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    player->volume = (u8) volume;
}

void spsndSFX_pit(s32 sound, s16 pitch)
{
    if ((u32) sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = (u32) sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    if (pitch <= -8192)
        pitch = -8191;
    if (pitch >= 8192)
        pitch = 8191;
    player->pitch = pitch;
}

void spsndSFX_delay(s32 sound, s32 msec)
{
    if ((u32) sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = (u32) sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    player->delayFrames = (s16) (msec / (1000.0f / gp->fps));
}

// Fades every active sound effect to the volume. fn_80239180 fades them back.
void fn_80239084(s32 volume, s32 msec)
{
    for (s32 i = 0; i < 32; i++)
    {
        SfxPlayer * player = &lbl_804F0060[i];
        if (player->sfxEntry != NULL)
            soundFadeDown(&player->fade_0x34, volume * 256, msec);
    }
}

void fn_80239180(s32 msec)
{
    SfxPlayer * player = lbl_804F0060;
    for (s32 i = 0; i < 32; i++, player++)
    {
        if (player->sfxEntry != NULL)
            if (player->fade_0x34.state != 0)
                soundFadeBack(&player->fade_0x34, msec);
    }
}

void fn_8023925C(s32 sound, s32 volume, s32 msec)
{
    if ((u32) sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = (u32) sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    soundFadeDown(&player->fade_0x34, volume * 256, msec);
}

void fn_80239378(s32 sound, s32 msec)
{
    if ((u32) sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    if (player->fade_0x34.state != 0)
        soundFadeBack(&player->fade_0x34, msec);
}

void spsndSFX_flagOn(u32 sound, u32 flags)
{
    if (sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    player->flags = (u16) (player->flags | flags);
}

void fn_802394AC(u32 sound, u32 flags)
{
    if (sound == 0xffffffffu)
        return;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return;
    u32 generation = sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return;
    player->flags = (u16) (player->flags & ~flags);
}

BOOL spsndSFX_chkName(const char * name)
{
    SfxPlayer * player = lbl_804F0060;
    for (s32 i = 0; i < 32; i++, player++)
    {
        if (player->sfxEntry != NULL && strcmp(name, player->sfxEntry->name) == 0)
            return true;
    }
    return false;
}

BOOL spsndSFX_chk(s32 sound)
{
    if ((u32) sound == 0xffffffffu)
        return false;
    SfxPlayer * player = &lbl_804F0060[sound & 0xffff];
    if (player->sfxEntry == NULL)
        return false;
    u32 generation = (u32) sound >> 16;
    if (generation != 0xffff && player->generation != generation)
        return false;
    return true;
}

s32 spsndSFX_getIdPlayingName(const char * name)
{
    SfxPlayer * player = lbl_804F0060;
    for (s32 i = 0; i < 32; i++, player++)
    {
        if (player->sfxEntry != NULL && strcmp(name, player->sfxEntry->name) == 0)
            return (s32) (((u32) player->generation << 16) | i);
    }
    return -1;
}

SfxEntry * spsndGetSFXEntry(const char * name)
{
    return (SfxEntry *) bsearch(name, lbl_8056DA3C, (size_t) spsnd_work.sfxCount,
                                sizeof(SfxEntry), fn_80235440);
}

// NOT_DECOMPILED fn_80239684
// NOT_DECOMPILED dtor_80239E88
// NOT_DECOMPILED spsndBGMOn_f_d

s32 spsndBGMOn(u32 flags, const char * name)
{
    return spsndBGMOn_f_d(flags, name, 100);
}

s32 fn_8023A348(u32 flags, const char * name, s32 fadeMsec)
{
    return spsndBGMOn_f_d(flags, name, fadeMsec);
}

bool spsndBGMOff_f_d(s32 player, s32 msec)
{
    if (!(spsnd_work.flags & 8))
        return false;
    if (spsnd_work.flags & 0x400)
        return false;
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry == NULL)
        return false;
    if (msec != 0)
    {
        if (bgm->fade.state != 2)
            bgm->fade.level = 25600;
        bgm->fade.state = 2;
        bgm->fade.target = 0;
        bgm->fade.step = (s16) (-bgm->fade.level / (msec / (1000.0f / gp->fps)));
        if (bgm->fade.step >= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
    }
    else
    {
        if (bgm->fade.state != 2)
            bgm->fade.level = 25600;
        bgm->fade.state = 2;
        bgm->fade.target = 0;
        bgm->fade.step = (s16) -bgm->fade.level;
        if (bgm->fade.step >= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
    }
    return true;
}

bool fn_8023A4AC(s32 player)
{
    return spsndBGMOff_f_d(player, 100);
}

bool spsndBGMOff_f_d_alt(s32 player, s32 fadeoutTime)
{
    return spsndBGMOff_f_d(player, fadeoutTime);
}

s32 fn_8023A4B8(s32 player, s32 msec)
{
    if (!(spsnd_work.flags & 8))
        return 0;
    if (spsnd_work.flags & 0x400)
        return 0;
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry == NULL)
        return 0;
    // A stop already in progress uses the timed path even here.
    if (bgm->fade.state == 2)
    {
        bgm->fade.target = 0;
        bgm->fade.step = (s16) (-bgm->fade.level / (msec / (1000.0f / gp->fps)));
        if (bgm->fade.step >= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
        return 0;
    }
    if (msec != 0)
    {
        if (bgm->fade.state != 4)
            bgm->fade.level = 25600;
        bgm->fade.state = 3;
        bgm->fade.target = 0;
        bgm->fade.step = (s16) (-bgm->fade.level / (msec / (1000.0f / gp->fps)));
        if (bgm->fade.step >= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
    }
    else
    {
        bgm->fade.state = 3;
        bgm->fade.level = 25600;
        bgm->fade.target = 0;
        bgm->fade.step = -25600;
        if (bgm->fade.step >= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
    }
    return 1;
}

s32 fn_8023A694(s32 player)
{
    return fn_8023A4B8(player, 100);
}

s32 fn_8023A69C(s32 player, s32 fadeMsec)
{
    return fn_8023A4B8(player, fadeMsec);
}

s32 fn_8023A6A0(s32 player, s32 msec)
{
    if (!(spsnd_work.flags & 8))
        return 0;
    if (spsnd_work.flags & 0x400)
        return 0;
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry == NULL)
        return 0;
    if (bgm->fade.state == 2)
        return 0;
    if (msec != 0)
    {
        if (bgm->fade.state != 4 && bgm->fade.state != 3)
            bgm->fade.level = 0;
        bgm->fade.state = 4;
        bgm->fade.target = 25600;
        bgm->fade.step =
            (s16) ((bgm->fade.target - bgm->fade.level) / (msec / (1000.0f / gp->fps)));
        if (bgm->fade.step <= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
    }
    else
    {
        if (bgm->fade.state != 4 && bgm->fade.state != 3)
            bgm->fade.level = 0;
        bgm->fade.state = 4;
        bgm->fade.target = 25600;
        bgm->fade.step = (s16) (25600 - bgm->fade.level);
        if (bgm->fade.step <= 0)
        {
            bgm->fade.step = 0;
            bgm->fade.level = bgm->fade.target;
        }
    }
    return 1;
}

s32 fn_8023A820(s32 player)
{
    return fn_8023A6A0(player, 100);
}

s32 fn_8023A828(s32 player, s32 fadeMsec)
{
    return fn_8023A6A0(player, fadeMsec);
}

void func_8023ce20(s32 player, s32 volume, s32 msec)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry != NULL)
        soundFadeDown(&bgm->fade_0x18, volume * 256, msec);
}

void fn_8023A920(s32 player, s32 msec)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry != NULL && bgm->fade_0x18.state != 0)
        soundFadeBack(&bgm->fade_0x18, msec);
}

void fn_8023A9F4(s32 player, s32 volume, s32 msec)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry != NULL)
        soundFadeDown(&bgm->fade_0x20, volume * 256, msec);
}

void fn_8023AAE8(s32 player, s32 msec)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry != NULL && bgm->fade_0x20.state != 0)
        soundFadeBack(&bgm->fade_0x20, msec);
}

bool spsndCheckBgmPlaying(s32 player)
{
    return spsndBgmPlayers[player].bgmEntry != NULL;
}

const char * spsndGetBgmName(s32 player)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry == NULL)
        return NULL;
    return bgm->bgmEntry->name;
}

void fn_8023AC04(s32 player, u8 value)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry != NULL)
        bgm->field2_0x8 = value;
}

// Changes the speed and pitch of the music. The rate is in Hz, 22050 is normal.
void fn_8023AC24(s32 player, s32 rate)
{
    BgmPlayer * bgm = &spsndBgmPlayers[player];
    if (bgm->bgmEntry != NULL)
    {
        bgm->playbackRate = (u16) rate;
        if (rate < 11025)
            rate = 11025;
        if (rate > 44100)
            rate = 44100;
        f32 pitch = (f32) rate / 22050.0f;
        bgm->soundHandle.SetPitch(pitch);
    }
}

u8 fn_8023ACC4(EnvPlayer * player)
{
    u8 volume = (u8) (player->volume * player->envEntry->volume / 127);
    if (player->fade.state != 0)
        volume = (u8) ((volume * player->fade.level / 100) >> 8);
    if (player->fade_0x14.state != 0)
        volume = (u8) ((volume * player->fade_0x14.level / 100) >> 8);
    if (player->fade_0x1c.state != 0)
        volume = (u8) ((volume * player->fade_0x1c.level / 100) >> 8);
    if (player->id == 2)
        volume = (u8) ((volume * player->fade_0x24.level / 100) >> 8);
    if (player->fade_0x2c.state != 0)
        volume = (u8) ((volume * player->fade_0x2c.level / 100) >> 8);
    return volume;
}

// NOT_DECOMPILED fn_8023ADF0
// NOT_DECOMPILED fn_8023B134

s32 fn_8023B564(s32 player, const char * name, s32 fadeMsec)
{
    return fn_8023B134(player, name, fadeMsec);
}

bool fn_8023B568(u32 id, s32 msec)
{
    EnvPlayer * player = lbl_804F07E0;
    for (s32 i = 0; i < 10; i++, player++)
    {
        if (player->envEntry == NULL || player->id != id)
            continue;
        if (msec != 0)
        {
            if (player->fade.state != 2)
            {
                player->fade.state = 2;
                player->fade.level = 25600;
            }
            player->fade.target = 0;
            player->fade.step = (s16) (-player->fade.level / (msec / (1000.0f / gp->fps)));
            if (player->fade.step >= 0)
            {
                player->fade.step = 0;
                player->fade.level = player->fade.target;
            }
        }
        else
        {
            player->fade.state = 2;
            player->fade.level = 25600;
            player->fade.target = 0;
            player->fade.step = -25600;
            if (player->fade.step >= 0)
            {
                player->fade.step = 0;
                player->fade.level = player->fade.target;
            }
        }
    }
    return true;
}

bool fn_8023B694(s32 player)
{
    return fn_8023B568((u32) player, 100);
}

bool func_8023dc90(s32 player, s32 fadeMsec)
{
    return fn_8023B568((u32) player, fadeMsec);
}

void fn_8023B6A0(s32 id, s32 volume, s32 msec);
void fn_8023B89C(s32 id, s32 volume, s32 msec);
void fn_8023BA98(s32 id, s32 volume, s32 msec);

void fn_8023B6A0(s32 id, s32 volume, s32 msec)
{
    EnvPlayer * player = lbl_804F07E0;
    s32 level = volume * 256;
    for (s32 i = 0; i < 10; i++, player++)
    {
        if (player->envEntry != NULL && player->id == (u32) id)
            soundFadeDown(&player->fade_0x14, level, msec);
    }
}

void fn_8023B7B0(s32 id, s32 msec)
{
    EnvPlayer * player = lbl_804F07E0;
    for (s32 i = 0; i < 10; i++, player++)
    {
        if (player->envEntry != NULL && player->id == (u32) id)
        {
            if (player->fade_0x14.state == 0)
                player->fade_0x14.level = 0;
            soundFadeBack(&player->fade_0x14, msec);
        }
    }
}

void fn_8023B89C(s32 id, s32 volume, s32 msec)
{
    EnvPlayer * player = lbl_804F07E0;
    s32 level = volume * 256;
    for (s32 i = 0; i < 10; i++, player++)
    {
        if (player->envEntry != NULL && player->id == (u32) id)
            soundFadeDown(&player->fade_0x1c, level, msec);
    }
}

void fn_8023B9AC(s32 id, s32 msec)
{
    EnvPlayer * player = lbl_804F07E0;
    for (s32 i = 0; i < 10; i++, player++)
    {
        if (player->envEntry != NULL && player->id == (u32) id)
        {
            if (player->fade_0x1c.state == 0)
                player->fade_0x1c.level = 0;
            soundFadeBack(&player->fade_0x1c, msec);
        }
    }
}

void fn_8023BA98(s32 id, s32 volume, s32 msec)
{
    EnvPlayer * player = lbl_804F07E0;
    s32 level = volume * 256;
    for (s32 i = 0; i < 10; i++, player++)
    {
        if (player->envEntry != NULL && player->id == (u32) id)
            soundFadeDown(&player->fade_0x2c, level, msec);
    }
}

// NOT_DECOMPILED fn_8023BBA8
// NOT_DECOMPILED fn_8023BCAC
// NOT_DECOMPILED fn_8023BCB8
// NOT_DECOMPILED fn_8023BD14
// NOT_DECOMPILED fn_8023BD30
// NOT_DECOMPILED fn_8023BD40
// NOT_DECOMPILED fn_8023BDA8
// NOT_DECOMPILED fn_8023BDC4

}
