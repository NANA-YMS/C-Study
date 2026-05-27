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


static volatile int numLiveChildren = 0;

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

static void
sigchldHandler(int sig)
{
    int status, savedErrno;
    pid_t childPid;

    savedErrno = errno;

    printf("%s handler: Caught SIGCHLD\n", currTime("%T"));

    while ((childPid = waitpid(-1, &status, WNOHANG)) > 0) { //-1为等待任意子进程 然后将状态信息存储至地址status WNOHANG标识poll轮询 将返回的子进程的状态赋值给childPid
        printf("%s handler: Reaped child %ld - ", currTime("%T"), (long) childPid);
        printWaitStatus(NULL, status);
        numLiveChildren--;
    }

    if (childPid == -1 && errno != ECHILD) //如果waitpid捕获子进程出现异常会返回-1 如果waitpid没有子进程可以被捕获了也会输出-1同时状态标志errno设置为ECHILD(此时为正常退出),即判断此时究竟是异常(没有设置标志) 还是正常退出(设置了标志)
        errMsg("waitpid");

    sleep(5);

    printf("%s handler: returning\n", currTime("%T"));
    errno = savedErrno;
}

int main(int argc, char *argv[])
{
    int j, sigCnt; //声明整型变量
    sigset_t blockMask, emptyMask; //声明信号集
    struct sigaction sa; //定义sigaction结构体

    if (argc < 2 || strcmp(argv[1], "--help") == 0)
        usageErr("%s child-sleep-time...\n", argv[0]); //输入提示

    setbuf(stdout, NULL); //关闭标准输入缓存

    sigCnt = 0;
    numLiveChildren = argc - 1; //将命令行输入参数数量-1(减去程序名)作为子进程数量并赋值

    sigemptyset(&sa.sa_mask);   //清空结构体阻塞名单 其实更适用的应该是memset(&sa.sa_mask,0,sizeof(sa.sa_mask)) 但考虑到可移植性还是用sigemptyset(我真服了 之前AI根本不考虑可移植性)
    sa.sa_flags = 0; //标志为0 不执行任何行为
    sa.sa_handler = sigchldHandler; //指向信号处理器
    if (sigaction(SIGCHLD, &sa, NULL) == -1)    //错误检查
        errExit("sigaction");

    sigemptyset(&blockMask);    //清空黑名单信号集
    sigaddset(&blockMask, SIGCHLD); //将信号SIGCHLD加入黑名单信号集
    if (sigprocmask(SIG_SETMASK, &blockMask, NULL) == -1)   //将信号集加入信号掩码/阻塞名单
        errExit("sigprocmask");

    for (j = 1; j < argc; j++) {    //循环建立j个子进程(当j小于输入命令行参数的数量 则++)
        switch (fork()) {
        case -1:    //错误检查
            errExit("fork");
        case 0:     //创建成功 进入子进程
            sleep(getInt(argv[j], GN_NONNEG, "child-sleep-time")); //自定义函数getInt,将命令行中第j位转化为整形 睡眠j(1/2/3...)秒
            printf("%s Child %d (PID=%ld) exiting\n", currTime("%T"), j, (long) getpid());
            _exit(EXIT_SUCCESS);
        default:
            break;
        }
    }
}