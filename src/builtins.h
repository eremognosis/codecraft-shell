//
// Created by raj on 6/21/26.
//


#ifndef CODECRAFTERS_SHELL_C_BUILTINS_H
#define CODECRAFTERS_SHELL_C_BUILTINS_H
#include <stdbool.h>



bool handle_builtin(char **exec_args);

char *find_executable(const char *command);

char *find_completion(const char *prefix);
#endif //CODECRAFTERS_SHELL_C_BUILTINS_H
