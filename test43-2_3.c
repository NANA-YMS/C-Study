// 编写一个程序来测量管道的带宽-使用SYSTEM V 消息队列
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int pipefd[2];  // 管道端口描述符
    pid_t cpid; // 子进程ID
    long long num_bytes = atoll(argv[1]); // 数据块数
    long long buffer_size = atoll(argv[2]); // 数据块的大小
    long long overall_bytes = (long long)num_bytes * buffer_size; // 总数据大小
    char *buffer = malloc(buffer_size); // 分配一个堆缓冲区来存储数据

    if (pipe(pipefd) == -1) { // 创建管道
        perror("pipe");
        exit(EXIT_FAILURE);
    }
    

    switch (fork())
    {
    case -1:
        perror("fork");
        exit(EXIT_FAILURE);
        break;
    case 0:
        // 子进程 写入管道
        close(pipefd[0]); // 关闭读端
        // 在这里可以添加子进程的逻辑
        for (long long i = 0; i < overall_bytes; i = i + buffer_size) // 向管道写入数据，每次写一个块大小，直到数据传输完毕。
        {
            long long bytes_to_write = (overall_bytes - i) < buffer_size ? (overall_bytes - i) : buffer_size; // 计算剩余数据大小
            if (write(pipefd[1], buffer, bytes_to_write) == -1)
            {
                perror("write");
                exit(EXIT_FAILURE);
            }
        }
        close(pipefd[1]); // 关闭写端
        free(buffer); // 释放缓冲区
        exit(EXIT_SUCCESS);
        break;
    
    default:
        // 父进程 从管道读取
        close(pipefd[1]); // 关闭写端
        struct timespec start, end;

        clock_gettime(CLOCK_MONOTONIC, &start); // 获取当前时间，开始计时
        
        // 在这里可以添加父进程的逻辑
        for (long long i = 0; i < overall_bytes; i = i + buffer_size) // 从管道读取数据，每次读一个块大小，直到数据传输完毕。
        {
            long long bytes_to_read = buffer_size; // 计算剩余数据大小
            if (read(pipefd[0], buffer, bytes_to_read) == -1)
            {
                perror("read");
                exit(EXIT_FAILURE);
            }
        }

        clock_gettime(CLOCK_MONOTONIC, &end); // 获取当前时间，结束计时
        double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9; // 计算时间差
        double bandwidth = overall_bytes / elapsed_time; // 计算带宽
        printf("时间差: %f s, 带宽: %f MB/s\n", elapsed_time, bandwidth / (1024 * 1024)); // 输出时间差和带宽

        close(pipefd[0]); // 关闭读端
        free(buffer); // 释放缓冲区
        wait(NULL); // 等待子进程结束
        break;
    }
    return 0;
}