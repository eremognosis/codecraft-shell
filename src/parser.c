//
// Created by raj on 6/21/26.
//

#include "parser.h"

#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void trim_newline(char *input)
{
    if (!input)return;

    size_t len = strlen(input);
    if ( len>0   && input[len-1] == '\n')
        input[len-1] = '\0';

    if (len > 0 && input[len - 1] == '\r') {
        input[len - 1] = '\0';
    }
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

void tokenize_input(char *input, char *exec_args[]) {
    int arg_count = 0;
    bool in_single_quote = false;
    bool in_double_quote = false;
    bool escaped = false;

    char *read_ptr = input;
    char *write_ptr = input;

    char *current_token = write_ptr;
    bool token_started = false;

    while (*read_ptr != '\0') {
        char c = *read_ptr;


        if (escaped) {
            *write_ptr++ = c;
            escaped = false;
            token_started = true;
        }
        else if (c == '\\' && !in_single_quote) {
            escaped = true;
        }

        else if (c == '\'' && !in_double_quote) {
            in_single_quote = !in_single_quote;
            token_started = true;
        }

        else if (c == '"' && !in_single_quote) {
            in_double_quote = !in_double_quote;
            token_started = true;
        }

        else if (isspace(c) && !in_single_quote && !in_double_quote) {
            if (token_started) {
                *write_ptr++ = '\0';
                exec_args[arg_count++] = current_token;
                current_token = write_ptr;
                token_started = false;
            }
        }

        else {
            *write_ptr++ = c;
            token_started = true;
        }

        read_ptr++;
    }


    if (token_started) {
        *write_ptr++ = '\0';
        exec_args[arg_count++] = current_token;
    }

    exec_args[arg_count] = NULL;
}

