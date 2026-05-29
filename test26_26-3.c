#define _GNU_SOURCE

#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义
#include <stdio.h>
#include <stdlib.h>

int
main(int argc, char *argv[])
{
    int status;
    siginfo_t info;

    if (argc > 1 && strcmp(argv[1], "--help") == 0)
        usageErr("%s [exit-status]\n", argv[0]);

    switch (fork()) {
    case -1: errExit("fork");

    case 0:             /* Child: either exits immediately with given
                           status or loops waiting for signals */
        printf("Child started with PID = %ld\n", (long) getpid());
        if (argc > 1)                   /* Status supplied on command line? */
            exit(getInt(argv[1], 0, "exit-status"));
        else                            /* Otherwise, wait for signals */
            for (;;)
                pause();
        exit(EXIT_FAILURE);             /* Not reached, but good practice */

    default:            /* Parent: repeatedly wait on child until it
                           either exits or is terminated by a signal */
        for (;;) {
            if  (
                waitid(P_ALL,0,&info,WEXITED | WSTOPPED
#ifdef WCONTINUED
                                                               | WCONTINUED
#endif
                ) == -1) //要直接使用返回真值进行判断
                errExit("waitid");

            printf("waitid() returned: PID=%ld; status=%d\n",
                    (long) info.si_pid, info.si_status);
            printf("The reason of exit is:%d\n", info.si_code);

            if (info.si_code == CLD_EXITED || info.si_code == CLD_KILLED || info.si_code == CLD_DUMPED) //如果子进程正常结束或收到信号而终止 则返回真 然后退出循环
                exit(EXIT_SUCCESS);
        }
    }
}
