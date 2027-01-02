// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade.h>
#include <spm/icondrv.h>
#include <spm/mario.h>
#include <msl/string.h>

extern "C" {

extern const f32 lbl_1_rodata_4AD24[];

void fn_1_5D5A0(ArcadeLives * lives, s32 count, s32 mode, s32 limit, s32 columns, Vec3 position);

void fn_1_5D5A0(ArcadeLives * lives, s32 count, s32 mode, s32 limit, s32 columns, Vec3 position)
{
    ArcadeLifeIcon * icon;
    s32 i;
    s32 iconId;
    memset(lives, 0, sizeof(ArcadeLives));
    lives->position = position;
    lives->mode = mode;
    if (mode == 0)
    {
        switch (marioGetPtr()->character)
        {
            case PLAYER_PEACH:
                iconId = ICON_MG_PEACH_LIVES;
                break;
            case PLAYER_BOWSER:
                iconId = ICON_MG_BOWSER_LIVES;
                break;
            case PLAYER_LUIGI:
                iconId = ICON_MG_LUIGI_LIVES;
                break;
            default:
                iconId = ICON_MG_MARIO_LIVES;
                break;
        }
        lives->limit = limit;
    }
    else
    {
        iconId = ICON_MANSION_PATROL_RED_X;
        lives->limit = limit;
    }
    lives->count = count;
    icon = lives->icons;
    for (i = 0; i < 10; icon++, i++)
    {
        icon->iconId = iconId;
        icon->position = (Vec3){0.0f, 0.0f, 0.0f};
        if (lives->mode == 0)
        {
            icon->position.x += lbl_1_rodata_4AD24[3] * (i % columns);
            if (lives->position.y >= lbl_1_rodata_4AD24[1])
                icon->position.y -= lbl_1_rodata_4AD24[3] * (i / columns);
            else
                icon->position.y += lbl_1_rodata_4AD24[3] * (i / columns);
        }
        else if (i < lives->limit)
        {
            icon->position.x += lbl_1_rodata_4AD24[0] * (lives->limit - i - 1);
        }

        icon->rotation = (Vec3){0.0f, 0.0f, 0.0f};
        icon->scale = (Vec3){0.0f, 0.0f, 0.0f};
        icon->index = i;
        icon->state = 0;
        if (lives->mode == 0 && i < count)
        {
            icon->state = 0x200;
            icon->scale = (Vec3){1.0f, 1.0f, 1.0f};
        }
    }
}

}
