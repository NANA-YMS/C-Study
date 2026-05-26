#define _GNU_SOURCE 
#include <sys/wait.h>
#include <string.h>             /* 用于获取 strsignal() 函数的声明 */
#include <stdio.h>
#include "print_wait_status.h"  /* printWaitStatus() 的头文件声明 */
#include "tlpi_hdr.h"

/* * 注意：
 * 该函数内部使用了 printf()，而 printf() 不是异步信号安全（async-signal-safe）的。
 * 因此，本函数也不是异步信号安全的，切勿在 SIGCHLD 信号处理函数（Handler）中直接调用它。
 */
void printWaitStatus(const char *msg, int status)
{
    /* 如果传入了前缀描述信息，先将其打印 */
    if (msg != NULL) {
        printf("%s", msg);
    }

    /* 1. 判断子进程是否是正常退出（如调用了 exit() 或 _exit()） */
    if (WIFEXITED(status)) {
        printf("child exited, status=%d\n", WTERMSIG(status));
    
    /* 2. 判断子进程是否是被信号异常终止（如 SIGKILL, SIGSEGV 等） */
    } else if (WIFSIGNALED(status)) {
        printf("child killed by signal %d (%s)",
               WTERMSIG(status), strsignal(WTERMSIG(status)));
               
#ifdef WCOREDUMP    
        /* WCOREDUMP 宏不属于 SUSv3 标准，在某些老旧 Unix 系统上可能不存在 */
        /* 如果子进程终止时产生了 core dump（核心转储）文件，则打印提示 */
        if (WCOREDUMP(status)) {
            printf(" (core dumped)");
        }
#endif
        printf("\n");

    /* 3. 判断子进程是否是因为收到某些信号而处于暂停/停止状态（如 SIGSTOP, SIGTSTP） */
    } else if (WIFSTOPPED(status)) {
        printf("child stopped by signal %d (%s)\n",
               WSTOPSIG(status), strsignal(WSTOPSIG(status)));

#ifdef WIFCONTINUED 
    /* WIFCONTINUED 宏属于 SUSv3 标准，但极个别极老的 Linux 或 Unix 版本可能不支持 */
    /* 4. 判断子进程是否是在暂停后，收到 SIGCONT 信号重新恢复运行 */
    } else if (WIFCONTINUED(status)) {
        printf("child continued\n");
#endif

    /* 5. 理论上绝对不会进入的分支（未知状态） */
    } else {        
        printf("what happened to this child? (status=%x)\n", (unsigned int) status);
    }
}