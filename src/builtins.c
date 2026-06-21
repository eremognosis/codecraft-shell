#include <stdio.h>
#include "builtins.h"
#include <stdbool.h>
#include <string.h>
#include  <stdlib.h>

const char *builtins[] = {
    "echo",
    "exit",
    "type"
};
const int num_builtins = sizeof(builtins) / sizeof(builtins[0]);


bool handle_builtin(const char *command, const char *args)
{
    if (strcmp(command, "exit")==0) {exit(0);}

    if (strcmp(command, "echo") == 0) {
        if (args != NULL) {
            printf("%s\n", args);
        } else {
            printf("\n");
        }
        return true;
    }

    if (strcmp(command, "type")==0)
    {
        if (args != NULL)
        {
            int found =0 ;
            for (int i = 0; i < num_builtins; i++)
            {
                if (strcmp(args, builtins[i]) == 0)
                {
                    printf("%s is a shell builtin\n", args);
                    found = 1;
                    break;
                }
            }

            if (!found)
            {
                printf("%s: not found\n", args);
                return true;
            }



        }

        return true;
    }

    return false;
}