#pragma once

#include <stdbool.h>

bool is_polluter_running(void);
void set_polluter_running_state(bool run);

void enable_cca(void);
void disable_cca(void);
