#define _GNU_SOURCE
#define SYNC_SIG SIGUSR1     // 为标准库宏SIGUSER1赋值命名为SYNC_SIG(同步 synchronization)

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

/* Signal handler - does nothing but return */
static void handler(int sig)
{
    /* Just interrupt sigsuspend() */
}

int main(int argc, char *argv[])
{
    pid_t childPid; // 定义子进程childpid
    sigset_t blockMask, origMask, emptyMask;   // 定义三个信号集
    struct sigaction sa;     // 定义sigaction结构体

    setbuf(stdout, NULL);            // 禁用标准输出缓存

    /* Block signal */
    sigemptyset(&blockMask);    // 清空信号集bm
    sigaddset(&blockMask, SYNC_SIG);    // 将自定义信号加入信号集bm
    if (sigprocmask(SIG_BLOCK, &blockMask, &origMask) == -1) // 替换黑名单
        errExit("sigprocmask");

    /* Set up signal handler */
    sigemptyset(&sa.sa_mask);   // 设置结构体
    sa.sa_flags = SA_RESTART;   // 重启系统调用
    sa.sa_handler = handler;    // 进入handler
    if (sigaction(SYNC_SIG, &sa, NULL) == -1)   // 设置接受信号时的动作
        errExit("sigaction");

    switch (childPid = fork()) { // 多项分支选择
    case -1:    // 错误处理
        errExit("fork");

    case 0: /* 返回value0 进入子进程并设置行为 */

        printf("[%s %ld] Child started - doing some work\n",
                currTime("%T"), (long) getpid()); // 返回子进程启动时间
        sleep(2);               /* 模拟子进程做了些事 过了一段时间 */
        
        /* And then signals parent that it's done */
        printf("[%s %ld] Child about to signal parent\n",
                currTime("%T"), (long) getpid());
        if (kill(getppid(), SYNC_SIG) == -1) // kill() 向父进程发送自定义信号
            errExit("kill");
        
        /* Now child can do other things... */
        _exit(EXIT_SUCCESS);

    default: /* 返回一个正整数值 对应父进程 */
        /* Parent may do some work here, and then waits for child to complete the required action */
        printf("[%s %ld] Parent about to wait for signal\n",
                currTime("%T"), (long) getpid());
                
        sigemptyset(&emptyMask);
        if (sigsuspend(&emptyMask) == -1 && errno != EINTR) // 原子操作sigsuspend放行自定义信号 然后恢复原信号掩码
            errExit("sigsuspend");
            
        printf("[%s %ld] Parent got signal\n", currTime("%T"), (long) getpid());

        /* If required, return signal mask to its original state */
        if (sigprocmask(SIG_SETMASK, &origMask, NULL) == -1)
            errExit("sigprocmask");

        /* Parent carries on to do other things... */
        exit(EXIT_SUCCESS);
    }
}