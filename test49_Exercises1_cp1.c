#define _GNU_SOURCE

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>     // 包含文件控制相关函数
#include <sys/mman.h>  // 包含内存映射相关函数
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

static void errExit(char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

int main(int argc, char* argv[]) {
    char *p; // 声明指针变量，储存动态分配的内存地址
    char *p_copy; // 声明另一个指针变量，用于复制内存内容
    int fd; // 声明文件描述符变量
    int fd_copy; // 声明另一个文件描述符变量，用于复制文件
    struct stat sb; // 声明 stat 结构体变量

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <output>\n", argv[0]); // 输出使用说明，提示用户需要提供两个参数：输入文件和输出文件
        exit(EXIT_FAILURE);
    }

    fd = open(argv[1], O_RDONLY); // 打开当前源文件，获取文件描述符
    if (fd == -1)
        errExit("open"); // 如果打开文件失败，输出错误信息并退出
    
    if (fstat(fd,&sb))
        errExit("fstat"); // 获取文件状态信息失败，输出错误信息并退出
    
    p = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0); // 将文件映射到内存
    
    if (p == MAP_FAILED)
        errExit("mmap"); // 映射文件失败，输出错误信息并退出

    fd_copy = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, sb.st_mode); // 创建一个新的文件,O_RDWR 读写模式，O_CREAT 如果文件不存在则创建，O_TRUNC 如果文件已存在则截断为0长度，并设置权限与原文件相同
    if (fd_copy == -1)
        errExit("open"); // 打开文件失败，输出错误信息并退出

    if (ftruncate(fd_copy, sb.st_size) == -1) // 创建一个新的文件，并设置其大小与原文件相同
        errExit("ftruncate"); // 截断文件失败，输出错误信息并退出

    if ((p_copy = mmap(NULL, sb.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd_copy, 0)) == MAP_FAILED) // 将新文件映射到内存，准备写入数据
        errExit("mmap"); // 映射文件失败，输出错误信息并退出

    memcpy(p_copy, p, sb.st_size); // 将原文件内容复制到新文件中

    munmap(p, sb.st_size); // 解除原文件的内存映射
    munmap(p_copy, sb.st_size); // 解除新文件的内存映射

    close(fd); // 关闭原文件的文件描述符
    close(fd_copy); // 关闭新文件的文件描述符

    return 0; // 程序成功结束
}