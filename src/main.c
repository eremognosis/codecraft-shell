#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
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
                    for (int i =0; exec_args[i]!=NULL; i++)
                    {
                        int isrd = 0;
                        int flags = 0;
                        int target_f = STDOUT_FILENO;

                        if (strcmp(exec_args[i], ">")==0   || strcmp(exec_args[i], "1>")==0)
                        {
                            flags  = O_WRONLY | O_CREAT | O_TRUNC;
                            target_f = STDOUT_FILENO;
                            isrd = 1;
                        }
                        else if (strcmp(exec_args[i], ">>")==0   || strcmp(exec_args[i], "1>>")==0)
                        {
                            flags = O_WRONLY | O_CREAT | O_APPEND;
                            target_f = STDOUT_FILENO;
                            isrd = 1;
                        }

                        else if (strcmp(exec_args[i], "2>") == 0) {
                            flags = O_WRONLY | O_CREAT | O_TRUNC;
                            target_f = STDERR_FILENO;
                            isrd = 1;
                        }
                        else if (strcmp(exec_args[i],"2>>")==0)
                        {
                            flags = O_WRONLY | O_CREAT | O_APPEND;
                            target_f = STDERR_FILENO;
                            isrd = 1;
                        }



                        if (isrd)
                        {
                            char *filename = exec_args[i+1];
                            if (filename==NULL)
                            {
                                fprintf(stderr, "syntax error: expected filename after redirect\n");
                                exit(1);
                            }
                            int fd = open(filename, flags, 0644);
                            if (fd < 0) {
                                perror("open failed");
                                exit(1);
                            }
                            dup2(fd, target_f);
                            close(fd);
                            exec_args[i] =NULL;
                            break;
                        }
                    }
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