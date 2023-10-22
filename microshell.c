#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct t_shell
{
    char **cmds;
    int wait;
    struct t_shell *next;
}   t_shell;

t_shell*    create_shell(char **cmd, int w)
{
    t_shell *ptr = malloc(sizeof(t_shell));

    ptr->cmds = cmd;
    ptr->wait = w;
    ptr->next = NULL;
    return (ptr);
}

void    add_shell(t_shell **list, t_shell *one)
{
    if (!(*list))
        (*list) = one;
    else
    {
        t_shell *ptr = *list;
        while (ptr->next)
            ptr = ptr->next;
        ptr->next = one;
    }
}

int ft_return_len(char **str, int *wait)
{
    int i;

    i = 0;
    while (str[i])
    {
        if (strcmp(str[i], ";") == 0 || strcmp(str[i], "|") == 0)
        {
            if (strcmp(";", str[i]) == 0)
                *wait = 1;
            return (i + 1);
        }
        i++;
    }
    if (!str[i])
        *wait = 1;
    return (i);
}

int ft_strlen(char *str)
{
    int i = 0;

    while (str[i])
        i++;
    return (i);
}

char* ft_alloc(char *str)
{
    int i = -1;
    char *str_ret;

    str_ret = malloc(ft_strlen(str) + 1);

    while (str[++i])
        str_ret[i] = str[i];
    str_ret[i] = '\0';
    return (str_ret);
}

char** return_tab(int len, char **tab)
{
    char **cmd;
    int i = -1;

    if (!strcmp(tab[len - 1], ";") || !strcmp(tab[len - 1], "|"))
        len--;
    cmd = malloc(sizeof(char *) * (len  + 1));
    while (++i < len)
        cmd[i] = ft_alloc(tab[i]);
    cmd[i] = NULL;
    return (cmd);
}

t_shell* return_shell(char **av)
{
    int i = 1;
    int len_tab;
    char **cmd;
    int wait = 0;
    t_shell *ptr = NULL;

    while (av[i])
    {
        wait = 0;
        len_tab = ft_return_len(av + i, &wait);
        cmd = return_tab(len_tab, av + i);
        i += len_tab;
        add_shell(&ptr, create_shell(cmd, wait));
    }
    return (ptr);
}


void ft_put_error(char *str1, char *str2)
{
    int i = 0;

    while (str1 && str1[i])
        write(2, &str1[i++], 1);
    i = 0;
    while (str2 && str2[i])
        write(2, &str2[i++], 1);
    write(2, "\n", 1);
}

void    ft_cd(char **path)
{
    if (path[1] || !path[0])
        ft_put_error("error: cd: bad arguments", NULL);
    else if (chdir(*path) == -1)
        ft_put_error("error: cd: cannot change directory to ", *path);
}

void execut_cmd(t_shell *ptr, char **env)
{
    int fd[2];

    while (ptr)
    {
        pipe(fd);
        if (ptr->cmds[0] && strcmp("cd", ptr->cmds[0]) == 0)
                ft_cd(ptr->cmds + 1);
        int pid = fork();
        else if (ptr->cmds[0] && pid == 0)
        {
            if (ptr->wait == 0)
                dup2(fd[1], 1);
            close(fd[0]);
            close(fd[1]);
            execve(ptr->cmds[0], ptr->cmds, env);
            ft_put_error("error: cannot execute ",ptr->cmds[0]);
            exit(1);
        }
        if (ptr->wait == 0)
            dup2(fd[0], 0);
        else
            waitpid(pid, NULL, 0);
        close(fd[1]);
        close(fd[0]);
        ptr = ptr->next;
    }
}

int main(int ac, char **av, char **env)
{
    t_shell *ptr;

    if (ac >= 2)
    {
        ptr = return_shell(av);
        execut_cmd(ptr, env);
        while (waitpid(0, NULL, 0) != -1);
    }
}