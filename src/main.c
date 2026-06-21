#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "parser.h"
#include "builtins.h"
#include "input.h"

int main(int argc, char *argv[]) {
    setbuf(stdout, NULL);

    char input[1024];


    while (true) {
        memset(input, 0, sizeof(input));
        printf("$ ");

        // if (fgets(input, sizeof(input), stdin) == NULL) {
        //     break;
        // }

        if (!read_input(input, sizeof(input))) {
            break;
        }
        trim_newline(input);
        if (input[0] == '\0') continue;

        char *exec_args[100];
        tokenize_input(input, exec_args);
        char *command = exec_args[0];

        int target_fd = STDOUT_FILENO;
        int saved_fd = -1;
        int file_fd = -1;
        bool redirect_failed = false;
        for (int i = 0; exec_args[i] != NULL; i++) {
            int flags = 0;
            int is_redirect = 0;

            if (strcmp(exec_args[i], ">") == 0 || strcmp(exec_args[i], "1>") == 0) {
                flags = O_WRONLY | O_CREAT | O_TRUNC;
                target_fd = STDOUT_FILENO;
                is_redirect = 1;
            } else if (strcmp(exec_args[i], ">>") == 0 || strcmp(exec_args[i], "1>>") == 0) {
                flags = O_WRONLY | O_CREAT | O_APPEND;
                target_fd = STDOUT_FILENO;
                is_redirect = 1;
            } else if (strcmp(exec_args[i], "2>") == 0) {
                flags = O_WRONLY | O_CREAT | O_TRUNC;
                target_fd = STDERR_FILENO;
                is_redirect = 1;
            } else if (strcmp(exec_args[i], "2>>") == 0) {
                flags = O_WRONLY | O_CREAT | O_APPEND;
                target_fd = STDERR_FILENO;
                is_redirect = 1;
            }

            if (is_redirect) {
                char *filename = exec_args[i + 1];
                if (filename == NULL) break;


                file_fd = open(filename, flags, 0644);
                if (file_fd < 0) {
                    redirect_failed = true;
                    perror("open failed");
                    break;
                }

                saved_fd = dup(target_fd);


                dup2(file_fd, target_fd);
                close(file_fd);


                exec_args[i] = NULL;
                break;
            }
        }

        if ( (!redirect_failed) &&  (!handle_builtin(exec_args))) {

            char *exec_path = find_executable(command);

            if (exec_path == NULL) {
                printf("%s: command not found\n", command);
            } else {
                pid_t pid = fork();
                if (pid < 0) {
                    perror("fork failed");
                } else if (pid == 0) {
                    execv(exec_path, exec_args);
                    perror("execv failed");
                    exit(1);
                } else {
                    int status;
                    waitpid(pid, &status, 0);
                    free(exec_path);
                }
            }
        }

        if (saved_fd != -1) {
            dup2(saved_fd, target_fd);
            close(saved_fd);
        }
    }

    return 0;
}