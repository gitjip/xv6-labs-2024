#include <kernel/types.h>
#include <kernel/param.h>
#include <user/user.h>

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("usage: xargs command args...");
        exit(0);
    }
    // printf("argc=%d, ", argc);
    // for (int i = 0; i < argc; i++)
    // {
    //     printf("%s ", argv[i]);
    // }
    // printf("\n");
    char c, s[1000], *args[MAXARG];
    int n, len, last;
    memmove(args, argv + 1, (argc - 1) * sizeof(char *));
    while (read(0, &c, sizeof c) == sizeof c)
    {
        n = argc - 1;
        len = 0;
        last = 0;
        while (c != '\n')
        {
            if (c != ' ')
            {
                if (last == 0)
                {
                    last = 1;
                    args[n] = s + len;
                }
                s[len] = c;
                len++;
            }
            else
            {
                if (last == 1)
                {
                    last = 0;
                    s[len] = 0;
                    len++;
                    n++;
                }
            }
            if (read(0, &c, sizeof c) != sizeof c || c == '\n')
            {
                if (last == 1)
                {
                    last = 0;
                    s[len] = 0;
                    len++;
                    n++;
                }
                break;
            }
        }
        args[n] = 0;
        // printf("n=%d, ", n);
        // for (int i = 0; i < n; i++)
        // {
        //     printf("%s ", args[i]);
        // }
        // printf("\n");
        int pid = fork();
        if (pid == 0)
        {
            if (exec(argv[1], args) == -1)
                printf("error: exec");
        }
        else
        {
            wait(0);
        }
    }
    exit(0);
}