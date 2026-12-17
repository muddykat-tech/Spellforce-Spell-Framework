#ifndef SF_SPLASH_SCREEN_HOOK_H
#define SF_SPLASH_SCREEN_HOOK_H

#include <stddef.h>
#include <stdint.h>

/* Exported decision and state-machine entry points of the splash module;
 * every other symbol of the module stays static inside the .c file. */

typedef struct
{
    int busy_original;       /* faithful busy result computed for this tick */
    int armed;
    int waiting;
    int splash_flag;         /* splash-active flag byte of the menu data */
    const void *root_now;    /* current splash root container */
    const void *root_saved;  /* splash root container saved at arm time */
} sc_tick_in;

typedef struct
{
    int ret;          /* value the busy predicate hook returns this tick */
    int show_button;  /* 1 = create the continue button and engage the pause */
    int unpause;      /* 1 = release the pause engaged by this module */
    int disarm;       /* 1 = clear armed/waiting state and saved pointers */
} sc_tick_out;

sc_tick_out sc_tick(const sc_tick_in *in);

typedef struct
{
    int waiting;
} sc_click_in;

typedef struct
{
    int hide_button;
    int unpause;
    int disarm;
} sc_click_out;

sc_click_out sc_on_click(const sc_click_in *in);

/* 1 = arm the module: custom screen matched and single player start */
int sc_should_arm(int matched, int start_mode, int is_coop);

/* 1:1 vanilla busy logic: session state in {1, 2} or the multiplayer branch */
int sc_vanilla_busy(uint32_t session_state, int mp_mode, int mp_gate_zero);

void initialize_splash_screen_hook(void);

#endif
