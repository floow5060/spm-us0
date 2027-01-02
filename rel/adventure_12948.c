// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/adventure.h>

extern "C" {

void fn_1_12948();

void fn_1_12948()
{
    if (lbl_1_bss_218 && lbl_1_bss_218->texture)
    {
        fileFree(lbl_1_bss_218->texture);
        lbl_1_bss_218->texture = NULL;
    }
}

}
