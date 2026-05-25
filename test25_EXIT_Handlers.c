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

static void atexitFunc1(void)
{
    printf("atexit function 1 called\n"); // atexit返回函数
}

static void atexitFunc2(void)
{
    printf("atexit function 2 called\n"); // atexit返回函数
}

static void onexitFunc(int exitStatus, void *arg) // on_exit返回函数
{
    printf("on_exit function called: status=%d, arg=%ld\n", exitStatus, (long)arg);
}

int main(int argc, char *argv[])
{
    if (on_exit(onexitFunc, (void *) 10) != 0)
        fatal("on_exit 1");
        
    if (atexit(atexitFunc1) != 0)
        fatal("atexit 1");
        
    if (atexit(atexitFunc2) != 0)
        fatal("atexit 2");
        
    if (on_exit(onexitFunc, (void *) 20) != 0)
        fatal("on_exit 2");

    exit(2);
}