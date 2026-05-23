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

static volatile sig_atomic_t gotint = 0;

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

static void handler(int sig){
    gotint++;
    for (int i = 0; i < 200; i++)
    {
        for (int j = 0; j < 200; j++)
        {
            usleep(100);
        }
        
    }
    printf("\ngotint: %d\n",gotint);
}

int main(int argc, char* argv[]){
    
    // 缓存设置 标准输出空
    setbuf(stdout,NULL);

    // 定义结构体 rlist
    struct sigaction rlist = {0};
    rlist.sa_flags = SA_NODEFER;
    rlist.sa_handler = handler;

    struct sigaction rlist1 = {0};
    rlist1.sa_handler = handler;

    // 定义三个信号集 清空
    sigset_t r_list1, r_list2, r_list3;
    sigemptyset(&r_list1);
    sigemptyset(&r_list2);
    sigemptyset(&r_list3);

    if(sigaction(SIGINT,&rlist,NULL) == -1)
        errExit("sigaction01");
    
    if(sigpending(&r_list1) == -1)
        errExit("sigpending");

    if (sigismember(&r_list1,SIGINT) == -1)
    {   
        errExit("sigismember");
        
    }else if (sigismember(&r_list1,SIGINT) == 1)
    {
        printf("\nSIGINT is in sigspendinglist!\n");
    }

    sleep(5);
    usleep(10);

    if(sigaction(SIGINT,&rlist,&rlist1) == -1)
        errExit("sigaction");
    printf("SA_NODEFER is in %d\n", (rlist1.sa_flags & SA_NODEFER) ? 1:0);
    
    while (1)
    {
        printf("%d\n", gotint);
        fflush(stdout);
        sleep(1);
    }
    return 0;    
}