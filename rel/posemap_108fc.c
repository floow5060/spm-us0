// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_19C94[];

enum
{
    S_1 = 18,
    S_1B = 22,
    S_1H = 27,
    T_1 = 32,
    T_1J = 36
};

const char * fn_1_108FC(const char * name);
const char * fn_1_109B0(const char * name);

const char * fn_1_108FC(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_19C94 + S_1) == 0)
            return lbl_1_rodata_19C94 + S_1B;
    }
    else if (character == PLAYER_BOWSER)
    {
        if (strcmp(name, lbl_1_rodata_19C94 + S_1) == 0)
            return lbl_1_rodata_19C94 + S_1H;
        if (strcmp(name, lbl_1_rodata_19C94 + T_1) == 0)
            return lbl_1_rodata_19C94 + T_1J;
    }
    return name;
}

const char * fn_1_109B0(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_19C94 + S_1) == 0)
            return lbl_1_rodata_19C94 + S_1B;
    }
    return name;
}

}
