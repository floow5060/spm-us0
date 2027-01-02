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
    T_1C = 825
};

const char * fn_1_1C34(const char * name);
const char * fn_1_1CB8(const char * name);
const char * fn_1_1D88(const char * name);
const char * fn_1_1E58(const char * name);
const char * fn_1_1F0C(const char * name);

const char * fn_1_1C34(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + T_9C;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_9B;
    }
    return name;
}

const char * fn_1_1CB8(const char * name)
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
            return lbl_1_rodata_30F8 + S_1F;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_1G;
    }
    return name;
}

const char * fn_1_1D88(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1C;
        if (strcmp(name, lbl_1_rodata_30F8 + T_1) == 0)
            return lbl_1_rodata_30F8 + T_1B;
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

const char * fn_1_1E58(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_30F8 + S_1) == 0)
            return lbl_1_rodata_30F8 + S_1B;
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

const char * fn_1_1F0C(const char * name)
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
