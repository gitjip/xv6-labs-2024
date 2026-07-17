#include "kernel/types.h"
#include "user/user.h"

void primes(int rfd)
{
    int prime, num, pid;
    int fd[2];
    pid = 0;
    while (pid == 0)
    {
        if (read(rfd, &prime, sizeof prime) != sizeof prime)
            break;
        printf("prime %d\n", prime);
        pipe(fd);
        pid = fork();
        if (pid == 0)
        {
            close(fd[1]);
            rfd = fd[0];
            continue;
        }
        else
        {
            close(fd[0]);
            while (read(rfd, &num, sizeof num) == sizeof num)
            {
                if (num % prime == 0)
                    continue;
                write(fd[1], &num, sizeof num);
            }
            close(rfd);
            close(fd[1]);
            wait(0);
            exit(0);
        }
    }
    close(fd[0]);
}

int main(int argc, char **argv)
{
    int i, pid;
    int fd[2];
    pipe(fd);
    pid = fork();
    if (pid == 0)
    { // ch
        close(fd[1]);
        primes(fd[0]);
        close(fd[0]);
        exit(0);
    }
    else
    { // pa
        close(fd[0]);
        for (i = 2; i <= 280; i++)
            write(fd[1], &i, sizeof i);
        close(fd[1]);
        wait(0);
        exit(0);
    }
}