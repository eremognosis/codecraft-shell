#include <stdio.h>
#include "builtins.h"

#include <dirent.h>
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

bool handle_builtin(char** exec_args)
{
    char *command = exec_args[0];

    char *arg1 = exec_args[1];

    if (strcmp(command, "exit") == 0) { exit(0); }

    if (strcmp(command, "echo") == 0)
    {

        for (int i = 1; exec_args[i] != NULL; i++)
        {
            printf("%s", exec_args[i]);
            if (exec_args[i + 1] != NULL) {
                printf(" ");
            }
        }
        printf("\n");
        return true;
    }

    if (strcmp(command, "type") == 0)
    {
        if (arg1 != NULL)
        {
            int found = 0;
            for (int i = 0; i < num_builtins; i++)
            {
                if (strcmp(arg1, builtins[i]) == 0)
                {
                    printf("%s is a shell builtin\n", arg1);
                    found = 1;
                    return true;
                }
            }
            char* exec_path = find_executable(arg1);

            if (exec_path != NULL)
            {
                printf("%s is %s\n", arg1, exec_path);
                found = 1;
                free(exec_path);
            }

            if (!found)
            {
                printf("%s: not found\n", arg1);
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

    if (strcmp(command, "cd") == 0)
    {
        const char *tar = arg1;

        // FIXED: Using logical || so it short-circuits safely!
        if (tar == NULL || strcmp(tar, "~") == 0)
        {
            tar = getenv("HOME");
            if (tar == NULL) return true;
        }

        if (chdir(tar) != 0)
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

char* find_completion(const char* prefix) {
    int prefix_len = strlen(prefix);
    if (prefix_len == 0) return NULL;

    char *found_match = NULL;


    for (int i = 0; i < num_builtins; i++) {
        if (strncmp(builtins[i], prefix, prefix_len) == 0) {
            if (found_match == NULL) {

                found_match = strdup(builtins[i]);
            } else if (strcmp(found_match, builtins[i]) != 0) {

                free(found_match);
                return NULL;
            }
        }
    }


    char *path_env = getenv("PATH");
    if (path_env != NULL) {
        char *path_copy = strdup(path_env);
        char *dir_path = strtok(path_copy, ":");

        while (dir_path != NULL) {
            DIR *dir = opendir(dir_path);

            if (dir != NULL) {
                struct dirent *entry;

                while ((entry = readdir(dir)) != NULL) {
                    if (strncmp(entry->d_name, prefix, prefix_len) == 0) {

                        if (found_match == NULL) {

                            found_match = strdup(entry->d_name);
                        }

                        else if (strcmp(found_match, entry->d_name) != 0) {
                            free(found_match);
                            closedir(dir);
                            free(path_copy);
                            return NULL;
                        }
                    }
                }
                closedir(dir);
            }
            dir_path = strtok(NULL, ":");
        }
        free(path_copy);
    }


    return found_match;
}