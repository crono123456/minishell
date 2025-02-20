#include "minishell.h"

int main() {
    char *argv[] = {"ls", NULL}; // No arguments for ls
    char *env[] = {ft_strjoin("PATH=\0", getenv("PATH")), NULL}; // Custom PATH
    printf("%s\n", env[0]);
    ft_executecmd(argv, env);

    return 0;
}
