// 编写一个程序来测量管道的带宽-使用SYSTEM V 消息队列
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <errno.h>

// 定义消息结构体
struct msg_buffer {
    long msg_type; // 消息类型
    char msg_text[]; // 消息内容
};

int main(int argc, char *argv[]) {
    pid_t cpid; // 子进程ID
    long long msg_num = atoll(argv[1]); // 消息数
    long long msg_size = atoll(argv[2]); // 每条消息的大小
    long long overall_bytes = (long long)msg_size * msg_num; // 总数据大小
    struct msg_buffer *msg = malloc(sizeof(long) + msg_size); // 分配一个堆缓冲区来存储消息

    // 创建消息队列
    int msgqid = msgget(IPC_PRIVATE, 0660 | IPC_CREAT); // 创建一个新的消息队列，参数IPC_PRIVATE表示创建一个新的唯一的消息队列，0660表示权限为读写，IPC_CREAT表示如果消息队列不存在则创建它。
    if (msgqid == -1) {
        perror("msgget error");
        exit(EXIT_FAILURE);
    }
    printf("消息队列创建成功-ID: %d\n", msgqid); // 输出消息队列ID
    

    switch (fork())
    {
    case -1:
        perror("fork");
        exit(EXIT_FAILURE);
        break;
    case 0:
        // 子进程 写入消息队列
        msg.msg_type = 1; // 设置消息类型为1
        msgsnd(msgqid, &msg, buffer_size, 0); // 向消息队列发送数据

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