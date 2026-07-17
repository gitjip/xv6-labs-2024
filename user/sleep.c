#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(2, "Usage: sleep seconds...\n");
        exit(1);
    }

    int nsec = atoi(argv[1])*10;
    sleep(nsec);

    exit(0);
}
