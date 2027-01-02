// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_70DC[];

enum
{
    S_1 = 100,
    T_9C = 104,
    T_1 = 109,
    T_9B = 113,
    S_1C = 118,
    T_1C = 123
};

const char * fn_1_4774(const char * name);

const char * fn_1_4774(const char * name)
{
    s32 character = marioGetPtr()->character;
    if (character == PLAYER_PEACH)
    {
        if (strcmp(name, lbl_1_rodata_70DC + S_1) == 0)
            return lbl_1_rodata_70DC + T_9C;
        if (strcmp(name, lbl_1_rodata_70DC + T_1) == 0)
            return lbl_1_rodata_70DC + T_9B;
    }
    else if (character == PLAYER_BOWSER)
    {
        if (strcmp(name, lbl_1_rodata_70DC + S_1) == 0)
            return lbl_1_rodata_70DC + S_1C;
        if (strcmp(name, lbl_1_rodata_70DC + T_1) == 0)
            return lbl_1_rodata_70DC + T_1C;
    }
    return name;
}

}
