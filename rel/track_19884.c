// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/cart.h>
#include <spm/mario.h>

extern "C" {

void fn_1_19884(EvtEntry * script, s32 route);

void fn_1_19884(EvtEntry * script, s32 route)
{
    MarioWork * mario = marioGetPtr();
    mario->gravUnitRight = (Vec3){1.0f, 0.0f, 0.0f};
    mario->gravUnitUp = (Vec3){0.0f, 1.0f, 0.0f};
    mario->gravUnitForward = (Vec3){0.0f, 0.0f, 1.0f};
    PSVECAdd(&mario->position, &mario->modelTranslation, &mario->position);
    mario->modelTranslation = (Vec3){0.0f, 0.0f, 0.0f};

    lbl_1_bss_2C8->flags = 0;
    switch (route)
    {
        case 0:
            lbl_1_bss_2C8->route = 0;
            lbl_1_bss_2C8->routeDirection = (Vec3){1.0f, 0.0f, 0.0f};
            evtSetValue(script, GSW(355), 0);
            break;
        case 1:
            lbl_1_bss_2C8->route = 1;
            lbl_1_bss_2C8->routeDirection = (Vec3){-1.0f, 0.0f, 0.0f};
            evtSetValue(script, GSW(355), 1);
            break;
        case 2:
            lbl_1_bss_2C8->route = 2;
            lbl_1_bss_2C8->routeDirection = (Vec3){-1.0f, 0.0f, 0.0f};
            evtSetValue(script, GSW(355), 2);
            break;
        default:
            if (lbl_1_bss_2C8->route == 0)
            {
                lbl_1_bss_2C8->route = 2;
                lbl_1_bss_2C8->routeDirection = (Vec3){-1.0f, 0.0f, 0.0f};
            }
            else
            {
                lbl_1_bss_2C8->route = 0;
                lbl_1_bss_2C8->routeDirection = (Vec3){1.0f, 0.0f, 0.0f};
            }
            break;
    }
}

}
