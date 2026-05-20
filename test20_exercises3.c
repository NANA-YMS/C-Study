#define _GNU_SOURCE

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static int sigCnt[NSIG];
static volatile sig_atomic_t gotSigint = 0; // sig_atomic_定义原子性
static void errExit(char* txt) {    // 定义错误退出函数.
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}


static void handler(int sig)
{
    if (sig == SIGINT)
        gotSigint = 1;
};


int main(int argc, char* argv[]){
    setbuf(stdout,NULL);
    sigset_t emptymask,transmask;

    struct sigaction ms = {0}; // 定义sigaction结构体ms.
    ms.sa_handler = handler;
    ms.sa_flags = SA_RESETHAND; // 当触发该信号后,重置默认信号为SIGINT
    
    struct sigaction ma = {0}; // 定义sigaction结构体ma.
    ma.sa_handler = SIG_IGN; // 忽略SIGINT信号
    ma.sa_flags = 0;

    if (sigaction(SIGINT,&ma,NULL) == -1) // 注册sigaction-ma(忽略SIGINT信号)并检查报错.
    {
        errExit("sigaction");
    }

    /*
    性质:忽略是发生在阻塞后 如果之前阻塞了 它还是会被归纳到等待信号集里 而解除阻塞后 如果不做修改 它会被忽略 但改到了ms后就把忽略替换了.
    原本流程：信号→堵塞→等待信号集pendingMask→修改flag为SA_RESETHAND→解除阻塞→SIG_IGN忽略被替换为ms逻辑.
    注释后:信号→堵塞→等待信号集pendingMask→解除阻塞→SIG_IGN忽略.

    sigemptyset(&emptymask);
    sigaddset(&emptymask, SIGINT);
    if (sigprocmask(SIG_SETMASK, &emptymask, NULL) == -1) // 蓄水.
        errExit("sigprocmask block");
    */

    printf("-第一次休眠开始,按ctrl+c,尝试触发SIGINT信号🚀-\n");
    sleep(5); // 休眠5s,以接收信号.

    if (sigpending(&transmask) == -1)
    {
        errExit("sigpending");
    }

    switch (sigismember(&transmask,SIGINT)) // 注册sigismember以验证SIGINT是否在等待信号集内.
    {
    case -1:
        errExit("sigismember");
    
    case 1:
        printf("\nSIGINT信号在等待信号集内...??? 哪来的信号???\n");
        break;
    
    default:
        printf("\nSIGINT信号不在等待信号集内 确认修改生效\n");
        break;;
    }

    if (sigaction(SIGINT,&ms,NULL) == -1) // 注册sigaction-ms(在启用信号处理器前)并检查报错.
    {
        errExit("sigaction");
    }

    sigprocmask(SIG_UNBLOCK, &emptymask, NULL); // 放水.

    printf("-第二次休眠开始,按1次ctrl+c,尝试触发SIGINT信号以出发信号处理器🚀-\n");
    sleep(5); // 休眠5s,以接收信号,但一旦捕获信号就会提前醒来.
    
    printf("\n触发信号处理器 %s\n",(gotSigint == 1) ? "1":"0"); // 由于信号导致进程提前醒来 此时SIGINT信号已经恢复系统默认值.

    printf("-第三次休眠开始,按1次ctrl+c,尝试触发SIGINT信号🚀-\n"); // 再按就直接退出了
    sleep(5); // 休眠5s,以接收信号.
    printf("\n占位"); //本行实际上是无法运行到的.

    return 0;
}