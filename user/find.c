#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char buf[512];

char *fmtname(char *path)
{
    static char buf[DIRSIZ + 1];
    char *p;

    // Find first character after last slash.
    for (p = path + strlen(path); p >= path && *p != '/'; p--)
        ;
    p++;

    // Return blank-padded name.
    if (strlen(p) >= DIRSIZ)
        return p;
    memmove(buf, p, strlen(p));
    buf[strlen(p)] = 0;
    return buf;
}

void find(char *target, int depth)
{
    char *p;
    int fd;
    struct dirent de;
    struct stat st;
    if ((fd = open(buf, O_RDONLY)) < 0)
    {
        return;
    }
    if (fstat(fd, &st) < 0)
    {
        close(fd);
        return;
    }
    switch (st.type)
    {
    case T_DEVICE:
    case T_FILE:
        if (strcmp(fmtname(buf), target) == 0)
            printf("%s\n", buf);
        break;

    case T_DIR:
        if (strlen(buf) + 1 + DIRSIZ + 1 > sizeof buf)
        {
            printf("find: path too long\n");
            break;
        }
        p = buf + strlen(buf);
        *p++ = '/';
        while (read(fd, &de, sizeof(de)) == sizeof(de))
        {
            if (de.inum == 0)
                continue;
            memset(p, 0, DIRSIZ + 1);
            memmove(p, de.name, DIRSIZ);
            if (strcmp(fmtname(buf), ".") && strcmp(fmtname(buf), ".."))
                find(target, depth + 1);
        }
        break;
    }
    close(fd);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(2, "usage: find <path> <target>\n");
        exit(0);
    }
    strcpy(buf, argv[1]);
    buf[strlen(argv[1])] = 0;
    find(argv[2], 0);
    exit(0);
}