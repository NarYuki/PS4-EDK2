#pragma once
#include "../Ps4Pkg/Include/Ps4EarlyCon.h"
/* main.c: extra time between bring-up steps when the UART's own delay is gone. */
void ps4_display_settle(void);
/* Early display (display.c). Returns PS4_ECON_UP_* bits; 0 = nothing came up. */
unsigned int ps4_display_early(PS4_EARLY_CON *con, const char *title);
