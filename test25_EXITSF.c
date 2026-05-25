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

static void ex1(void) //注册atexit类型退出处理程序ex1
{
    printf("执行到ex1\n");
}

static void ex2(void)
{
    printf("执行到ex2\n");
}

static void ex3(int exstatus,void *arg) //注册on_exit类型退出处理程序
{
    printf("执行到ex3\n");
}

int main(int argc,char *argv[]){
    if (atexit(ex1) != 0)   //注册退出处理程序ex1 由后入先出顺序在进程终止时执行ex1 下面的on_exit同理
    {
        errExit("atexit1");
    }
    
    if (atexit(ex2) != 0) //按照惯例 进程正常终止的状态码为0 所以以≠0检测进行错误检查
    {
        errExit("atexit2");
    }

    if (atexit(ex1) != 0)
    {
        errExit("atexit3");
    }

    if (on_exit(ex3,(void*)6) != 0) //ex3函数包含两个参数 第一个是下面的exit(9)的状态码9 第二个一个是(void*)6 -[原arg]- 的拷贝 ————void*(类型转换运算符)：将任何类型指针或整数转换为 void* 类型(通用指针)
    {
        errExit("on_exit");
    }
    
    exit(9);
}