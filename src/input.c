//
// Created by raj on 6/21/26.
//

#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "builtins.h"

struct termios orig_termios;

void disable_raw_mode()
{
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

void enable_raw_mode()
{
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

bool read_input(char *buffer, int max_len)
{
    int pos = 0;
    char c;

    enable_raw_mode();

    while (1)
    {
        int nread=  read(STDIN_FILENO, &c, 1 );

        if (nread < 0)
        {
            buffer[pos] = '\0';
            disable_raw_mode();
            return false;
        }
        if (c == '\r') {
            continue;
        }

        if (c == '\n')
        {
            write(STDOUT_FILENO, "\n", 1);
            buffer[pos] = '\0';
            break;
        }

        else if (c==127)
        {
            if (pos>0)
            {
                pos--;
                write(STDOUT_FILENO, "\b \b", 3);

            }
        }
        else if (c=='\t')
        {
            buffer[pos] = '\0';
            char *comp = find_completion(buffer);
            if (comp!=NULL)
            {
                char *rem = comp + pos;
                int remlen = strlen(rem);

                if (remlen > 0) {

                    write(STDOUT_FILENO, rem,remlen);


                    write(STDOUT_FILENO, " ", 1);

                    strcpy(&buffer[pos], rem);
                    pos += remlen;
                    buffer[pos++] = ' ';
                }
            }
            else
            {
                write(STDOUT_FILENO, "\a", 1);
            }

        }
        else {

            if (pos < max_len - 1) {
                buffer[pos++] = c;
                write(STDOUT_FILENO, &c, 1);
            }
        }
    }
    disable_raw_mode();
    return true;
}