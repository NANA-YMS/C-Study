#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

// 定义用于同步的用户自定义信号
#define SYNC_SIG SIGUSR1

// 空的信号处理函数：唯一的作用就是把进程从 sigsuspend 的睡眠中唤醒
static void
handler(int sig)
{
    /* 仅仅为了捕获信号，内部无需做任何事 */
}

int main(int argc, char *argv[])
{
    pid_t childPid;
    sigset_t blockMask, origMask, emptyMask;
    struct sigaction sa;

    // 关闭标准输出缓冲区，确保 printf 内容立刻吐到屏幕上，防止父子进程交错重叠
    setbuf(stdout, NULL);

    // 1. 初始化信号集，并将我们的同步信号 SYNC_SIG 锁住（阻塞）
    sigemptyset(&blockMask);
    sigaddset(&blockMask, SYNC_SIG);

    // 2. 筑起信号防护墙（注意：修复了原代码中末尾多余的分号，并改用标准宏 SIG_BLOCK）
    if (sigprocmask(SIG_BLOCK, &blockMask, &origMask) == -1) {
        perror("sigprocmask");
        exit(EXIT_FAILURE);
    }
    
    // 3. 设置信号处理函数
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART; // 确保被信号中断的慢速系统调用能自动重启
    sa.sa_handler = handler;
    if (sigaction(SYNC_SIG, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    // 4. 开始创建子进程
    switch (childPid = fork()) {
    case -1:
        perror("fork");
        exit(EXIT_FAILURE);

    case 0: /* ====== 子进程分支 ====== */
        // 原生标准打印，去除了书中自定义的 currTime 函数
        printf("[%ld] 子进程：已经启动，开始执行某项关键工作...\n", (long)getpid());
        
        sleep(2); /* 模拟子进程正在辛勤工作（持续2秒） */
        
        printf("[%ld] 子进程：工作完成！准备向父进程发送同步信号...\n", (long)getpid());
        
        // 向父进程发送 SIGUSR1 信号，宣告自己完工
        if (kill(getppid(), SYNC_SIG) == -1) {
            perror("kill");
            _exit(EXIT_FAILURE);
        }
        
        // 子进程可以继续做其他事情，这里选择直接安全退出
        _exit(EXIT_SUCCESS);

    default: /* ====== 父进程分支 ====== */
        printf("[%ld] 父进程：进入等待状态，死等子进程的信号...\n", (long)getpid());
        
        // 5. 准备一个空的信号集，用于在 sigsuspend 中临时解除所有拦截
        sigemptyset(&emptyMask);
        
        // 6. 核心互锁：放开防护墙并瞬间进入绝对休眠，等待子进程用信号将自己唤醒
        if (sigsuspend(&emptyMask) == -1 && errno != EINTR) {
            perror("sigsuspend");
            exit(EXIT_FAILURE);
        }
        
        // 能走到这一行，说明父进程已经被子进程的 kill 信号成功“震醒”了
        printf("[%ld] 父进程：成功收到信号！孩子已经完工，老子继续往下走。\n", (long)getpid());
        
        // 7. 善后工作：将信号掩码恢复到最初的状态（解开对 SYNC_SIG 的单向拦截）
        if (sigprocmask(SIG_SETMASK, &origMask, NULL) == -1) {
            perror("sigprocmask");
            exit(EXIT_FAILURE);
        }
        
        // 父进程收尾，圆满退出
        exit(EXIT_SUCCESS);
    }
}