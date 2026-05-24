#define _GNU_SOURCE

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

int main(int argc, char* argv[]){
    pid_t childPid;
    int volatile fd1 = open("t.txt",O_RDWR);
    setbuf(stdout,NULL);

    if (fd1 == -1)
    {
        errExit("open");
    }
    
    printf("%d\n",fd1);

    switch (childPid = vfork())
    {
    case -1:
        errExit("vfork");
        exit(EXIT_FAILURE);
    case 0:
        printf("这里是子进程 编号%ld\n...",(long)getpid());
        sleep(2);

        printf("子进程-文件标识符 %d 准备就绪\n",fd1);
        if (close(fd1) == -1)
            errExit("close01");
        printf("子进程文件标识符关闭\n");
        _exit(EXIT_SUCCESS);
    default:
        printf("子进程执行完毕\n");
        sleep(1);
        printf("父进程[%ld]-文件标识符 %d 准备就绪 仍然存在 没有受到影响\n",(long)getpid(),fd1);
        break;
    }
    
    if(close(fd1) == -1)
        errExit("close");
    exit(EXIT_SUCCESS);
}