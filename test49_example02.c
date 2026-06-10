#include <fcntl.h>
#include <sys/mman.h>
#include <string.h>
#include "tlpi_hdr.h"

#define MEM_SIZE 10

int main(int argc, char *argv[]) 
{
    char *addr;
    int fd;

    if (argc < 2 || strcmp(argv[1], "--help") == 0) //Detection Parameters
        usageErr("%s file [new-value]\n", argv[0]);

    fd = open(argv[1], O_RDWR /*read only status*/ ); //get file pointer
    if (fd == -1)
        errExit("open");

    addr = mmap(NULL, MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); //perform memory mmapping configuration
    if (addr == MAP_FAILED)
        errExit("mmap");

    if (close(fd) == -1)             //close fd
        errExit("close");
    /* No longer need 'fd' */

    printf("Current string=%.*s\n", MEM_SIZE, addr); 
    /* Secure practice: output at most MEM_SIZE bytes */

    if (argc > 2) {                  
        /* Update contents of region */
        if (strlen(argv[2]) >= MEM_SIZE) //if lange than the allowable size
            cmdLineErr("'new-value' too large\n");

        memset(addr, 0, MEM_SIZE); //initialinzing memory
        /* Zero out region */
        strncpy(addr, argv[2], MEM_SIZE - 1); //copy the element from argv[2] to addr and the langest size is MEM_SIZE - 1

        if (msync(addr, MEM_SIZE, MS_SYNC) == -1) //if the length not match ,back errno
            errExit("msync");

        printf("Copied \"%s\" to shared memory\n", argv[2]);
    }

    exit(EXIT_SUCCESS);
}