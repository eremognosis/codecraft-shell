#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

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


            char* exec_path = find_executable(command);
            if (exec_path == NULL)
            {
                printf("%s: command not found\n", command);
            }
            else
            {
                pid_t pid = fork();

                if (pid < 0)
                {
                    perror("fork failed");
                    exit(1);
                }
                else if (pid == 0)
                {
                    char* exec_args[] = {command, args, NULL};
                    execv(exec_path, exec_args);
                    perror("execv failed");
                    exit(1);
                }
                else
                {
                    int status;
                    waitpid(pid, &status, 0);
                    free(exec_path);

                }
            }

        }
    }

    return 0;
}