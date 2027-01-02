/*
    npcdrv manages the lifetime and updates of NPCs (actors).
    NPCs include enemies, friendly characters and some projectiles. Players and map objects are separate.
*/

#pragma once

#include <common.h>
#include <spm/setup_data.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>

CPP_WRAPPER(spm::effdrv)
struct _EffEntry;
CPP_WRAPPER_END()

CPP_WRAPPER(spm::npcdrv)

USING(spm::effdrv::_EffEntry)

USING(spm::evtmgr::EvtScriptCode)
USING(spm::hitdrv::HitObj)
USING(spm::hitdrv::HitFilterCallback)
USING(spm::hitdrv::HitCheckQuery)
USING(spm::setup_data::MiscSetupDataV6)
USING(wii::gx::GXColor)
USING(wii::mtx::Mtx34)
USING(wii::mtx::Vec3)

#define NPCTRIBE_MAX 535
#define NPCTEMPLATE_MAX 435

enum NPCTribeId
{
    NPC_GOOMBA = 0,
    NPC_FLIP_GOOMBA = 1,
    NPC_DARK_GOOMBA = 2,
    NPC_GLOOMBA = 3,
    NPC_SPIKED_GOOMBA = 4,
    NPC_UNUSED_SPIKED_GOOMBA = 5,
    NPC_DARK_SPIKED_GOOMBA = 6,
    NPC_PARAGOOMBA = 7,
    NPC_DARK_PARAGOOMBA = 8,
    NPC_HEADBONK_GOOMBA = 9,
    NPC_DARK_HEADBONK_GOOMBA = 10,
    NPC_KOOPA_TROOPA = 11,
    NPC_KOOPA_TROOPA_STG3 = 12,
    NPC_KOOPA_TROOPA_NO_BOUNCE = 13,
    NPC_RED_KOOPA = 14,
    NPC_FLIP_RED_KOOPA = 15,
    NPC_DARK_KOOPA = 16,
    NPC_MEGA_KOOPA = 17,
    NPC_KOOPATROL = 18,
    NPC_DARK_KOOPATROL = 19,
    NPC_PARATROOPA = 20,
    NPC_PARATROOPA_STG3 = 21,
    NPC_RED_PARATROOPA = 22,
    NPC_FLIP_RED_PARATROOPA = 23,
    NPC_DARK_PARATROOPA = 24,
    NPC_BUZZY_BEETLE = 25,
    NPC_CEILING_BUZZY_BEETLE = 26,
    NPC_SPIKE_TOP = 27,
    NPC_CEILING_SPIKE_TOP = 28,
    NPC_DARK_SPIKE_TOP = 29,
    NPC_PARABUZZY = 30,
    NPC_SPIKY_PARABUZZY = 31,
    NPC_STONE_BUZZY = 32,
    NPC_DARK_STONE_BUZZY = 33,
    NPC_LAKITU = 34,
    NPC_FLIP_LAKITU = 35,
    NPC_SPINY = 36,
    NPC_FLIP_SPINY = 37,
    NPC_DARK_SPINY = 38,
    NPC_DRY_BONES = 39,
    NPC_DRY_BONES_PROJ = 40,
    NPC_DULL_BONES = 41,
    NPC_DULL_BONES_PROJ = 42,
    NPC_DARK_DULL_BONES = 43,
    NPC_DARK_DULL_BONES_PROJ = 44,
    NPC_HAMMER_BRO = 45,
    NPC_HAMMER_BRO_PROJ = 46,
    NPC_FLIP_HAMMER_BRO = 47,
    NPC_FLIP_HAMMER_BRO_PROJ = 48,
    NPC_DARK_HAMMER_BRO = 49,
    NPC_DARK_HAMMER_BRO_PROJ = 50,
    NPC_BOOMERANG_BRO = 51,
    NPC_BOOMERANG_BRO_PROJ = 52,
    NPC_FLIP_BOOMERANG_BRO = 53,
    NPC_FLIP_BOOMERANG_BRO_PROJ = 54,
    NPC_DARK_BOOMERANG_BRO = 55,
    NPC_DARK_BOOMERANG_BRO_PROJ = 56,
    NPC_FIRE_BRO = 57,
    NPC_FIRE_BRO_PROJ = 58,
    NPC_FLIP_FIRE_BRO = 59,
    NPC_FLIP_FIRE_BRO_PROJ = 60,
    NPC_DARK_FIRE_BRO = 61,
    NPC_DARK_FIRE_BRO_PROJ = 62,
    NPC_MAGIKOOPA = 63,
    NPC_BROOM_MAGIKOOPA = 64,
    NPC_MAGIKOOPA_PROJ = 65,
    NPC_DARK_MAGIKOOPA = 66,
    NPC_DARK_BROOM_MAGIKOOPA = 67,
    NPC_DARK_MAGIKOOPA_PROJ = 68,
    NPC_KOOPA_STRIKER = 69,
    NPC_KOOPA_STRIKER_PROJ = 70,
    NPC_TOOPA_STRIKER = 71,
    NPC_TOOPA_STRIKER_PROJ = 72,
    NPC_SOOPA_STRIKER = 73,
    NPC_SOOPA_STRIKER_PROJ = 74,
    NPC_DARK_STRIKER = 75,
    NPC_DARK_STRIKER_PROJ = 76,
    NPC_PIRANHA_PLANT = 77,
    NPC_POISON_PIRANHA = 78,
    NPC_POISON_PIRANHA_BREATH = 79,
    NPC_FROST_PIRANHA = 80,
    NPC_FROST_PIRANHA_BREATH = 81,
    NPC_BULLET_BILL = 82,
    NPC_BILL_BLASTER = 83,
    NPC_BOO = 84,
    NPC_DARK_BOO = 85,
    NPC_DARK_DARK_BOO = 86,
    NPC_ATOMIC_BOO = 87,
    NPC_GREEN_CHEEP_CHEEP = 88,
    NPC_RED_CHEEP_CHEEP = 89,
    NPC_FLIP_GREEN_CHEEP_CHEEP = 90,
    NPC_BLOOPER = 91,
    NPC_FLIP_BLOOPER = 92,
    NPC_BITTACUDA = 93,
    NPC_CLUBBA = 94,
    NPC_DARK_CLUBBA = 95,
    NPC_FUZZY = 96,
    NPC_PINK_FUZZY = 97,
    NPC_DARK_FUZZY = 98,
    NPC_BALD_CLEFT = 99,
    NPC_MOON_CLEFT = 100,
    NPC_DARK_CLEFT = 101,
    NPC_POKEY = 102,
    NPC_POKEY_PROJ = 103,
    NPC_POISON_POKEY = 104,
    NPC_POISON_POKEY_PROJ = 105,
    NPC_DARK_POKEY = 106,
    NPC_DARK_POKEY_PROJ = 107,
    NPC_SWOOPER = 108,
    NPC_RUFF_PUFF = 109,
    NPC_RUFF_PUFF_PROJ = 110,
    NPC_DARK_RUFF_PUFF = 111,
    NPC_DARK_RUFF_PUFF_PROJ = 112,
    NPC_SPANIA = 113,
    NPC_DARK_SPANIA = 114,
    NPC_CRAZEE_DAYZEE = 115,
    NPC_CRAZEE_DAYZEE_PROJ = 116,
    NPC_AMAZY_DAYZEE = 117,
    NPC_AMAZY_DAYZEE_PROJ = 118,
    NPC_DARK_DAYZEE = 119,
    NPC_DARK_DAYZEE_PROJ = 120,
    NPC_LAVA_BUBBLE = 121,
    NPC_CHAIN_CHOMP = 122,
    NPC_RED_CHOMP = 123,
    NPC_DARK_CHOMP = 124,
    NPC_SQUIGLET = 125,
    NPC_SQUIG = 126,
    NPC_SQUIG_PROJ = 127,
    NPC_SQUOG = 128,
    NPC_SQUOG_PROJ = 129,
    NPC_SQUOINKER = 130,
    NPC_SQUOINKER_PROJ = 131,
    NPC_DARK_SQUIGLET = 132,
    NPC_DARK_SQUIGLET_PROJ = 133,
    NPC_SPROING_OING = 134,
    NPC_MINI_SPROING = 135,
    NPC_BOING_OING = 136,
    NPC_MINI_BOING = 137,
    NPC_ZOING_OING = 138,
    NPC_MINI_ZOING = 139,
    NPC_DARK_SPROING_OING = 140,
    NPC_DARK_MINI_SPROING = 141,
    NPC_BOOMBOXER = 142,
    NPC_BOOMBOXER_PROJ = 143,
    NPC_BEEPBOXER = 144,
    NPC_BEEPBOXER_PROJ = 145,
    NPC_BLASTBOXER = 146,
    NPC_BLASTBOXER_PROJ = 147,
    NPC_DARK_BOOMBOXER = 148,
    NPC_DARK_BOOMBOXER_PROJ = 149,
    NPC_MISTER_I = 150,
    NPC_MISTER_I_PROJ = 151,
    NPC_RED_I = 152,
    NPC_RED_I_PROJ = 153,
    NPC_DARK_I = 154,
    NPC_DARK_I_PROJ = 155,
    NPC_SHLURP = 156,
    NPC_SHLORP = 157,
    NPC_DARK_SHLURP = 158,
    NPC_GROWMEBA = 159,
    NPC_BLOMEBA = 160,
    NPC_CHROMEBA = 161,
    NPC_DARK_GROWMEBA = 162,
    NPC_TILEOID_G = 163,
    NPC_TILEOID_B = 164,
    NPC_TILEOID_R = 165,
    NPC_TILEOID_Y = 166,
    NPC_DARK_TILEOID = 167,
    NPC_JAWBUS = 168,
    NPC_RAWBUS = 169,
    NPC_GAWBUS = 170,
    NPC_DARK_JAWBUS = 171,
    NPC_BIGMEOW = 172,
    NPC_PATROLMEOW = 173,
    NPC_AIRMEOW = 174,
    NPC_SURPRISEMEOW = 175,
    NPC_MEOWBOMB_FRANCIS = 176,
    NPC_MEOWBOMB_SURPRISEMEOW = 177,
    NPC_JELLIEN = 178,
    NPC_FOTON = 179,
    NPC_FOTON_PROJ = 180,
    NPC_WARPID = 181,
    NPC_EELIGON = 182,
    NPC_EELIGON_SEG = 183,
    NPC_HOOLIGON = 184,
    NPC_HOOLIGON_SEG = 185,
    NPC_DARK_EELIGON = 186,
    NPC_DARK_EELIGON_SEG = 187,
    NPC_LONGATOR = 188,
    NPC_LONGADILE = 189,
    NPC_DARK_LONGATOR = 190,
    NPC_CHOPPA = 191,
    NPC_COPTA = 192,
    NPC_DARK_CHOPPA = 193,
    NPC_BARRIBAD = 194,
    NPC_BARRIBAD_PROJ = 195,
    NPC_SOBARRIBAD = 196,
    NPC_SOBARRIBAD_PROJ = 197,
    NPC_DARK_BARRIBAD = 198,
    NPC_DARK_BARRIBAD_PROJ = 199,
    NPC_PIGARITHM = 200,
    NPC_HOGARITHM = 201,
    NPC_DARK_PIGARITHM = 202,
    NPC_FLORO_CRAGNIEN_TRIANGLE = 203,
    NPC_FLORO_CRAGNIEN_CIRCLE = 204,
    NPC_FLORO_SAPIEN_YELLOW = 205,
    NPC_FLORO_SAPIEN_YELLOW_HEAD = 206,
    NPC_FLORO_SAPIEN_PURPLE = 207,
    NPC_FLORO_SAPIEN_PURPLE_HEAD = 208,
    NPC_FLORO_SAPIEN_RED = 209,
    NPC_FLORO_SAPIEN_RED_HEAD = 210,
    NPC_NINJOE = 211,
    NPC_NINJOE_SHURIKEN = 212,
    NPC_NINJOE_BOMB = 213,
    NPC_NINJOHN = 214,
    NPC_NINJOHN_SHURIKEN = 215,
    NPC_NINJOHN_BOMB = 216,
    NPC_NINJERRY = 217,
    NPC_NINJERRY_SHURIKEN = 218,
    NPC_NINJERRY_BOMB = 219,
    NPC_DARK_NINJOE = 220,
    NPC_DARK_NINJOE_SHURIKEN = 221,
    NPC_DARK_NINJOE_BOMB = 222,
    NPC_SKELLOBIT = 223,
    NPC_FLIP_SKELLOBIT = 224,
    NPC_DARK_SKELLOBIT = 225,
    NPC_SPIKY_SKELLOBIT = 226,
    NPC_FLIP_SPIKY_SKELLOBIT = 227,
    NPC_DARK_SPIKY_SKELLOBIT = 228,
    NPC_SKELLOBOMBER_HEAD = 229,
    NPC_FLIP_SKELLOBOMBER_HEAD = 230,
    NPC_SKELLOBOMBER_HEAD_PROJ = 231,
    NPC_SKELLOBOMBER_WITH_SKELLOBAIT = 232,
    NPC_FLIP_SKELLOBOMBER_WITH_SKELLOBAIT = 233,
    NPC_SKELLOBAIT = 234,
    NPC_SPIKY_SKELLOBAIT = 235,
    NPC_SKELLOBAIT_BREATH = 236,
    NPC_MAGIBLOT_B = 237,
    NPC_MAGIBLOT_B_PROJ = 238,
    NPC_MAGIBLOT_R = 239,
    NPC_MAGIBLOT_R_RPOJ = 240,
    NPC_MAGIBLOT_Y = 241,
    NPC_MAGIBLOT_Y_PROJ = 242,
    NPC_DARK_MAGIBLOT = 243,
    NPC_DARK_MAGIBLOT_PROJ = 244,
    NPC_CURSYA = 245,
    NPC_BACK_CURSYA = 246,
    NPC_TECH_CURSYA = 247,
    NPC_HEAVY_CURSYA = 248,
    NPC_REVERSYA_CURSYA = 249,
    NPC_DARK_CURSYA = 250,
    NPC_DARK_TECH_CURSYA = 251,
    NPC_DARK_HEAVY_CURSYA = 252,
    NPC_DARK_REVERSYA_CURSYA = 253,
    NPC_MEGABITE = 254,
    NPC_GIGABITE = 255,
    NPC_DARK_MEGABITE = 256,
    NPC_MUTH = 257,
    NPC_MEGA_MUTH = 258,
    NPC_DARK_MUTH = 259,
    NPC_GNIP_HOWL = 260,
    NPC_GNAW_GROWL = 261,
    NPC_UNDERHAND_TYPE1 = 262,
    NPC_UNDERHAND_TYPE2 = 263,
    NPC_UNDERHAND_TYPE3 = 264,
    NPC_THWOMP = 265,
    NPC_SPINY_TROMP = 266,
    NPC_SPIKY_TROMP = 267,
    NPC_ZOMBIE_SHROOM = 268,
    NPC_GHOUL_SHROOM = 269,
    NPC_OCHUNKS_STG1 = 270,
    NPC_OCHUNKS_STG5_2 = 271,
    NPC_OCHUNKS_STG5_4 = 272,
    NPC_OCHUNKS_STG8 = 273,
    NPC_OCHUNKS_STG5_BLOCK_SMALL = 274,
    NPC_OCHUNKS_STG5_BLOCK_MEDIUM = 275,
    NPC_OCHUNKS_STG5_BLOCK_LARGE = 276,
    NPC_OCHUNKS_STG8_BLOCK_SMALL = 277,
    NPC_OCHUNKS_STG8_BLOCK_MEDIUM = 278,
    NPC_OCHUNKS_STG8_BLOCK_LARGE = 279,
    NPC_MIMI_STG2 = 280,
    NPC_MIMI_STG2_RUBEE = 281,
    NPC_MIMI_STG6 = 282,
    NPC_MIMI_STG6_RUBEE = 283,
    NPC_MIMI_STG8 = 284,
    NPC_MIMI_STG8_RUBEE = 285,
    NPC_DIMENTIO_STG3 = 286,
    NPC_DIMENTIO_STG3_CLONE = 287,
    NPC_DIMENTIO_STG3_MAGIC = 288,
    NPC_DIMENTIO_STG5 = 289,
    NPC_DIMENTIO_STG5_CLONE = 290,
    NPC_DIMENTIO_STG5_MAGIC = 291,
    NPC_DIMENTIO_STG8 = 292,
    NPC_DIMENTIO_STG8_CLONE = 293,
    NPC_DIMENTIO_STG8_MAGIC = 294,
    NPC_MR_L = 295,
    NPC_BROBOT = 296,
    NPC_BROBOT_BIG_MISSILE = 297,
    NPC_BROBOT_EYE_BEAM = 298,
    NPC_BROBOT_SMALL_MISSILE = 299,
    NPC_BROBOT_LTYPE = 300,
    NPC_BROBOT_LTYPE_MUSTACHE = 301,
    NPC_BROBOT_LTYPE_HAND = 302,
    NPC_BROBOT_LTYPE_MISSILE = 303,
    NPC_NASTASIA = 304,
    NPC_COUNT_BLECK = 305,
    NPC_BLECK_SMALL_PORTAL = 306,
    NPC_BLECK_LARGE_PORTAL = 307,
    NPC_BLECK_DUMMY = 308,
    NPC_SUPER_DIMENTIO = 309,
    NPC_SUPER_DIMENTIO_BLOCK = 310,
    NPC_SUPER_DIMENTIO_BLOCK_PROJ = 311,
    NPC_SUPER_DIMENTIO_8BIT_LUIGI = 312,
    NPC_FRACKTAIL = 313,
    NPC_WRACKTAIL = 314,
    NPC_BOWSER_STG3 = 315,
    NPC_BOWSER_STG7 = 316,
    NPC_BIG_BLOOPER = 317,
    NPC_FRANCIS = 318,
    NPC_KING_CROACUS = 319,
    NPC_CROACUS_SEGMENT_PINK = 320,
    NPC_CROACUS_SEGMENT_ORANGE = 321,
    NPC_CROACUS_SEGMENT_BLUE = 322,
    NPC_CROACUS_PROJ = 323,
    NPC_UNDERCHOMP_RED = 324,
    NPC_UNDERCHOMP_BLUE = 325,
    NPC_UNDERCHOMP_YELLOW = 326,
    NPC_BONECHILL = 327,
    NPC_BONECHILL_ICE_BULLET = 328,
    NPC_BONECHILL_ICICLE = 329,
    NPC_DARK_MARIO = 330,
    NPC_DARK_LUIGI = 331,
    NPC_DARK_PEACH = 332,
    NPC_DARK_BOWSER = 333,
    NPC_SHELL_SHOCK_SMALL = 334,
    NPC_SHELL_SHOCK_LARGE = 335,
    NPC_KINKAI = 336,
    NPC_KINKAI3 = 337,
    NPC_CHERBIL = 440,
    NPC_CHERBIL_PROJ = 441,
    NPC_POISON_CHERBIL = 442,
    NPC_POISON_CHERBIL_PROJ = 443,
    NPC_ICE_CHERBIL = 444,
    NPC_ICE_CHERBIL_PROJ = 445,
    NPC_DARK_CHERBIL = 446,
    NPC_DARK_CHERBIL_SLEEP_PROJ = 447,
    NPC_DARK_CHERBIL_ICE_PROJ = 448,
    NPC_DARK_CHERBIL_POISON_PROJ = 449,
    NPC_FRACKLE = 450,
    NPC_WRACKLE = 451,
    NPC_WRACKLE_PROJ = 452,
    NPC_UNUSED_KOOPA_STRIKER = 462,
    NPC_UNUSED_KOOPA_STRIKER_SHELL = 463,
    NPC_UNUSED_GLOOMBA = 464,
    NPC_SHADY_KOOPA = 465,
    NPC_FLIP_SHADY_KOOPA = 466,
    NPC_DARK_SHADY_KOOPA = 467,
    NPC_SHADY_PARATROOPA = 468,
    NPC_FLIP_SHADY_PARATROOPA = 469,
    NPC_FLIP_BUZZY_BEETLE = 470,
    NPC_FLIP_SPIKE_TOP = 471,
    NPC_SPINY_CEILING = 472,
    NPC_GREEN_MAGIKOOPA = 473,
    NPC_GREEN_BROOM_MAGIKOOPA = 474,
    NPC_GREEN_MAGIKOOPA_PROJ = 475,
    NPC_WHITE_MAGIKOOPA = 476,
    NPC_WHITE_BROOM_MAGIKOOPA = 477,
    NPC_WHITE_MAGIKOOPA_PROJ = 478,
    NPC_RED_MAGIKOOPA = 479,
    NPC_RED_BROOM_MAGIKOOPA = 480,
    NPC_RED_MAGIKOOPA_PROJ = 481,
    NPC_PIRANHA_PLANT_UPSIDE_DOWN = 482,
    NPC_POISON_PIRANHA_UPSIDE_DOWN = 483,
    NPC_FROST_PIRANHA_UPSIDE_DOWN = 484,
    NPC_BANDIT = 485,
    NPC_BADGE_BANDIT = 486,
    NPC_BADGE_BANDIT2 = 487,
    NPC_PIDER = 488,
    NPC_PIDER_PROJ = 489,
    NPC_ARANTULA = 490,
    NPC_ARANTULA_PROJ = 491,
    NPC_SWOOPULA = 492,
    NPC_RUFF_PUFF_UNUSED = 493,
    NPC_RUFF_PUFF_UNUSED_PROJ = 494,
    NPC_SPINIA = 495,
    NPC_SPUNIA = 496,
    NPC_DARK_BACK_CURSYA = 497,
    NPC_DARK_ATOMIC_BOO = 498,
    NPC_UNDERCHOMP_RED2 = 499,
    NPC_UNDERCHOMP_BLUE2 = 500,
    NPC_UNDERCHOMP_YELLOW2 = 501,
    NPC_BOMBSHELL_BILL = 502,
    NPC_BOMBSHELL_BILL_BLASTER = 503,
    NPC_GREEN_BOOMBOXER = 504,
    NPC_GREEN_BOOMBOXER_PROJ = 505,
    NPC_PURPLE_MUTH = 506,
    NPC_TEST_GAZIPIO1 = 507,
    NPC_TEST_GAZIPIO2 = 508,
    NPC_TEST_GAZIPIO3 = 509,
    NPC_SPIKE_TOP_UNUSED = 510,
    NPC_BROBOT_LTYPE_HAND2 = 511,
    NPC_BROBOT_LTYPE_HAND3 = 512,
    NPC_BROBOT_LTYPE_FOOT1 = 513,
    NPC_BROBOT_LTYPE_FOOT2 = 514,
    NPC_MONTY_MOLE = 516,
    NPC_MONTY_MOLE_PROJ = 517,
    NPC_DRY_BONES_PARTS = 518,
    NPC_GOOMBA_UNUSED1 = 519,
    NPC_GOOMBA_UNUSED2 = 520,
    NPC_LAVA_BUBBLE_UNUSED1 = 521,
    NPC_WIGGLER_SHORT = 522,
    NPC_WIGGLER_LONG = 523,
    NPC_KOOPA_TROOPA_UNUSED = 524,
    NPC_GOOMBA_UNUSED3 = 525,
    NPC_GOOMBA_UNUSED4 = 526,
    NPC_GOOMBA_UNUSED5 = 527,
    NPC_KAMIKAZE_GOOMBA = 528,
    NPC_DRY_BONES_UNUSED = 529,
    NPC_GOLD_FUZZY = 530,
    NPC_GREEN_FUZZY = 531,
    NPC_SWAMPIRE = 532,
    NPC_EMBER = 533,
    NPC_PHANTOM_EMBER = 534
};

typedef struct
{
/* 0x0 */ u8 type;
/* 0x1 */ s8 defense; // sign-extended by npcGetDefense
/* 0x2 */ u16 flags;
} NPCDefense;
SIZE_ASSERT(NPCDefense, 0x4)

struct _NPCPart;
typedef s32 (NPCCheckFunc)(struct _NPCEntry * npc);
// npcHitMain and npcDamageMario pass the NPC, part and contact position.
typedef void (NPCHitCallback)(struct _NPCEntry * npc, struct _NPCPart * part, Vec3 * pos);
typedef void (NPCBoundsCallback)(struct _NPCEntry * npc, Vec3 * min, Vec3 * max);
typedef s32 (NPCCheckFunc6C8)(struct _NPCEntry * npc, s32 param_2);
typedef void (NPCCallback)(struct _NPCEntry * npc);
typedef void (NPCPartUpdateFunc)(struct _NPCPart * part, Unk);

typedef struct
{
/* 0x0 */ s32 id;
/* 0x4 */ const char * animName;
} NPCTribeAnimDef;
SIZE_ASSERT(NPCTribeAnimDef, 0x8)

typedef enum NPCMoveMode {
    NPC_MOVE_WALK_NO_HIT=0,
    NPC_MOVE_WALK=1,
    NPC_MOVE_STAY_NO_DAMAGE=2,
    NPC_MOVE_SPIN=3,
    NPC_MOVE_GRABBED=4,
    NPC_MOVE_THROWN=5,
    NPC_MOVE_DEATH=6,
    NPC_MOVE_DEATH_3D=7,
    NPC_MOVE_UNK=8,
    NPC_MOVE_BARRY=9
} NPCMoveMode;

typedef struct _NPCAfterimage
{
/* 0x00 */ u16 flags; // 1 active, 2 prevent reuse
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ f32 elapsed;
/* 0x08 */ f32 duration;
/* 0x0C */ s32 poseId;
/* 0x10 */ GXColor color;
/* 0x14 */ Mtx34 transform;
/* 0x44 */ void (*colorCallback)(struct _NPCAfterimage *, GXColor *);
} NPCAfterimage;
SIZE_ASSERT(NPCAfterimage, 0x48)

// npcDispSub calls this after drawing the model.
struct _NPCAnim;
typedef void (NPCDisplayCallback)(struct _NPCEntry * npc, struct _NPCPart * part,
                                  struct _NPCAnim * anim, s32 axisMovementUnit);

typedef struct _NPCAnim
{
/* 0x000 */ s32 m_nPoseId;
/* 0x004 */ char animPoseName[32];
/* 0x024 */ u8 unknown_0x24[0x44 - 0x24];
/* 0x044 */ u32 flags;
/* 0x048 */ NPCTribeAnimDef * tribeAnims;
/* 0x04C */ Vec3 unknown_0x4c;
/* 0x058 */ Vec3 unknown_0x58;
/* 0x064 */ Vec3 unknown_0x64;
/* 0x070 */ Vec3 rotation;
/* 0x07C */ u8 unknown_0x7c[0x84 - 0x7c];
/* 0x084 */ f32 unknown_0x84; // fn_8022ED88 updates this angle with reviseAngle
/* 0x088 */ u8 unknown_0x88[4];
/* 0x08C */ f32 unknown_0x8c; // angle in degrees in fn_801ED0A0
/* 0x090 */ u8 unknown_0x90[4];
/* 0x094 */ Vec3 pivotPoint; // shared by NPC and part pivot commands
/* 0x0A0 */ Vec3 scale;
/* 0x0AC */ Vec3 unknown_0xac;
/* 0x0B8 */ GXColor color;
/* 0x0BC */ u8 unknown_0xbc[4];
/* 0x0C0 */ f32 unknown_0xc0;
/* 0x0C4 */ s32 unknown_0xc4;
/* 0x0C8 */ s32 currentAnim; // value exposed by evt_npc_get_cur_anim
/* 0x0CC */ u8 unknown_0xcc;
/* 0x0CD */ u8 animGroupMask; // pose propagation uses a bitwise intersection
/* 0x0CE */ u8 unknown_0xce[0xd4 - 0xce];
/* 0x0D4 */ Mtx34 transform;
/* 0x104 */ u8 unknown_0x104[0x138 - 0x104];
/* 0x138 */ Vec3 transformPos; // translation copied from the part matrix
/* 0x144 */ u8 unknown_0x144[0x15c - 0x144];
/* 0x15C */ s32 afterimagesEnabled;
/* 0x160 */ f32 afterimageTimer;
/* 0x164 */ f32 afterimageInterval;
/* 0x168 */ f32 afterimageDuration;
/* 0x16C */ NPCAfterimage afterimages[3];
/* 0x244 */ void (*afterimageColorCallback)(NPCAfterimage *, GXColor *);
/* 0x248 */ void (*afterimageCallback)(struct _NPCAnim *, NPCAfterimage *);
/* 0x24C */ f32 unknown_0x24c;
/* 0x250 */ NPCDisplayCallback * displayCallback;
} NPCAnim;
SIZE_ASSERT(NPCAnim, 0x254)
OFFSET_ASSERT(NPCAnim, displayCallback, 0x250)
OFFSET_ASSERT(NPCAnim, unknown_0x58, 0x58)
OFFSET_ASSERT(NPCAnim, color, 0xb8)
OFFSET_ASSERT(NPCAnim, rotation, 0x70)
OFFSET_ASSERT(NPCAnim, unknown_0x84, 0x84)
OFFSET_ASSERT(NPCAnim, unknown_0x8c, 0x8C)
OFFSET_ASSERT(NPCAnim, currentAnim, 0xC8)

typedef struct _NPCPart
{
/* 0x000 */ u16 id;
/* 0x002 */ s16 mode;
/* 0x004 */ s32 minimum_damage;
/* 0x008 */ Vec3 position;
/* 0x014 */ Vec3 ownerPosLastAnimChange;
/* 0x020 */ Vec3 positionDelta;
/* 0x02C */ u32 flag2c;
/* 0x030 */ u32 hitFlags;
/* 0x034 */ u32 unknown_0x34;
/* 0x038 */ u32 flag38;
/* 0x03c */ Vec3 hitboxScale;
/* 0x048 */ s32 axisMovementUnit;
/* 0x04C */ Unk unknown_0x4c;
/* 0x050 */ u8 unknown_0x50[4];
/* 0x054 */ NPCAnim m_Anim;
/* 0x2A8 */ union
    {
        s32 work[16]; // fn_801036A4 checks 0 <= index < 16 before writing
        f32 workF[16]; // fn_8020EABC uses slots 5, 6, 8 and 9 for motion
    };
/* 0x2E8 */ s32 moveResult;
/* 0x2EC */ u8 unknown_0x2ec[4];
/* 0x2F0 */ s64 deltaTicks;
/* 0x2F8 */ s64 lastTicks;
/* 0x300 */ s64 elapsedTicks;
/* 0x308 */ s64 activeTicks;
/* 0x310 */ f32 elapsedSeconds;
/* 0x314 */ f32 activeSeconds;
/* 0x318 */ f32 deltaSeconds;
/* 0x31C */ f32 lastSeconds;
/* 0x320 */ f32 reflectAngle;
/* 0x324 */ f32 moveSpeed;
/* 0x328 */ f32 unknown_0x328;
/* 0x32C */ Vec3 moveDelta;
/* 0x338 */ Vec3 jumpStart;
/* 0x344 */ Vec3 moveTarget;
/* 0x350 */ f32 unknown_0x350;
/* 0x354 */ f32 unknown_0x354;
/* 0x358 */ f32 gravity;
/* 0x35C */ u8 unknown_0x35c[4];
/* 0x360 */ HitObj * moveHit;
/* 0x364 */ u8 unknown_0x364[0x378 - 0x364];
/* 0x378 */ s32 attackPower; // initialised as 1, changed by onSpawnScript if needed
/* 0x37C */ u8 unknown_0x37c[0x384 - 0x37c];
/* 0x384 */ NPCPartUpdateFunc * updateFunc;
/* 0x388 */ struct _NPCEntry * owner;
/* 0x38C */ struct _NPCPart * prevPart;
/* 0x390 */ struct _NPCPart * nextPart;
/* 0x394 */ u8 unknown_0x394[0x398 - 0x394];
} NPCPart;

typedef s32 (NPCCatchFunc)(struct _NPCEntry * npc, NPCPart * part,
                           void ** target, void ** targetPart);
SIZE_ASSERT(NPCPart, 0x398)
OFFSET_ASSERT(NPCPart, work, 0x2A8)
OFFSET_ASSERT(NPCPart, deltaTicks, 0x2F0)
OFFSET_ASSERT(NPCPart, elapsedTicks, 0x300)
OFFSET_ASSERT(NPCPart, deltaSeconds, 0x318)
OFFSET_ASSERT(NPCPart, workF, 0x2A8)

typedef struct
{
/* 0x00 */ u16 id;
/* 0x02 */ s16 mode;
/* 0x04 */ s32 minimum_damage;
/* 0x08 */ Vec3 position;
/* 0x14 */ u32 flag14;
/* 0x18 */ u32 hitFlags;
/* 0x1C */ Vec3 hitboxScale;
/* 0x28 */ NPCDefense * defenses;
/* 0x2C */ Unk * unknown_0x2c;
/* 0x30 */ NPCPartUpdateFunc * updateFunc;
/* 0x34 */ const char * animPoseName;
/* 0x38 */ NPCTribeAnimDef * animDefs;
/* 0x3C */ Vec3 positionDelta;
} NPCPartDef;
SIZE_ASSERT(NPCPartDef, 0x48)

typedef struct
{
/* 0x0 */ s32 itemId;
/* 0x4 */ s32 chance;
} NPCDropItem;
SIZE_ASSERT(NPCDropItem, 0x8)

typedef struct
{
/* 0x00 */ const char * animPoseName;
/* 0x04 */ NPCTribeAnimDef * animDefs; // list terminated by one with id -1
/* 0x08 */ s32 catchCardItemId;
/* 0x0C */ s16 catchCardDefense;
/* 0x0E */ s16 height; // y
/* 0x10 */ s16 width; // x
/* 0x12 */ s16 length; // z
/* 0x14 */ s16 unknown_0x14; // property 33 in fn_801049D4
/* 0x16 */ s16 unknown_0x16; // property 34 in fn_801049D4
/* 0x18 */ u8 maxHp;
/* 0x19 */ u8 partsCount;
/* 0x1A */ // padding 0x1a-1b
/* 0x1C */ NPCPartDef * partsList; // partsCount length
/* 0x20 */ const char * powBlockDeathSfx;
/* 0x24 */ const char * bowserFireDeathSfx;
/* 0x28 */ const char * boomerDeathSfx;
/* 0x2c */ const char * barryDeathSfx;
/* 0x30 */ const char * unused_sfx;
/* 0x34 */ const char * fireBurstDeathSfx;
/* 0x38 */ s16 killXp;
/* 0x3a */ s16 hitXp;
/* 0x3c */ s16 stylishXp;
/* 0x3e */ s16 stopWatchStunTime;
/* 0x40 */ s16 sleepySheepStunTime;
/* 0x42 */ s16 iceStormStunTime;
/* 0x44 */ s16 voltShroomStunTime;
/* 0x46 */ u16 coinDropChance; // chance of dropping any coins at all, percentage
/* 0x48 */ u16 coinDropBaseCount; // minimum amount of coins to drop, if any are dropping
/* 0x4A */ u16 coinDropExtraChance; // chance for each extra coin to drop, percentage
/* 0x4C */ u16 coinDropExtraMax; // maximum amount of extra coins to drop on top of base count
/* 0x4E */ u16 dropItemChance; // chance of dropping any item, percentage
/* 0x50 */ NPCDropItem * dropItemList; // terminated by an entry with id 0
/* 0x54 */ s32 unknown_0x54; // Sets a value in npcEntry which is unused
/* 0x58 */ f32 bounceEjection;
/* 0x5c */ f32 jumpEjection;
/* 0x60 */ f32 unk_float;
/* 0x64 */ u8 attackStrength; // only used for the tattle and turn-based combat, doesn't affect normal damage
/* 0x65 */ u8 padding_0x65[0x68 - 0x65]; // padding
} NPCTribe;
SIZE_ASSERT(NPCTribe, 0x68)

typedef struct
{
/* 0x00 */ u8 unknown_0x0[0x20];
/* 0x20 */ u8 mode;
/* 0x21 */ u8 state;
/* 0x22 */ u8 unknown_0x22[2];
/* 0x24 */ u32 player;
/* 0x28 */ const char * firstSound;
/* 0x2C */ const char * secondSound;
/* 0x30 */ f32 delay;
/* 0x34 */ f32 firstInterval;
/* 0x38 */ f32 secondInterval;
/* 0x3C */ const char * sound;
/* 0x40 */ const char * landingSound;
/* 0x44 */ f32 elapsed;
} NPCMoveSound;
SIZE_ASSERT(NPCMoveSound, 0x48)

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ f32 stunTime;
/* 0x08 */ f32 elapsed;
/* 0x0C */ f32 recoveryTime;
/* 0x10 */ f32 speed;
/* 0x14 */ f32 angle;
} NPCFleepState;
SIZE_ASSERT(NPCFleepState, 0x18)

// Song of a Dayzee
typedef struct
{
/* 0x00 */ struct _EffEntry * effect;
/* 0x04 */ s32 unknown_0x4; // 1 ends the song
/* 0x08 */ f32 hitboxScaleX; // saved values of part 1
/* 0x0C */ f32 hitboxScaleY;
/* 0x10 */ s32 soundActive;
/* 0x14 */ s32 soundId;
/* 0x18 */ s32 started;
/* 0x1C */ Vec3 offset; // from the start position
/* 0x28 */ f32 distance;
/* 0x2C */ f32 angle; // in degrees
/* 0x30 */ f32 unknown_0x30; // 1 once the last second has begun
} NpcDayzeeSongWork;
SIZE_ASSERT(NpcDayzeeSongWork, 0x34)
OFFSET_ASSERT(NpcDayzeeSongWork, offset, 0x1C)
OFFSET_ASSERT(NpcDayzeeSongWork, angle, 0x2C)

typedef struct _NPCEntry
{
/* 0x000 */ s32 id;
/* 0x004 */ s32 setupFileIndex; // 1-based index, 0 if not spawned from a setup file
    /*
        0x1 is active
        Others unknown
    */
/* 0x008 */ u32 flag8;
/* 0x00C */ u32 flagC;
/* 0x010 */ u32 flag10;
/* 0x014 */ s32 attackedDamageType; // clears after a few frames & copies to below field
/* 0x018 */ s32 lastAttackedDamageType;
/* 0x01C */ s32 unknown_0x1c; // 8 suppresses the event drop item result
/* 0x020 */ struct _NPCEntry * attacker;
/* 0x024 */ char name[32]; // name of this instance, npc_XXXXXXXX for template-spawned ones
                           // where XXXXXXXX is id in hex
/* 0x044 */ NPCAnim m_Anim;
/* 0x298 */ s32 cameraId;
/* 0x29C */ s32 offscreenId;
/* 0x2A0 */ Vec3 position;
/* 0x2AC */ Vec3 grabPosition;
/* 0x2B8 */ s32 grabbedPartId;
/* 0x2BC */ Vec3 unknown_0x2bc;
/* 0x2C8 */ Vec3 unknown_0x2c8;
/* 0x2D4 */ Vec3 unknown_0x2d4;
/* 0x2E0 */ Vec3 unknown_0x2e0;
/* 0x2EC */ s32 flippedTo3d;
/* 0x2F0 */ u8 unknown_0x2f0[0x2f4 - 0x2f0];
/* 0x2F4 */ s32 unknown_0x2f4;
/* 0x2F8 */ NPCMoveMode moveMode;
/* 0x2FC */ NPCMoveMode previousMoveMode;
/* 0x300 */ s32 unknown_0x300;
/* 0x304 */ u8 unknown_0x304[4];
/* 0x308 */ f32 unknown_0x308;
/* 0x30C */ s32 unknown_0x30c; // 0 for Mario, 1 for a Pal Pill, 2 for an NPC
/* 0x310 */ void * unknown_0x310; // MarioWork, MotionEntry or NPCEntry, selected by unknown_0x30c
/* 0x314 */ s32 unknown_0x314;
/* 0x318 */ struct _EffEntry * unknown_0x318; // effSoftDelete in fn_80203670 and fn_802037C8
/* 0x31C */ s32 unknown_0x31c; // incremented alongside the XP total in npcTakeDamage
/* 0x320 */ s32 unknown_0x320; // npcTakeDamage adds the defeated tribe's killXp
/* 0x324 */ s32 unknown_0x324; // incremented and tested against 3 in fn_80203FD0
/* 0x328 */ u8 unknown_0x328[4];
/* 0x32C */ Unk unknown_0x32c;
/* 0x330 */ u8 unknown_0x330[4];
/* 0x334 */ s32 unknown_0x334;
/* 0x338 */ s32 unknown_0x338;
/* 0x33C */ s32 unknown_0x33c;
/* 0x340 */ s32 unknown_0x340;
/* 0x344 */ u8 unknown_0x344[4];
/* 0x348 */ EvtScriptCode * templateInitScript; // initScript from spawning SetupEnemyTemplate
                                                // (unknown for non-templated NPCs)
/* 0x34C */ EvtScriptCode * script16;
/* 0x350 */ EvtScriptCode * script11;
/* 0x354 */ EvtScriptCode * script12;
/* 0x358 */ EvtScriptCode * script13;
/* 0x35C */ u32 unknown_0x35c;
/* 0x360 */ EvtScriptCode * templateMoveScript; // moveScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x364 */ EvtScriptCode * templateOnHitScript; // onHitScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x368 */ EvtScriptCode * templatePickupScript; // pickupScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x36C */ EvtScriptCode * templateThrowScript; // throwScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x370 */ EvtScriptCode * templateKouraKickScript; // kouraKickScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x374 */ EvtScriptCode * templateDeathScript; // deathScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x378 */ EvtScriptCode * templateAtkScript; // atkScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x37C */ EvtScriptCode * templateMiscScript; // miscScript from spawning SetupEnemyTemplate4
                                                // (unknown for non-templated NPCs)
/* 0x380 */ EvtScriptCode * unknown_0x380;
/* 0x384 */ u8 unknown_0x384[4];
/* 0x388 */ Unk unknown_0x388;
/* 0x38C */ s32 unknown_0x38c;
/* 0x390 */ s32 onSpawnEvtId; // id of the EvtEntry running a templated npc's onSpawn scripts
                              // (unknown for non-templated NPCs)
/* 0x394 */ s32 unkEvtId;
/* 0x398 */ u32 flags_398;
/* 0x39C */ f32 tribeScaleY; // field 0xe of spawning NPCTribe cast to float
/* 0x3A0 */ f32 tribeScaleX; // field 0x10 of spawning NPCTribe cast to float
/* 0x3A4 */ f32 tribeScaleZ; // NPCTribe field 0x12 converted to float. Its meaning is uncertain.
/* 0x3A8 */ u8 unknown_0x3a8[0x3ac - 0x3a8];
/* 0x3AC */ f32 unknown_0x3ac;
/* 0x3B0 */ u8 unknown_0x3b0[4];
/* 0x3B4 */ f32 moveAngle;
/* 0x3B8 */ f32 moveSpeed;
/* 0x3BC */ f32 unknown_0x3bc;
/* 0x3C0 */ f32 unknown_0x3c0;
/* 0x3C4 */ f32 flipAngle; // 0 in 2D and 270 in 3D when finished
/* 0x3C8 */ f32 unknown_0x3c8;
/* 0x3CC */ s32 unknown_0x3cc; // must be zero for npcCheckFlipFinished
/* 0x3D0 */ f32 unknown_0x3d0; // 0 to 1 during the first stage of a flip
/* 0x3D4 */ f32 unknown_0x3d4;
/* 0x3D8 */ f32 flipStartElapsed; // accumulated seconds
/* 0x3DC */ f32 flipTime;
/* 0x3E0 */ f32 flipDuration;
/* 0x3E4 */ u32 unknown_0x3e4;
/* 0x3E8 */ f32 spinMoveAngle;
/* 0x3EC */ f32 spinEffectTime;
/* 0x3F0 */ Vec3 moveDelta;
/* 0x3FC */ Vec3 hitDelta;
/* 0x408 */ HitObj * unknown_0x408;
/* 0x40C */ HitObj * unknown_0x40c;
/* 0x410 */ u32 unknown_0x410;
/* 0x414 */ u8 unknown_0x414[4];
/* 0x418 */ s64 unknown_0x418;
/* 0x420 */ f32 unknown_0x420;
/* 0x424 */ u8 unknown_0x424[0x428 - 0x424];
/* 0x428 */ s64 elapsedTicks;
/* 0x430 */ s64 deltaTicks;
/* 0x438 */ s64 hitTime;
/* 0x440 */ f32 moveElapsed;
/* 0x444 */ f32 deltaSeconds; // shared by NPC waits and afterimages
/* 0x448 */ f32 lastSeconds;
    // fn_801AE5E4 advances four clocks by deltaSeconds and clamps each to its duration.
/* 0x44C */ f32 timerElapsed[4];
/* 0x45C */ f32 timerDuration[4];
    /*
        0x80000000 is frozen
        0x40000 is on different pane to Mario
        0x20000 is hidden & frozen
    */
/* 0x46C */ u32 flag46C;
/* 0x470 */ f32 gravity;
/* 0x474 */ f32 unknown_0x474;
/* 0x478 */ u32 tribeField0x54; // field 0x54 of spawning NPCTribe, tested by fn_801CD74C
/* 0x47C */ Vec3 jumpStart; // Saved position for evt_npc_jump_to
/* 0x488 */ Vec3 moveTarget;
/* 0x494 */ f32 moveDuration;
/* 0x498 */ f32 unknown_0x498;
/* 0x49C */ s32 tribeId; // id of the NPCTribe this NPC was spawned with
/* 0x4A0 */ s32 tribeId2; // Appears to duplicate tribeId
/* 0x4A4 */ f32 unknown_0x4a4;
/* 0x4A8 */ f32 unknown_0x4a8;
/* 0x4AC */ s32 unknown_0x4ac;
/* 0x4B0 */ f32 spinAngle;
/* 0x4B4 */ f32 spinRate;
/* 0x4B8 */ f32 unknown_0x4b8; // fn_80203FF0 stores 180.0f
/* 0x4BC */ f32 unknown_0x4bc;
/* 0x4C0 */ s32 hitNpcIds[4]; // type 4 records distinct target IDs
/* 0x4D0 */ f32 unknown_0x4d0;
/* 0x4D4 */ NPCFleepState fleep;
/* 0x4EC */ u32 maxHp; // copied from spawning NPCTribe, 1 for NPCs not spawned by tribe
/* 0x4F0 */ u32 hp; // copied from spawning NPCTribe, 1 for NPCs not spawned by tribe
/* 0x4F4 */ s32 hitPower;
/* 0x4F8 */ s32 hitPartId;
/* 0x4FC */ u32 hitFlags;
/* 0x500 */ u8 unknown_0x500[8];
/* 0x508 */ s32 axisMovementUnit;
/* 0x4F4 */ u8 unknown_0x50c[0x510 - 0x50c];
// NPC-specific views of the work slots. The projectile angles are copied
// directly from the parent and consumed as floats by the movement event.
/* 0x510 */ union
    {
        s32 unitWork[16];
        f32 unitWorkF[16];
        NpcDayzeeSongWork dayzeeSong;
        struct
        {
            s32 direction;
            f32 angleX;
            f32 angleY;
        } projectile;
        struct
        {
            s32 unknown_0x0;
            f32 unknown_0x4;
            f32 unknown_0x8;
            s32 unknown_0xc[3];
            f32 angles[6];
            s32 evtId;
        } misterI;
        struct
        {
            s32 unknown_0x0[2];
            s32 ids[7];
            s32 count;
            Vec3 origin;
        } boomboxer;
    };
/* 0x550 */ Vec3 unknown_0x550; // attack check rotates these bounds with gravity
/* 0x55C */ Vec3 unknown_0x55c; // misc script check uses unrotated bounds
/* 0x568 */ s32 moveResult;
/* 0x56C */ u8 unknown_0x56c[0x574 - 0x56c];
/* 0x574 */ s32 dropItemId; // id of the item this npc would drop if killed (determined on spawn)
/* 0x578 */ f32 unknown_0x578;
/* 0x57C */ u32 templateField0x5C; // field 0x5c of spawning SetupEnemyTemplate
                                   // (unknown for non-templated NPCs)
/* 0x580 */ u32 templateField0x60; // field 0x60 of spawning SetupEnemyTemplate
                                   // (unknown for non-templated NPCs)
/* 0x584 */ u32 templateField0x64; // field 0x64 of spawning SetupEnemyTemplate
                                   // (unknown for non-templated NPCs)
/* 0x588 */ f32 unknown_0x588;
/* 0x58C */ s32 unknown_0x58c;
/* 0x590 */ s32 unknown_0x590;
/* 0x594 */ u8 unknown_0x594[4];
/* 0x598 */ u32 unknown_0x598;
/* 0x59C */ s32 unknown_0x59c;
/* 0x5A0 */ f32 unknown_0x5a0;
/* 0x5A4 */ s32 unknown_0x5a4;
/* 0x5A8 */ f32 unknown_0x5a8;
/* 0x5AC */ NPCMoveSound moveSound;
/* 0x5F4 */ f32 unknown_0x5f4;
/* 0x5F8 */ s32 unknown_0x5f8;
/* 0x5FC */ u8 unknown_0x5fc[0x614 - 0x5fc];
/* 0x614 */ f32 unknown_0x614;
/* 0x618 */ f32 gravRotation; // degrees anti-clockwise about the z-axis
/* 0x61C */ u8 unknown_0x61c[4];
/* 0x620 */ s32 unknown_0x620;
/* 0x624 */ f32 stunTime;
/* 0x628 */ struct _EffEntry * stunEffect;
/* 0x62C */ s32 shakeFrames;
/* 0x630 */ f32 unknown_0x630;
/* 0x634 */ f32 unknown_0x634;
/* 0x638 */ f32 unknown_0x638;
/* 0x63C */ f32 fireImmunityTime; // Won't register hits from Bowser's fire for this # of seconds (usually set to 1.0)
/* 0x640 */ f32 unknown_0x640;
/* 0x644 */ u8 unknown_0x644[0x650 - 0x644];
/* 0x650 */ f32 timeScale;
/* 0x654 */ u32 unknown_0x654;
/* 0x658 */ f32 alphaScale; // npcDispSub scales the part alpha by this value
/* 0x65C */ Vec3 hitDirection65c;
/* 0x668 */ f32 hitTimer668;
/* 0x66C */ NPCHitCallback * unknown_0x66c;
/* 0x670 */ NPCCallback * unknown_0x670;
/* 0x674 */ Vec3 hitDirection674;
/* 0x680 */ f32 hitTimer680;
/* 0x684 */ NPCHitCallback * unknown_0x684;
/* 0x688 */ NPCCallback * unknown_0x688;
/* 0x68C */ Vec3 hitDirection68c;
/* 0x698 */ f32 hitTimer698;
/* 0x69C */ NPCHitCallback * unknown_0x69c;
/* 0x6A0 */ NPCCallback * unknown_0x6a0;
/* 0x6A4 */ NPCCheckFunc * unknown_0x6a4;
/* 0x6A8 */ NPCCheckFunc * unknown_0x6a8;
/* 0x6AC */ NPCCallback * unknown_0x6ac;
/* 0x6B0 */ Unk unknown_0x6b0;
/* 0x6B4 */ NPCBoundsCallback * unknown_0x6b4; // adjusts the bounds used by Thoreau
/* 0x6B8 */ Unk unknown_0x6b8;
/* 0x6BC */ NPCCatchFunc * unknown_0x6bc;
/* 0x6C0 */ void (*spinCallback)(struct _NPCEntry *, s32);
/* 0x6C4 */ NPCCheckFunc * unknown_0x6c4;
/* 0x6C8 */ NPCCheckFunc6C8 * unknown_0x6c8;
/* 0x6CC */ Unk unknown_0x6cc;
/* 0x6D0 */ HitFilterCallback * hitFilter;
/* 0x6D4 */ NPCCallback * unknown_0x6d4;
/* 0x6D8 */ NPCCallback * unknown_0x6d8;
/* 0x6DC */ Unk unknown_0x6dc;
/* 0x6E0 */ const char * unkShellSfx;
/* 0x6E4 */ s32 unknown_0x6e4;
/* 0x6E8 */ u8 unknown_0x6e8[0x6f4 - 0x6e8];
/* 0x6F4 */ Unk unknown_0x6f4;
/* 0x6F8 */ f32 unknown_0x6f8;
/* 0x6FC */ f32 unknown_0x6fc;
/* 0x700 */ f32 unknown_0x700;
/* 0x704 */ u8 unknown_0x704;
/* 0x705 */ u8 unknown_0x705;
/* 0x706 */ u8 unknown_0x706[0x710 - 0x706];
/* 0x710 */ Unk unknown_0x710; // tested against zero in fn_80203860
/* 0x714 */ NPCPart * parts; // made from tribe's NPCPartDef list, linked list
/* 0x718 */ EvtScriptCode * templateField0x58; // field 0x58 from spawning SetupEnemyTemplate (unknown for non-templated NPCs)
/* 0x71C */ struct _NPCEntry * attacker18;
/* 0x720 */ struct _NPCEntry * attacker19;
/* 0x724 */ struct _NPCEntry * unknown_0x724; // tribe check in fn_80202584
/* 0x728 */ u8 unknown_0x728[0x730 - 0x728];
/* 0x730 */ _NPCEntry * master;
/* 0x734 */ _NPCEntry * slaves[4];
/* 0x744 */ u8 unknown_0x744[0x748 - 0x744];
} NPCEntry;
SIZE_ASSERT(NPCEntry, 0x748)
OFFSET_ASSERT(NPCEntry, unknown_0x334, 0x334)
OFFSET_ASSERT(NPCEntry, elapsedTicks, 0x428)
OFFSET_ASSERT(NPCEntry, deltaTicks, 0x430)
OFFSET_ASSERT(NPCEntry, timerElapsed[0], 0x44C)
OFFSET_ASSERT(NPCEntry, timerElapsed[3], 0x458)
OFFSET_ASSERT(NPCEntry, timerDuration[3], 0x468)
OFFSET_ASSERT(NPCEntry, timerElapsed[1], 0x450)
OFFSET_ASSERT(NPCEntry, timerElapsed[2], 0x454)
OFFSET_ASSERT(NPCEntry, timerDuration[0], 0x45C)
OFFSET_ASSERT(NPCEntry, timerDuration[1], 0x460)
OFFSET_ASSERT(NPCEntry, timerDuration[2], 0x464)
OFFSET_ASSERT(NPCEntry, unitWork, 0x510)
OFFSET_ASSERT(NPCEntry, unitWorkF, 0x510)
OFFSET_ASSERT(NPCEntry, projectile.angleX, 0x514)
OFFSET_ASSERT(NPCEntry, projectile.angleY, 0x518)
OFFSET_ASSERT(NPCEntry, misterI.angles, 0x528)
OFFSET_ASSERT(NPCEntry, misterI.evtId, 0x540)
OFFSET_ASSERT(NPCEntry, boomboxer.ids, 0x518)
OFFSET_ASSERT(NPCEntry, boomboxer.count, 0x534)
OFFSET_ASSERT(NPCEntry, boomboxer.origin, 0x538)
OFFSET_ASSERT(NPCEntry, unknown_0x550, 0x550)
OFFSET_ASSERT(NPCEntry, unknown_0x578, 0x578)
OFFSET_ASSERT(NPCEntry, stunEffect, 0x628)
OFFSET_ASSERT(NPCEntry, m_Anim, 0x44)
OFFSET_ASSERT(NPCEntry, flippedTo3d, 0x2EC)
OFFSET_ASSERT(NPCEntry, flipAngle, 0x3C4)
OFFSET_ASSERT(NPCEntry, unknown_0x318, 0x318)
OFFSET_ASSERT(NPCEntry, alphaScale, 0x658)
OFFSET_ASSERT(NPCEntry, unknown_0x324, 0x324)
OFFSET_ASSERT(NPCEntry, unknown_0x4b8, 0x4B8)
OFFSET_ASSERT(NPCEntry, unknown_0x710, 0x710)
OFFSET_ASSERT(NPCEntry, unknown_0x724, 0x724)
OFFSET_ASSERT(NPCEntry, hp, 0x4F0)
OFFSET_ASSERT(NPCEntry, dropItemId, 0x574)
OFFSET_ASSERT(NPCEntry, shakeFrames, 0x62C)
OFFSET_ASSERT(NPCEntry, unknown_0x66c, 0x66C)
OFFSET_ASSERT(NPCEntry, unknown_0x684, 0x684)
OFFSET_ASSERT(NPCEntry, unknown_0x69c, 0x69C)
OFFSET_ASSERT(NPCEntry, unknown_0x6c8, 0x6C8)
OFFSET_ASSERT(NPCEntry, unknown_0x6d8, 0x6D8)

// Allocated by fn_802235E4, one entry per child in each array
typedef struct
{
/* 0x00 */ s32 unknown_0x0[3];
/* 0x0C */ s32 unknown_0xc[3];
/* 0x18 */ s32 unknown_0x18[3];
/* 0x24 */ s32 childIds[3];
/* 0x30 */ u8 unknown_0x30[0x3C - 0x30];
/* 0x3C */ Vec3 origin;
/* 0x48 */ f32 angleA;
/* 0x4C */ f32 angleB;
/* 0x50 */ s32 allSlotsMarked;
} NpcWork2235E4;
SIZE_ASSERT(NpcWork2235E4, 0x54)
OFFSET_ASSERT(NpcWork2235E4, origin, 0x3C)
OFFSET_ASSERT(NpcWork2235E4, angleA, 0x48)
OFFSET_ASSERT(NpcWork2235E4, angleB, 0x4C)
OFFSET_ASSERT(NpcWork2235E4, allSlotsMarked, 0x50)

#if defined(SPM_US0)
USING(wii::os::OSTime)

#define NPC_TIMER_MAX 20

// US0 timer update and display both step by 0x58 from NPCWork + 0x48.
typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ u8 unknown_0x4[4];
/* 0x08 */ char text[12];
/* 0x14 */ Vec3 position;
/* 0x20 */ Vec3 scale;
/* 0x2C */ u8 unknown_0x2c[4];
/* 0x30 */ OSTime delta;
/* 0x38 */ OSTime lastTime;
/* 0x40 */ OSTime elapsed;
/* 0x48 */ f32 elapsedMs;
/* 0x4C */ GXColor color;
/* 0x50 */ s32 unknown_0x50;
/* 0x54 */ u8 unknown_0x54[4];
} NPCTimer;
SIZE_ASSERT(NPCTimer, 0x58)
OFFSET_ASSERT(NPCTimer, delta, 0x30)
OFFSET_ASSERT(NPCTimer, color, 0x4C)
#endif

typedef struct
{
    /*
        0x1 is freeze all NPCs
    */
/* 0x000 */ u32 flag;
/* 0x004 */ s32 num;
/* 0x008 */ NPCEntry * entries;
/* 0x00C */ BOOL perspective; // npcMain tests CAM_ID_3D projection type before collision checks
/* 0x010 */ s32 unknown_0x10;
/* 0x014 */ s32 nextTemplateNpcId;
/* 0x018 */ Unk * setupFile; // always updated to be v6 on load
/* 0x01C */ u8 unknown_0x1c[0x30 - 0x1c];
/* 0x030 */ s32 unknown_0x30;
/* 0x034 */ s32 unknown_0x34;
/* 0x038 */ u32 unknown_0x38;
/* 0x03C */ u32 unknown_0x3c;
/* 0x040 */ u32 unknown_0x40;
/* 0x044 */ u32 unknown_0x44;
#if defined(SPM_US0)
/* 0x048 */ NPCTimer timers[NPC_TIMER_MAX];
#else
/* 0x048 */ u8 unknown_0x48[0x728 - 0x48];
#endif
/* 0x728 */ union
            {
                u8 unknown_0x728[0x400]; // saved by nandmgr
                struct
                {
                    u8 unknown_0x0[8];
                    u32 flags[0x3f8 / sizeof(u32)]; // indexed by setup ID in fn_80232F64
                } setup;
            };
/* 0xB28 */ u8 unknown_0xb28[0xb38 - 0xb28];
/* 0xB38 */ f32 unknown_0xb38; // 0.6 on init, 0.3 on reset
/* 0xB3C */ f32 unknown_0xb3c[3];
} NPCWork;
SIZE_ASSERT(NPCWork, 0xb48)
OFFSET_ASSERT(NPCWork, setup.flags, 0x730)

DECOMP_STATIC(NPCWork npcdrv_work)
DECOMP_STATIC(NPCWork * npcdrv_wp)

typedef bool (EnemyCanSpawnFunction)();

typedef struct
{
/* 0x0 */ s32 type;
/* 0x4 */ void *value;
} NPCEntryUnkDef;
SIZE_ASSERT(NPCEntryUnkDef, 0x8)

typedef struct
{
/* 0x00 */ u8 unknown_0x0;
/* 0x01 */ u8 unknown_0x1;
/* 0x02 */ u8 unknown_0x2;
/* 0x03 */ u8 unknown_0x3;
/* 0x04 */ s32 instanceId; // left blank to be copied from SetupEnemy
/* 0x08 */ u32 unknown_0x8;
/* 0x0C */ EnemyCanSpawnFunction * canSpawnFunction;
/* 0x10 */ u8 unknown_0x10[0x14 - 0x10];
/* 0x14 */ s32 tribeId;
/* 0x18 */ const char * instanceName; // overrides instanceName of NPC spawned if not null
/* 0x1C */ const char * japaneseName; // unused debug information?
/* 0x20 */ Vec3 pos; // left blank to be copied from SetupEnemy
/* 0x2C */ u32 flags; // ORd with NPCEntry's flags after spawning
/* 0x30 */ EvtScriptCode * onSpawnScript;
/* 0x34 */ EvtScriptCode * initScript;
/* 0x38 */ EvtScriptCode * moveScript;
/* 0x3C */ EvtScriptCode * onHitScript;
/* 0x40 */ EvtScriptCode * pickupScript;
/* 0x44 */ EvtScriptCode * throwScript;
/* 0x48 */ EvtScriptCode * deathScript;
/* 0x4C */ EvtScriptCode * atkScript;
/* 0x50 */ EvtScriptCode * miscScript;
/* 0x54 */ EvtScriptCode * kouraKickScript;
/* 0x58 */ NPCEntryUnkDef * unkDefinitionTable;
/* 0x5C */ u8 unknown_0x5c[0x68 - 0x5c]; // all left blank to be copied from SetupEnemy
} NPCEnemyTemplate;
SIZE_ASSERT(NPCEnemyTemplate, 0x68)

extern NPCTribe npcTribes[535];
extern NPCEnemyTemplate npcEnemyTemplates[NPCTEMPLATE_MAX];

typedef struct
{
/* 0x00 */ u8 unknown_0x00[0x04 - 0x00];
/* 0x04 */ NPCEntry * npcDealingDamage;
/* 0x08 */ u32 collisionDefenseType;
/* 0x0C */ NPCEntry * npcTakingDamage;
/* 0x10 */ u8 unknown_0x10[0x80 - 0x10];
} NPCCollide;
SIZE_ASSERT(NPCCollide, 0x80)

// Two 0x3c records are initialized separately at US0 801B0ACC.
// Keep the older NPCCollide declaration separate until its use is established.
typedef struct
{
/* 0x00 */ s32 unknown_0x0;
/* 0x04 */ NPCEntry * target;
/* 0x08 */ s32 damageType;
/* 0x0C */ NPCEntry * attacker;
/* 0x10 */ s32 unknown_0x10;
/* 0x14 */ f32 unknown_0x14;
/* 0x18 */ s32 partId;
/* 0x1C */ s32 power;
/* 0x20 */ f32 unknown_0x20;
/* 0x24 */ f32 unknown_0x24;
/* 0x28 */ u8 unknown_0x28[0x38 - 0x28];
/* 0x38 */ u32 flags;
} NPCHit;
SIZE_ASSERT(NPCHit, 0x3c)

void fn_801B2358(NPCHit * hit);

u32 npcSfxOn(NPCEntry * npc, const char * name, Vec3 * pos);
void fn_801C9540(NPCEntry * npc, NPCMoveSound * sound, u8 mode);
void fn_801C9560(NPCEntry * npc, NPCMoveSound * sound, Vec3 * pos);
void fn_801C98AC(NPCEntry * npc, NPCMoveSound * sound);
void fn_801C9918(NPCMoveSound * state, const char * sound, const char * landingSound);
void fn_801C9900(NPCMoveSound * sound, const char * first, const char * second, f32 delay,
                 f32 firstInterval, f32 secondInterval);
UNKNOWN_FUNCTION(func_801a96a4)
void npcInit();
void npcReset();
void npcFlag2On();
void npcMain();
UNKNOWN_FUNCTION(func_801aabe4)
UNKNOWN_FUNCTION(func_801aaca4)
UNKNOWN_FUNCTION(func_801aada8)
UNKNOWN_FUNCTION(npcHitMain)
UNKNOWN_FUNCTION(func_801ad058)
UNKNOWN_FUNCTION(func_801adda4)
void npcDispMain();
UNKNOWN_FUNCTION(func_801aef10)
UNKNOWN_FUNCTION(func_801aefd0)
UNKNOWN_FUNCTION(func_801af4fc)
UNKNOWN_FUNCTION(func_801afefc)
UNKNOWN_FUNCTION(func_801b000c)
UNKNOWN_FUNCTION(func_801b0154)
UNKNOWN_FUNCTION(func_801b0264)
UNKNOWN_FUNCTION(func_801b0480)
UNKNOWN_FUNCTION(func_801b0d10)
UNKNOWN_FUNCTION(func_801b0ed4)
void func_801b19e4();
UNKNOWN_FUNCTION(func_801b20dc)
UNKNOWN_FUNCTION(func_801b2460)
UNKNOWN_FUNCTION(func_801b24c0)
UNKNOWN_FUNCTION(func_801b2574)
UNKNOWN_FUNCTION(func_801b2640)
UNKNOWN_FUNCTION(func_801b285c)
UNKNOWN_FUNCTION(func_801b2928)

// Handles damage & behavior when two enemies collide, e.g. via Thoreau or shells
void npcHandleCollision(NPCCollide * collision);

void npcDispSub(s32 cameraId, NPCEntry * npc, NPCPart * part, NPCAnim * anim,
                s32 axisMovementUnit, Vec3 * pos, Vec3 * npcPos, s32 xlu);
UNKNOWN_FUNCTION(func_801b3860)
void mtx_setup(s32 cameraId, NPCEntry * npc, NPCPart * part, NPCAnim * anim,
               s32 axisMovementUnit, Vec3 * pos, Vec3 * npcPos, s32 xlu);
UNKNOWN_FUNCTION(func_801b4514)
UNKNOWN_FUNCTION(func_801b4fcc)
void npcDisp(s32 cameraId, NPCEntry * npc);
void npcPartDisp(s32 cameraId, NPCPart * part);
void npcDisp_xlu(s32 cameraId, NPCEntry * npc);
void npcPartDisp_xlu(s32 cameraId, NPCPart * part);
UNKNOWN_FUNCTION(func_801b5118)
UNKNOWN_FUNCTION(func_801b5214)
void npcDisp_general(s32 cameraId, void * param);
void npcPartDisp_general(s32 cameraId, NPCPart * part);
UNKNOWN_FUNCTION(npcHitboxDisp)
void npcDisp_offscreen(s32 cameraId, NPCEntry * npc);
void npcDisp_offscreen_xlu(s32 cameraId, NPCEntry * npc);
NPCEntry * npcEntry(const char * instanceName, const char * animPoseName, s32 instanceId,
                    bool param_4);
NPCEntry * npcIdToPtr(s32 id);
NPCEntry * npcNameToPtr(const char * instanceName);
NPCEntry * npcNameToPtr_NoAssert(const char * instanceName);
void npcDelete(const char *name);
UNKNOWN_FUNCTION(func_801b73cc)
UNKNOWN_FUNCTION(func_801b7a20)
UNKNOWN_FUNCTION(func_801b8064)
UNKNOWN_FUNCTION(npcHandleDmg)
UNKNOWN_FUNCTION(func_801ba124)
UNKNOWN_FUNCTION(func_801bb6fc)
UNKNOWN_FUNCTION(func_801bba3c)
UNKNOWN_FUNCTION(func_801bc5d0)
UNKNOWN_FUNCTION(func_801bc7cc)
void npcDropFromCatch(Unk arg);
UNKNOWN_FUNCTION(func_801bcc00)
UNKNOWN_FUNCTION(func_801bcc8c)
UNKNOWN_FUNCTION(func_801bce2c)
UNKNOWN_FUNCTION(func_801bd4ac)
UNKNOWN_FUNCTION(func_801bd584)
UNKNOWN_FUNCTION(func_801bd7dc)
UNKNOWN_FUNCTION(func_801bd86c)
UNKNOWN_FUNCTION(func_801bde20)
UNKNOWN_FUNCTION(func_801be14c)
NPCEntry * npcEntryFromTemplate(NPCEnemyTemplate * enemyTemplate);
bool npcAreOnSpawnEvtsDone();
UNKNOWN_FUNCTION(func_801be6cc)
UNKNOWN_FUNCTION(func_801be7c8)
UNKNOWN_FUNCTION(func_801be9c4)
UNKNOWN_FUNCTION(func_801beed4)
UNKNOWN_FUNCTION(func_801bf554)
UNKNOWN_FUNCTION(func_801bf5cc)
UNKNOWN_FUNCTION(func_801bf60c)
void func_801bf6a4(HitObj * hit3d, HitObj * hit2d);
NPCEntry * npcEntryFromSetupEnemy(s32 setupFileIndex, Vec3 * pos, s32 nTemplateNo,
                                  MiscSetupDataV6 * miscSetupData);
s32 npcGetNextTemplateNpcId();
UNKNOWN_FUNCTION(func_801bfc14)
const char * npcSearchAnimDefs(NPCTribeAnimDef * defs, s32 id);
void npcSetStayPose(const char * name);
void npcSetTalkPose(const char * name);
s32 npcSetAnimSub(NPCEntry * npc, NPCAnim * anim, s32 id, s32 forceReset, u32 mask);
s32 _npcSetAnim(NPCEntry * npc, NPCAnim * anim, s32 id, s32 forceReset);
s32 npcSetAnim(NPCEntry * npc, s32 id, s32 forceReset);
s32 func_801c018c(NPCPart * part, s32 id, s32 forceReset);
s32 func_801c01a8(NPCPart * part, s32 id, s32 forceReset);
s32 func_801c01c0(NPCEntry * npc, s32 id, s32 forceReset, u32 mask);
UNKNOWN_FUNCTION(func_801c01dc)
UNKNOWN_FUNCTION(func_801c0284)
void npcGetDefense(NPCDefense * defs, s32 type, s32 * defenseOut, u32 * flagsOut);
EvtScriptCode * npcGetScript(NPCEntry * npc, s32 scriptId);
UNKNOWN_FUNCTION(func_801c0454)
bool npcReadSetupFile(const char * mapName, bool reAllocate);
void npcUpdateSetupFile0To1(Unk * file);
void npcUpdateSetupFile1To2(Unk * file);
void npcUpdateSetupFile2To3(Unk * file);
void npcUpdateSetupFile3To4(Unk * file);
void npcUpdateSetupFile4To5(Unk * file);
void npcUpdateSetupFile5To6(Unk * file);
void npcUpdateSetupFile(void * file);
NPCEntry * npcGetEntries();
s32 npcGetMaxEntries();
UNKNOWN_FUNCTION(func_801c213c)
NPCPart * npcAddPart(NPCEntry * entry, NPCPartDef * partDef);
UNKNOWN_FUNCTION(func_801c23b0)
void fn_801B3F84(NPCPart * part, Vec3 * pos);
NPCPart * npcGetPartById(NPCEntry * npc, s32 id);
NPCPart * npcGetMainPart(NPCEntry * npc, bool in3d);
UNKNOWN_FUNCTION(func_801c24cc)
void npcPartUpdatePosition(NPCPart * part);
void fn_801C144C(NPCEntry * npc, s32 param);
s32 fn_801C10BC();
void fn_801A9E44(NPCEntry * npc);
void fn_801A9F04(NPCEntry * npc);
void fn_801C1330(NPCEntry * npc, s32 id);
void fn_801C14D8(NPCPart * part, Unk updateArg);
EvtScriptCode * fn_801C257C(NPCEntry * npc, EvtScriptCode * data);
s32 fn_801C258C(NPCEntry * npc, s32 key);
void fn_801CA820(NPCEntry * npc);
s32 fn_801C8680(NPCEntry * npc);
s32 fn_801C86FC(NPCEntry * npc, NPCPart * part);
void fn_801C8FB0(NPCEntry * npc, NPCAnim * anim);
void fn_801C9044(NPCEntry * npc, NPCAnim * anim);
void fn_801C90E4(NPCEntry * npc);
void fn_801C910C(NPCAnim * anim);
void fn_801C911C(NPCAnim * anim);
void fn_801C91C4(NPCAnim * anim);
void fn_801C91EC(NPCAnim * anim);
void fn_801C9254(NPCEntry * npc, NPCAnim * anim);
f32 fn_801C2824(NPCEntry * npc);
f32 fn_801C2844(NPCEntry * npc);
BOOL fn_801BBC0C(HitCheckQuery * query, HitObj * hit);
f32 fn_801C87BC(NPCEntry * npc);
f32 fn_801C8830(NPCEntry * npc, s32 useZ);
UNKNOWN_FUNCTION(func_801c25d8)
UNKNOWN_FUNCTION(func_801c3050)
UNKNOWN_FUNCTION(func_801c35fc)
UNKNOWN_FUNCTION(func_801c360c)
void func_801c3694(const char *, const char *);
UNKNOWN_FUNCTION(func_801c3720)
void func_801c37e4(const char *);
void func_801c3848(const char *);
UNKNOWN_FUNCTION(func_801c38a4)
UNKNOWN_FUNCTION(func_801c38b4)
UNKNOWN_FUNCTION(func_801c38c4)
UNKNOWN_FUNCTION(func_801c38d4)
UNKNOWN_FUNCTION(func_801c3930)
UNKNOWN_FUNCTION(func_801c3968)
UNKNOWN_FUNCTION(func_801c3a74)
UNKNOWN_FUNCTION(func_801c3a84)
UNKNOWN_FUNCTION(func_801c3b6c)
UNKNOWN_FUNCTION(func_801c3b80)
UNKNOWN_FUNCTION(func_801c3b94)
UNKNOWN_FUNCTION(func_801c3ba8)
UNKNOWN_FUNCTION(func_801c3bb8)
UNKNOWN_FUNCTION(func_801c3bc4)
UNKNOWN_FUNCTION(func_801c3cb4)
UNKNOWN_FUNCTION(func_801c3d94)
UNKNOWN_FUNCTION(func_801c45a4)
UNKNOWN_FUNCTION(func_801c498c)

void npcGetFrameBoundingBox(NPCEntry * npc, Vec3 * ret1, Vec3 * ret2);

UNKNOWN_FUNCTION(func_801c5140)

// NOTE: npc is the one dealing damage, npcPart->owner is the one taking damage
s32 npcTakeDamage(NPCEntry * npc, NPCPart *npcPart, s32 damageType, s32 power, u32 flags, s32 param_6);

UNKNOWN_FUNCTION(func_801c7f68)
UNKNOWN_FUNCTION(func_801c7fe0)
UNKNOWN_FUNCTION(func_801c7ff0)
UNKNOWN_FUNCTION(func_801c8000)
#if defined(SPM_US0)
void npcTimerDisp(s32 cameraId, void * param);
#else
UNKNOWN_FUNCTION(npcTimerDisp)
#endif
void fn_801C88F0(NPCEntry * npc, f32 radius, s32 power);
s32 fn_801C6E0C(bool in3d, NPCEntry * npc, s32 damageType, s32 power, u32 flags, s32 arg);
void fn_801C7444(NPCEntry * npc);
void fn_801C75B8(NPCEntry * npc);
void fn_801C6E84(NPCEntry * npc);
void fn_801C6E94(NPCEntry * npc);

// npcHandleHitXp would go here
#if defined(SPM_US0)
void npcTimerMain();
#else
UNKNOWN_FUNCTION(npcTimerMain)
#endif
UNKNOWN_FUNCTION(func_801c85e4)
UNKNOWN_FUNCTION(func_801c85ec)
UNKNOWN_FUNCTION(func_801c8760)
void npcFleeped(NPCEntry * entry);
void fn_801C7988(NPCEntry * npc);
UNKNOWN_FUNCTION(func_801c8b7c)
UNKNOWN_FUNCTION(func_801c8b98)
UNKNOWN_FUNCTION(func_801c8d48)
UNKNOWN_FUNCTION(func_801c8d54)
UNKNOWN_FUNCTION(func_801c8d70)
BOOL npcCheckFlipFinished(NPCEntry * npc);
UNKNOWN_FUNCTION(func_801c9874)
UNKNOWN_FUNCTION(func_801c98f0)
void npcFinishFlipInstant(NPCEntry * npc);
UNKNOWN_FUNCTION(func_801c99b0)
UNKNOWN_FUNCTION(func_801c9a24)
NPCTribe * npcGetTribe(s32 tribeId);
NPCWork * npcGetWorkPtr();
UNKNOWN_FUNCTION(func_801c9ae4)
UNKNOWN_FUNCTION(func_801ca150)
UNKNOWN_FUNCTION(func_801ca198)
void func_801ca1a4(NPCEntry * npcEntry, NPCAnim * npcAnim);
UNKNOWN_FUNCTION(func_801ca238)
UNKNOWN_FUNCTION(func_801ca2d8)
UNKNOWN_FUNCTION(func_801ca300)
UNKNOWN_FUNCTION(func_801ca310)
UNKNOWN_FUNCTION(func_801ca3b8)
UNKNOWN_FUNCTION(func_801ca3e0)
UNKNOWN_FUNCTION(func_801ca448)
UNKNOWN_FUNCTION(func_801ca748)
UNKNOWN_FUNCTION(func_801ca768)
UNKNOWN_FUNCTION(func_801caab4)
UNKNOWN_FUNCTION(func_801cab08)
UNKNOWN_FUNCTION(func_801cab20)
UNKNOWN_FUNCTION(func_801cab2c)
UNKNOWN_FUNCTION(func_801cb268)
UNKNOWN_FUNCTION(func_801cb274)
UNKNOWN_FUNCTION(func_801cb754)
UNKNOWN_FUNCTION(func_801cbf84)
UNKNOWN_FUNCTION(func_801cbf9c)
UNKNOWN_FUNCTION(func_801cbfe8)
UNKNOWN_FUNCTION(func_801cc0a0)
UNKNOWN_FUNCTION(func_801cc0cc)
s32 npcGetKillXp(NPCEntry * npc);
UNKNOWN_FUNCTION(func_801cc134)

s32 npcDamageMario(NPCEntry * npcEntry, NPCPart * part, Vec3 * position, u32 status, s32 damage, u32 flags);

UNKNOWN_FUNCTION(func_801cc644)
UNKNOWN_FUNCTION(func_801cc8d0)
UNKNOWN_FUNCTION(func_801cc9dc)
UNKNOWN_FUNCTION(func_801ccb68)
UNKNOWN_FUNCTION(func_801ccce0)
UNKNOWN_FUNCTION(func_801cce10)
UNKNOWN_FUNCTION(func_801ccf74)
UNKNOWN_FUNCTION(func_801cd124)
UNKNOWN_FUNCTION(func_801cd210)
UNKNOWN_FUNCTION(func_801cd3bc)
UNKNOWN_FUNCTION(func_801cd404)
UNKNOWN_FUNCTION(func_801cd5e8)
UNKNOWN_FUNCTION(func_801cd6d4)
UNKNOWN_FUNCTION(func_801cd82c)
UNKNOWN_FUNCTION(func_801cd834)
UNKNOWN_FUNCTION(func_801cd95c)
void func_801cdb84(NPCEntry * npcEntry);
UNKNOWN_FUNCTION(func_801ceb08)
UNKNOWN_FUNCTION(func_801ceeac)
UNKNOWN_FUNCTION(func_801cf0a0)
UNKNOWN_FUNCTION(func_801cf16c)
UNKNOWN_FUNCTION(func_801d0278)
UNKNOWN_FUNCTION(func_801d029c)
UNKNOWN_FUNCTION(func_801d02ac)
UNKNOWN_FUNCTION(func_801d0610)
UNKNOWN_FUNCTION(func_801d0624)
UNKNOWN_FUNCTION(func_801d0640)
UNKNOWN_FUNCTION(func_801d1058)
UNKNOWN_FUNCTION(func_801d1064)
UNKNOWN_FUNCTION(func_801d1074)
UNKNOWN_FUNCTION(func_801d1084)
UNKNOWN_FUNCTION(func_801d1094)
UNKNOWN_FUNCTION(func_801d10a4)
UNKNOWN_FUNCTION(func_801d10cc)
UNKNOWN_FUNCTION(func_801d1240)
UNKNOWN_FUNCTION(func_801d1424)
UNKNOWN_FUNCTION(func_801d1580)
UNKNOWN_FUNCTION(func_801d1b9c)
s32 npcTryCatchCard(NPCEntry * npc, s32 param);
UNKNOWN_FUNCTION(func_801d1d7c)
UNKNOWN_FUNCTION(func_801d2028)
UNKNOWN_FUNCTION(func_801d2208)
UNKNOWN_FUNCTION(func_801d2304)
void npcFreezeAll();
void npcUnfreezeAll();
UNKNOWN_FUNCTION(func_801d2384)
UNKNOWN_FUNCTION(func_801d23cc)
UNKNOWN_FUNCTION(func_801d23d4)
// US0 pose pause and resume. A tribe filter of -1 includes all active NPCs.
void fn_801D0C3C(s32 tribeId);
void fn_801D0CF8(s32 tribeId);
void fn_801D0DB4(NPCEntry * npc);
UNKNOWN_FUNCTION(func_801d2554)
UNKNOWN_FUNCTION(func_801d25b8)
UNKNOWN_FUNCTION(func_801d25f4)

CPP_WRAPPER_END()
