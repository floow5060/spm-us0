#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <spm/evt_npc.h>
#include <spm/evt_snd.h>
#include <spm/mario.h>
#include <spm/spmario_snd.h>

extern "C" {

s32 fn_8023A348(u32 flags, const char * name, s32 fadeMsec);
bool fn_8023A4AC(s32 player);
s32 fn_8023A694(s32 player);
s32 fn_8023A69C(s32 player, s32 fadeMsec);
s32 fn_8023A820(s32 player);
s32 fn_8023A828(s32 player, s32 fadeMsec);
void fn_8023A920(s32 player, s32 value);
void fn_8023A9F4(s32 player, s32 value, s32 fadeMsec);
void fn_8023AAE8(s32 player, s32 value);
s32 fn_80238B3C(const char * name, Vec3 * pos, s32 param);
void fn_8023626C(s32 param);
void fn_80239084(s32 player, s32 value);
void fn_80239180(s32 player);
void fn_8023925C(s32 player, s32 value, s32 duration);
void fn_80239378(s32 player, s32 value);
void fn_802394AC(u32 player, u32 flags);
s32 fn_8023B564(s32 player, const char * name, s32 fadeMsec);
bool fn_8023B694(s32 player);
void fn_8023B6A0(s32 player, s32 value, s32 duration);
void fn_8023B7B0(s32 player, s32 value);
void fn_8023B89C(s32 player, s32 value, s32 duration);
void fn_8023B9AC(s32 player, s32 value);
void fn_8023BA98(s32 player, s32 value, s32 duration);
s32 fn_800D2464(EvtEntry * script, bool isFirstCall);
s32 fn_800D2490(EvtEntry * script, bool isFirstCall);
s32 fn_800D24D4(EvtEntry * script, bool isFirstCall);
s32 fn_800D2500(EvtEntry * script, bool isFirstCall);
s32 fn_800D2544(EvtEntry * script, bool isFirstCall);
s32 fn_800D25B0(EvtEntry * script, bool isFirstCall);
s32 fn_800D25F4(EvtEntry * script, bool isFirstCall);
s32 fn_800D2660(EvtEntry * script, bool isFirstCall);
s32 fn_800D26A4(EvtEntry * script, bool isFirstCall);
s32 fn_800D2A5C(EvtEntry * script, bool isFirstCall);
s32 fn_800D2ABC(EvtEntry * script, bool isFirstCall);
s32 fn_800D2C80(EvtEntry * script, bool isFirstCall);
s32 fn_800D2E80(EvtEntry * script, bool isFirstCall);
s32 fn_800D2FE0(EvtEntry * script, bool isFirstCall);
s32 fn_800D30F8(EvtEntry * script, bool isFirstCall);
s32 fn_800D3228(EvtEntry * script, bool isFirstCall);
s32 fn_800D3288(EvtEntry * script, bool isFirstCall);
s32 fn_800D3310(EvtEntry * script, bool isFirstCall);
s32 fn_800D336C(EvtEntry * script, bool isFirstCall);
s32 fn_800D33C8(EvtEntry * script, bool isFirstCall);
s32 fn_800D33F8(EvtEntry * script, bool isFirstCall);
s32 fn_800D3470(EvtEntry * script, bool isFirstCall);
s32 fn_800D354C(EvtEntry * script, bool isFirstCall);
s32 fn_800D35A8(EvtEntry * script, bool isFirstCall);
s32 fn_800D3604(EvtEntry * script, bool isFirstCall);
s32 fn_800D3658(EvtEntry * script, bool isFirstCall);
s32 fn_800D370C(EvtEntry * script, bool isFirstCall);
s32 fn_800D3750(EvtEntry * script, bool isFirstCall);
s32 fn_800D37BC(EvtEntry * script, bool isFirstCall);
s32 fn_800D3800(EvtEntry * script, bool isFirstCall);
s32 fn_800D386C(EvtEntry * script, bool isFirstCall);
s32 fn_800D38B0(EvtEntry * script, bool isFirstCall);
s32 fn_800D394C(EvtEntry * script, bool isFirstCall);
s32 fn_800D3980(EvtEntry * script, bool isFirstCall);

static s32 lastSfxId;

static inline const char * characterSfx(EvtEntry * script, EvtScriptCode * args, s32 character)
{
    switch (character)
    {
        case PLAYER_MARIO:
            return (const char *) evtGetValue(script, args[0]);
        case PLAYER_PEACH:
            return (const char *) evtGetValue(script, args[1]);
        case PLAYER_BOWSER:
            return (const char *) evtGetValue(script, args[2]);
        case PLAYER_LUIGI:
            return (const char *) evtGetValue(script, args[3]);
        default:
            return (const char *) evtGetValue(script, args[0]);
    }
}

s32 evt_snd_bgmon(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 player = (u32) args[0];
    const char * name = (const char *) evtGetValue(script, args[1]);
    spsndBGMOn(player, name);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_bgmon_f_d(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 player = (u32) args[0];
    const char * name = (const char *) evtGetValue(script, args[1]);
    s32 fadeMsec = evtGetValue(script, args[2]);
    fn_8023A348(player, name, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_bgmoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    fn_8023A4AC(player);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_bgmoff_f_d(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(script, args[1]);
    spsndBGMOff_f_d_alt(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2464(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    fn_8023A694(player);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2490(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(script, args[1]);
    fn_8023A69C(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 fn_800D24D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    fn_8023A820(player);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2500(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(script, args[1]);
    fn_8023A828(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2544(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    s32 duration = evtGetValue(script, args[2]);
    func_8023ce20(player, value, duration);
    return EVT_RET_CONTINUE;
}

s32 fn_800D25B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    fn_8023A920(player, value);
    return EVT_RET_CONTINUE;
}

s32 fn_800D25F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    s32 fadeMsec = evtGetValue(script, args[2]);
    fn_8023A9F4(player, value, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2660(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    fn_8023AAE8(player, value);
    return EVT_RET_CONTINUE;
}

s32 fn_800D26A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    return spsndCheckBgmPlaying(args[0]) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

// US0 leaves the output unchanged for a playing track outside this list.
s32 evt_snd_get_bgm_wait_time(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BgmEntry * bgm;
    EvtScriptCode * args = script->pCurData;
    s32 player = *args++;
    bgm = spsndBgmPlayers[player].bgmEntry;
    if (bgm == NULL)
    {
        evtSetValue(script, *args++, 1000);
        return EVT_RET_CONTINUE;
    }

    if (strcmp(bgm->name, "BGM_FF_CORRECT1") == 0)
        evtSetValue(script, *args++, 3000);
    if (strcmp(bgm->name, "BGM_FF_CORRECT2") == 0)
        evtSetValue(script, *args++, 1500);
    if (strcmp(bgm->name, "BGM_FF_UMAI1") == 0)
        evtSetValue(script, *args++, 3500);
    if (strcmp(bgm->name, "BGM_EVT_YADO1") == 0)
        evtSetValue(script, *args++, 4500);
    if (strcmp(bgm->name, "BGM_FF_FAULT1") == 0)
        evtSetValue(script, *args++, 1500);
    if (strcmp(bgm->name, "BGM_FF_AREA_START1") == 0)
        evtSetValue(script, *args++, 6000);
    if (strcmp(bgm->name, "BGM_FF_HIROSHI1") == 0)
        evtSetValue(script, *args++, 3300);
    if (strcmp(bgm->name, "BGM_FF_AREA_CLEAR1") == 0)
        evtSetValue(script, *args++, 8800);
    if (strcmp(bgm->name, "BGM_FF_FAIRLIN_GET1") == 0)
        evtSetValue(script, *args++, 1500);
    if (strcmp(bgm->name, "BGM_FF_COMPANION1") == 0)
        evtSetValue(script, *args++, 6000);
    if (strcmp(bgm->name, "BGM_FF_ZIGENWAZA_GET1") == 0)
        evtSetValue(script, *args++, 4000);
    if (strcmp(bgm->name, "BGM_FF_PURE_HEART_GET1_S") == 0)
        evtSetValue(script, *args++, 9000);
    if (strcmp(bgm->name, "BGM_FF_PURE_HEART_GET1_S2") == 0)
        evtSetValue(script, *args++, 8000);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_get_bgm_name(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = spsndGetBgmName(args[0]);
    if (name == NULL)
        evtSetValue(script, args[1], 0);
    else
        evtSetValue(script, args[1], (s32) name);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    lastSfxId = spsndSFXOn(name);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2A5C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    u32 param = (u32) evtGetValue(script, args[1]);
    lastSfxId = spsndSFXOn_UnkEffect(name, param);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2ABC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 delay = evtGetValue(script, args[1]);
    lastSfxId = spsndSFXOn(name);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_character(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name = characterSfx(script, args, mp->character);
    if (name == NULL)
        return EVT_RET_CONTINUE;
    lastSfxId = spsndSFXOn(name);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_3d(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(script, args[1]);
    pos.y = evtGetFloat(script, args[2]);
    pos.z = evtGetFloat(script, args[3]);
    lastSfxId = spsndSFXOn_3D(name, &pos);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2C80(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(script, args[1]);
    pos.y = evtGetFloat(script, args[2]);
    pos.z = evtGetFloat(script, args[3]);
    s32 param = evtGetValue(script, args[4]);
    lastSfxId = fn_80238B3C(name, &pos, param);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_npc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * npcName = (const char *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, npcName);
    lastSfxId = spsndSFXOn_3D(name, &npc->position);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_npc_delay(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * npcName = (const char *) evtGetValue(script, args[1]);
    s32 delay = evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr(script, npcName);
    lastSfxId = spsndSFXOn_3D(name, &npc->position);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_3d_player(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name = (const char *) evtGetValue(script, args[0]);
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2E80(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 delay = evtGetValue(script, args[1]);
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxon_3d_player_character(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name = characterSfx(script, args, mp->character);
    if (name == NULL)
        return EVT_RET_CONTINUE;
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    return EVT_RET_CONTINUE;
}

s32 fn_800D2FE0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    const char * name;
    switch (mp->character)
    {
        case PLAYER_MARIO:
            name = (const char *) evtGetValue(script, args[0]);
            break;
        case PLAYER_PEACH:
            name = (const char *) evtGetValue(script, args[1]);
            break;
        case PLAYER_BOWSER:
            name = (const char *) evtGetValue(script, args[2]);
            break;
        case PLAYER_LUIGI:
            name = (const char *) evtGetValue(script, args[3]);
            break;
        default:
            name = (const char *) evtGetValue(script, args[0]);
            break;
    }
    if (name == NULL)
        return EVT_RET_CONTINUE;
    s32 delay = evtGetValue(script, args[4]);
    lastSfxId = spsndSFXOn_3D(name, &mp->position);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 fn_800D30F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(script, args[1]);
    pos.y = evtGetFloat(script, args[2]);
    pos.z = evtGetFloat(script, args[3]);
    s32 delay = evtGetValue(script, args[4]);
    lastSfxId = spsndSFXOn_3D(name, &pos);
    spsndSFX_delay(lastSfxId, delay);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfxoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    spsndSFXOff(id);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_fadeout(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 id = (u32) evtGetValue(script, args[0]);
    s32 fadeMsec = evtGetValue(script, args[1]);
    func_8023b38c(id, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3228(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    fn_8023626C(value);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_get_last_sfx_id(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lastSfxId);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3288(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 id = (u32) evtGetValue(script, args[0]);
    Vec3 pos;
    pos.x = evtGetFloat(script, args[1]);
    pos.y = evtGetFloat(script, args[2]);
    pos.z = evtGetFloat(script, args[3]);
    spsndSetSfxPlayerPos(id, &pos);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3310(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s8 volume = (s8) evtGetValue(script, args[1]);
    spsndSFX_vol(id, volume);
    return EVT_RET_CONTINUE;
}

s32 fn_800D336C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    fn_80239084(player, value);
    return EVT_RET_CONTINUE;
}

s32 fn_800D33C8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = evtGetValue(script, args[0]);
    fn_80239180(player);
    return EVT_RET_CONTINUE;
}

s32 fn_800D33F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    s32 duration = evtGetValue(script, args[2]);
    fn_8023925C(id, value, duration);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3470(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    fn_80239378(id, value);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_wait(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    return spsndSFX_chk(id) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_snd_sfx_wait_name(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    return spsndSFX_chkName(name) ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 fn_800D354C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 id = (u32) evtGetValue(script, args[0]);
    u32 flags = (u32) evtGetValue(script, args[1]);
    spsndSFX_flagOn(id, flags);
    return EVT_RET_CONTINUE;
}

s32 fn_800D35A8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 id = (u32) evtGetValue(script, args[0]);
    u32 flags = (u32) evtGetValue(script, args[1]);
    fn_802394AC(id, flags);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3604(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    evtSetValue(script, args[1], spsndSFX_getIdPlayingName(name));
    return EVT_RET_CONTINUE;
}

s32 fn_800D3658(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    fn_8023B564(args[0], (const char *) args[1], 1000);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_envon_f(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    const char * name = (const char *) args[1];
    s32 fadeMsec = evtGetValue(script, args[2]);
    fn_8023B564(player, name, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_string_call(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    fn_8023B694(player);
    return EVT_RET_CONTINUE;
}

s32 fn_800D370C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 fadeMsec = evtGetValue(script, args[1]);
    func_8023dc90(player, fadeMsec);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3750(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    s32 duration = evtGetValue(script, args[2]);
    fn_8023B6A0(player, value, duration);
    return EVT_RET_CONTINUE;
}

s32 fn_800D37BC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    fn_8023B7B0(player, value);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3800(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    s32 duration = evtGetValue(script, args[2]);
    fn_8023B89C(player, value, duration);
    return EVT_RET_CONTINUE;
}

s32 fn_800D386C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    fn_8023B9AC(player, value);
    return EVT_RET_CONTINUE;
}

s32 fn_800D38B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 player = args[0];
    s32 value = evtGetValue(script, args[1]);
    s32 duration = evtGetValue(script, args[2]);
    fn_8023BA98(player, value, duration);
    return EVT_RET_CONTINUE;
}

s32 evt_snd_set_sfx_reverb_mode(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    spsndSetSFXReverbMode(evtGetValue(script, args[0]));
    return EVT_RET_CONTINUE;
}

s32 fn_800D394C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u16 flags = (u16) evtGetValue(script, args[0]);
    spsndSetFlag(flags);
    return EVT_RET_CONTINUE;
}

s32 fn_800D3980(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u16 flags = (u16) evtGetValue(script, args[0]);
    spsndClearFlag(flags);
    return EVT_RET_CONTINUE;
}

}
