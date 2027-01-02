// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_22EF8[];

enum
{
    S_1 = 17,
    S_1B = 21,
    S_1C = 26,
    T_1 = 31,
    T_1C = 35
};

const char * fn_1_16E88(const char * name);
const char * fn_1_16EF0(const char * name);

const char * fn_1_16E88(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_22EF8 + S_1) == 0)
            return lbl_1_rodata_22EF8 + S_1B;
    }
    return name;
}

const char * fn_1_16EF0(const char * name)
{
    s32 character = marioGetPtr()->character;
    switch (character)
    {
        case PLAYER_PEACH:
            if (strcmp(name, lbl_1_rodata_22EF8 + S_1) == 0)
                return lbl_1_rodata_22EF8 + S_1B;
            break;
        case PLAYER_BOWSER:
            if (strcmp(name, lbl_1_rodata_22EF8 + S_1) == 0)
                return lbl_1_rodata_22EF8 + S_1C;
            if (strcmp(name, lbl_1_rodata_22EF8 + T_1) == 0)
                return lbl_1_rodata_22EF8 + T_1C;
            break;
    }
    return name;
}

}
