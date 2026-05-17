#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static void
sigHandler(int sig)
{
    printf("PangCHI!\n");
}

int main(int argc,char *argv[])
{
    int j;

    if(signal(SIGINT, sigHandler) == SIG_ERR)
    {   perror("signal");
        exit(EXIT_FAILURE);}

    for (j = 0; ;j++){
        printf("%d\n",j);
        sleep(3);
    }
}