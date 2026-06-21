#include <stdio.h>
#include "builtins.h"
#include <stdbool.h>
#include <string.h>
#include  <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#ifdef _WIN32
#define PATH_LIST_SEPARATOR ";"
#else
#define PATH_LIST_SEPARATOR ":"
#endif


const char *builtins[] = {
    "echo",
    "exit",
    "type",
    "pwd"
};
const int num_builtins = sizeof(builtins) / sizeof(builtins[0]);


bool handle_builtin(const char* command, const char* args)
{
    if (strcmp(command, "exit") == 0) { exit(0); }

    if (strcmp(command, "echo") == 0)
    {
        if (args != NULL)
        {
            printf("%s\n", args);
        }
        else
        {
            printf("\n");
        }
        return true;
    }

    if (strcmp(command, "type") == 0)
    {
        if (args != NULL)
        {
            int found = 0;
            for (int i = 0; i < num_builtins; i++)
            {
                if (strcmp(args, builtins[i]) == 0)
                {
                    printf("%s is a shell builtin\n", args);
                    found = 1;
                    return true;
                }
            }
            char* exec_path = find_executable(args);

            if (exec_path != NULL)
            {
                printf("%s is %s\n", args, exec_path);
                found = 1;
                free(exec_path);
            }

            if (!found)
            {
                printf("%s: not found\n", args);
                return true;
            }
        }

        return true;
    }

    if (strcmp(command, "pwd") == 0) {

        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
        } else {
            perror("pwd error");
        }

        return true;
    }

    if (strcmp(command, "cd")==0)
    {
        const char *tar = args;
        if (tar == NULL | strcmp(tar, "~")==0)
        {
            tar = getenv("$HOME");
            if (tar == NULL) return true;
        }

        if (chdir(tar) !=0)
        {
            printf("cd: %s: No such file or directory\n", tar);
        }
        return true;
    }

    return false;
}


char *find_executable(const char *command)
{
    if (strchr(command, '/') != NULL) {
        if (access(command, X_OK) == 0) {
            return strdup(command);
        }
        return NULL;
    }


    char *path_env = getenv("PATH");
    if (path_env == NULL) {
        return NULL;
    }

    char *path_copy = strdup(path_env);
    if (path_copy == NULL) {
        perror("malloc failed");
        return NULL;
    }

    char *dir = strtok(path_copy, PATH_LIST_SEPARATOR);
    while (dir != NULL)
    {
        size_t len = strlen(dir) + strlen(command) + 2;
        char *full_path = malloc(len);
        if (full_path == NULL) {
            perror("malloc failed");
            free(path_copy);
            return NULL;
        }
        snprintf(full_path, len, "%s/%s", dir, command);
        if (access(full_path, X_OK) == 0) {
            free(path_copy);
            return full_path;
        }

        free(full_path);
        dir = strtok(NULL, ":");

    }
    free(path_copy);

    return NULL;

}