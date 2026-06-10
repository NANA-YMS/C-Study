#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int
main(int argc, char *argv[])
{
    char *addr;
    int fd;
    struct stat bb;

    // 检查参数，防止 argv[1] 引发空指针访问
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // 修正了 0O_RDONLY 的拼写错误
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (fstat(fd, &bb) == -1)
    {
        perror("fstat");
        exit(EXIT_FAILURE);
    }

    addr = mmap(NULL, bb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (addr == MAP_FAILED)
    {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
    
    if (write(STDOUT_FILENO, addr, bb.st_size) != bb.st_size)
    {
        perror("write");
        exit(EXIT_FAILURE);
    }
    
    exit(EXIT_SUCCESS);
}