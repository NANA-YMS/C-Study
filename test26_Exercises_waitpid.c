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

#define SYSIG1 SIGUSR1  //自定义用户信号
#define SYSIG2 SIGUSR2 

pid_t childPID;
static volatile sig_atomic_t sysnum = 1;


static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

static void handler(int sig){
    printf("父进程接收到信号 开始向子进程 %ld 发送SYSSIG2\n",(long)childPID);
    if(kill(childPID,SYSIG2) == -1)
        errExit("kill");
    sysnum = 0;
}

static void handlero(int sig){
    //do nothing
}

int main(int argc, char *argv[]){
    pid_t FPID;
    setbuf(stdout,NULL);
    sigset_t blkmask,etymask;

    struct sigaction fa;    // 父进程信号处理函数;
    memset(&fa,0,sizeof(fa));
    fa.sa_handler = handler;

    struct sigaction ca;    
    memset(&ca,0,sizeof(ca));
    ca.sa_handler = handlero;

    sigemptyset(&blkmask);
    sigaddset(&blkmask,SYSIG1);
    sigaddset(&blkmask,SYSIG2);
    sigprocmask(SIG_SETMASK,&blkmask,NULL);

    sigemptyset(&etymask);
    sigaddset(&etymask,SYSIG1);

    switch (childPID = fork())
    {
    case -1:
        errExit("fork01");
        break;
    case 0: //进入子进程
        sigaction(SYSIG2,&ca,NULL);
        sleep(2); //确保让父进程先执行
        printf("此时父进程是:%ld\n",(long)getppid());
        kill(getppid(),SYSIG1); //向父进程发送信号
        sigsuspend(&etymask); //原子性临时解除信号堵塞并等待 注意: 这个函数是反着来的: 仅堵塞该信号集里的信号———即 "解除 '该信号集所包含的信号' 以外的所有信号的堵塞"
        sleep(3); //确保父进程已退出
        printf("\n三十年河东 三十年河西 你子进程我回来啦!!!\n");
        printf("NOW THE PPID OF TS IS %ld",(long) getppid());
        _exit(EXIT_SUCCESS);
    default:
        sigaction(SYSIG1,&fa,NULL);
        printf("父进程等待信号...\n");
        sigprocmask(SIG_UNBLOCK, &blkmask, NULL);
        pause();
        printf("信号接收返回 父进程退出\n");
        usleep(100000);
        break;
    }  
    return 0;
}