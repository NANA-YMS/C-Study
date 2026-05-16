// 系统调用fork()-父子进程共享文件标识符、句柄与状态

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 必须包含这个头文件才能使用 wait()
#include <fcntl.h>     // 必须包含这个头文件才能使用 fcntl, O_APPEND 等

int main(int argc, char *argv[]){
    int fd, flags;
    char template[] = "/tmp/testXXXXXX";
    
    setbuf(stdout,NULL);

    fd = mkstemp(template);
    if (fd == -1)
    {
        perror("mkstemp");
        exit(EXIT_FAILURE);
    }

    printf("File offset before fork(): %lld\n",(long long)lseek(fd,0,SEEK_CUR));

    flags = fcntl(fd,F_GETFL);
    if (flags == -1)
    {
        perror("fcntl - F_GETFL");
        exit(EXIT_FAILURE);
    }
    printf("O_APPEND flags before fork() is: %s\n",(flags & O_APPEND) ? "on" : "off");

    switch (fork())
    {
    case -1:
        perror("fork");
        exit(EXIT_FAILURE);
    case 0:
        if (lseek(fd,1000,SEEK_CUR) == -1)
        {
            perror("lseek");
            exit(EXIT_FAILURE);
        }
        
        flags = fcntl(fd,F_GETFL);

        if (flags == -1)
        {
            perror("fcntl - F_GETFL");
            exit(EXIT_FAILURE);
        }
        
        flags |= O_APPEND;
        
        if (fcntl(fd,F_SETFL,flags) == -1){
            perror("fcntl _ F_SETFL");
        }
        _exit(EXIT_SUCCESS);
        
        
    default:
        if(wait(NULL) == -1)
            {perror("wait");
            exit(EXIT_FAILURE);}
        printf("Chind has exited\n");

        printf("File offset in parent: %lld\n",(long long)lseek(fd,0,SEEK_CUR));
        
        flags = fcntl(fd,F_GETFL);
        if (flags == -1)
        {
            perror("fcntl - F_GETFL");
        }
        printf("O_APPEND flags in parent is: %s\n",(flags & O_APPEND) ? "on" : "off");
        close(fd);
        unlink(template);
        _exit(EXIT_SUCCESS);
    }
}