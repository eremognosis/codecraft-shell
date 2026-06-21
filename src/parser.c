//
// Created by raj on 6/21/26.
//

#include "parser.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void trim_newline(char *input)
{
    if (!input)return;

    size_t len = strlen(input);
    if ( len>0   && input[len-1] == '\n')
        input[len-1] = '\0';
}


void parse_input(char *input, char **command, char **args)
{
    if (!input)return;

    trim_newline(input);

    *command = input;
    *args = NULL;

    char *space_pos = strchr(input, ' ');
    if (space_pos != NULL)
    {
        *space_pos = '\0';
        *args = space_pos +1;

        while (**args == ' ') {
            (*args)++;
        }

        if (**args == '\0') {
            *args = NULL;
        }
    }
}
