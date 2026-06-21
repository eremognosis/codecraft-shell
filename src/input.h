//
// Created by raj on 6/21/26.
//

#ifndef CODECRAFTERS_SHELL_INPUT_H
#define CODECRAFTERS_SHELL_INPUT_H

#include <termios.h>



void disable_raw_mode();

void enable_raw_mode();


bool read_input(char *buffer, int max_len);
#endif //CODECRAFTERS_SHELL_INPUT_H
