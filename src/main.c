#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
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

        trim_newline(input);
        if (input[0] == '\0') continue;

        char *exec_args[100];
        tokenize_input(input, exec_args);

        char *command = exec_args[0];
        
        if (!handle_builtin(exec_args)) {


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
                    // char* exec_args[100];
                    // int arg_count=0;
                    // exec_args[arg_count++] = (char *)command;
                    //
                    // if (args!=NULL)
                    // {
                    //     char *token = strtok((char*)args, " ");
                    //
                    //     while (token!=NULL)
                    //     {
                    //         exec_args[arg_count++] = token;
                    //         token = strtok(NULL, " ");
                    //     }
                    // }
                    // exec_args[arg_count] = NULL;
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