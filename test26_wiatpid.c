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

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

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

int main (int argc,char *argv[])
{
    int status;
    pid_t childPid;
    if (argc > 1 && strcmp(argv[1],"--help") == 0)
    {
        //usageErr("%s [exit-status]\n, argv[0]");
    }

    switch (fork())
    {
    case -1:
        errExit("fork");
        break;
    case 0;
        printf("CHild started with PID= %ld\n",(long)getpid())

        if (argc > 1)
        {
            exit(__sched_getaffinity_sys(argv[1], 0, "exit-status"));
        }
        
    default:

        for (;;)
        {
            childPid = waitpid(-1,&status,WUNTRACED #ifdef WCONTINUED | WCONTINUED #endif);
        

        if (childPid == -1)
        {
            errExit("waitPid");
        }
        
        printf("waitpid() returned: PID=%ld; status=0x%04x (%d,%d)\n", //&04x以 16进制 格式打印04 表示如果数字不足 4 位，前面用 0 补齐
            (long) childPid,
            (unsigned int) status, //(unsigned int) - 转换为无符号整型,未经过任何拆解的完整状态码（例如 0x137f 或 0x0086）
            status >> 8,
            status & 0xff //&按位与运算符 定义量0xff为 1111 1111,即保留低8位
        );
        printWaitStatus(NULL,status);

        if (WIFEXITED(status) || WIFSIGNALED(status))
        {
            exit(EXIT_SUCCESS);
        }
        
        }
    }
    
}   