// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_30F8[];

enum
{
    S_1B = 782,
    S_1 = 787,
    T_9C = 791,
    T_1 = 796,
    T_9B = 800,
    S_1F = 805,
    T_1G = 810,
    S_1C = 815,
    T_1B = 820,
    T_1C = 825,
    S_1H = 875,
    T_1J = 880
};

const char * fn_1_2A10(const char * name);
const char * fn_1_2A94(const char * name);
const char * fn_1_2AFC(const char * name);
const char * fn_1_2BB8(const char * name);
const char * fn_1_2C88(const char * name);
const char * fn_1_2D58(const char * name);

const char * fn_1_2A10(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_BOWSER)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1F;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_1G;
    }
    return name;
}

const char * fn_1_2A94(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1B;
    }
    return name;
}

const char * fn_1_2AFC(const char * name)
{
    s8 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1B;
    }
    if (character == PLAYER_BOWSER)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1H;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_1J;
    }
    return name;
}

const char * fn_1_2BB8(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + T_9C;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_9B;
    }
    else if (character == PLAYER_BOWSER)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1C;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_1C;
    }
    return name;
}

const char * fn_1_2C88(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + T_9C;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_9B;
    }
    else if (character == PLAYER_BOWSER)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1B;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_1B;
    }
    return name;
}

const char * fn_1_2D58(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1B;
    }
    return name;
}

}
