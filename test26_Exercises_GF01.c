//祖孙进程 于父进程终止后子进程即变为孤儿进程被init(副收割者1389)收养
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

#define u1 SIGUSR1

pid_t child_ID,father_ID,G_fatherr_ID;


static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

static void handler(int sig){
    write(1,"父进程退出\n",strlen("父进程退出\n"));
}

int main(int argc,char *argv[]){
    setbuf(stdout,NULL);
    sigset_t fmask;

    struct sigaction sa = {0};
    sa.sa_handler = handler;

    sigemptyset(&fmask);
    sigaddset(&fmask,u1);
    sigprocmask(SIG_SETMASK,&fmask,NULL);

    sigaction(u1,&sa,NULL);

    switch (child_ID = fork())
    {
    case -1:
        errExit("fork01");
        exit(EXIT_FAILURE);

    case 0:
        // This is father process
        sleep(2); //wait for G_father process
        printf("父进程PID:%ld\n",(long)getpid());

            switch (fork())
            {
            case -1:
                errExit("fork2");
                break;
            
            case 0:
                // This is child process
                sleep(2);
                printf("子进程PID:%ld\n",(long)getpid());
                //printf("向父进程发送信号...\n");
                //kill(getppid(),u1);
                sleep(2);
                printf("此时子进程的父进程为:%ld",(long)getppid());
                break;

            default:
                sigprocmask(SIG_UNBLOCK,&fmask,NULL);
                pause();
                //printf("父进程fork后\n");
                break;
            }
        _exit(EXIT_SUCCESS);

    default:
        printf("祖父进程PID:%ld\n",(long)getpid());
        //int fpid = wait(NULL);
        //printf("捕获父进程:%d\n",fpid);
        pause();
        break;
    }
}