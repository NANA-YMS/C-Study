#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static void sigHandler(int sig)
{
    static int count = 0;

    if(sig == SIGINT)
    {
        count++;
        printf("Caught SIGINT (%d)\n", count);
        return;
    }

    printf("Caught SIGQUIT - that's all folks!\n");
    exit(EXIT_SUCCESS);
}

int main(int argc,char * argv[])
{
    if(signal(SIGINT, sigHandler) == SIG_ERR)
    {   
        perror("signal");
        exit(EXIT_FAILURE);
    }
    if (signal(SIGQUIT, sigHandler) == SIG_ERR)
    {
        perror("signal");
        exit(EXIT_FAILURE);
    }
    
    for (;;)
    {
        pause();
    }
    
}