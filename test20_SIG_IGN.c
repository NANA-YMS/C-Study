#define _GNU_SOURCE

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static volatile sig_atomic_t gotSigint = 0;

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

static void handler(int sig){

    if (sig == SIGINT)
    {
        gotSigint = 1;
    }
    
    
}

int main(int argc, char* argv[]){
    sigset_t Fmask,Pmask,Nmask;
    setbuf(stdout,NULL);
    int fve = 5;

    struct sigaction saa = {0};
    saa.sa_handler = handler;
    saa.sa_flags = 0;

    struct sigaction sab = {0};
    sab.sa_handler = SIG_IGN;
    sab.sa_flags = 0;

    if (sigaction(SIGINT,&saa,NULL) == -1)
        errExit("sigaction");

    sigemptyset(&Fmask);
    sigaddset(&Fmask,SIGINT);
    if (sigprocmask(SIG_SETMASK,&Fmask,NULL) == -1)
        errExit("sigpromask");
    
    printf("准备睡眠%ds,快速按ctrl+c多次\n",fve);
    sleep(fve);

    if (sigpending(&Pmask) == -1)
        errExit("sigpending");

    if (sigismember(&Pmask,SIGINT))
    {
        printf("\nSIGINT在pending中\n");
    }else{
        printf("\n没有 白瞎了\n");
        exit(EXIT_FAILURE);
    }
    
    printf("修改为SIG_IGN\n");
    if(sigaction(SIGINT,&sab,NULL) == -1)
        errExit("sigaction");

    sigemptyset(&Nmask);
    if (sigprocmask(SIG_SETMASK,&Nmask,NULL) == -1)
        errExit("sigUNBLOCK");

    usleep(1000); // 延迟函数 给内核修改的时间.
    
    printf("gotSigint%d\n",gotSigint);

}