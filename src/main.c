#include <stdio.h>
#include <stdbool.h>
#include "parser.h"
#include "builtins.h"

int main(int argc, char *argv[]) {
    setbuf(stdout, NULL);

    char input[1024];

    while (true) {
        printf("$ ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        trim_newline(input);

        if (input[0] == '\0') {
            continue;
        }

        char *command;
        char *args;


        parse_input(input, &command, &args);
        
        if (!handle_builtin(command, args)) {
            printf("%s: command not found\n", command);
        }
    }

    return 0;
}