//使用sigaction实现siginterrupt()效果
#define _GNU_SOURCE

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static volatile sig_atomic_t gotint = 0;

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

static void sigo(int sig){
    gotint++;

    switch (gotint)
    {   
    case 1:    
        printf("%d 触发系统调用\n返回输入\n",gotint);

    break;

    case 2:
        printf("%d 触发系统调用\n",gotint);
    break;
    
    default:
        printf("%d 意料之外的输入值\n",gotint);
    break;
    }
       
}

int main(int argc, char* argv[]){
    setbuf(stdout,NULL); // 关闭缓冲 立即输出
    struct sigaction maskf,masks,maskt;
    
    struct sigaction s = {0};
        s.sa_flags = 0;
        s.sa_handler = sigo;

    struct sigaction sa = {0};
        sa.sa_flags |= SA_RESTART;
        sa.sa_handler = sigo;
        
    if (sigaction(SIGINT,&sa,&masks)) //注册sa 标识自动重启系统调用 并将原配置储存于masks
        errExit("sigaction2");
    printf("按位与查看初始SIGINT信号配置的标识: %d\n\n", (masks.sa_flags & SA_RESTART) ? 1 : 0);

    printf("p1开始 请SIGINT\n");
    printf("请输入字符\n");
    char c = getchar(); ////系统调用 读取标准输入的字符 这里应该会重启系统调用
    putchar (c);
    while (getchar() != '\n');
    
    usleep(1000); //给系统一点时间
    
    if (sigaction(SIGINT,&s,&maskf)) //注册s 标识中断系统调用 并将原配置储存于结构体maskf
        errExit("sigaction1");
    printf("\n按位与查看p1信号配置的标识: %d\n", (maskf.sa_flags & SA_RESTART) ? 1 : 0);

    printf("\n进入P2, 按一次看看会不会重置睡眠\n");

    printf("请输入字符\n"); //系统调用读取标准输入的字符 这里应该会中断系统调用 
    char b = getchar();
    putchar (b);
    usleep(1000); 
    printf("\n进入P3\n");


    if (sigaction(SIGINT,NULL,&maskt))
        errExit("sigaction3");
    printf("按位与查看p2信号配置的标识: %d\n", (maskt.sa_flags & SA_RESTART) ? 1 : 0);
    
    return 0;
}