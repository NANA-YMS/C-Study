/*使用消息队列通信测试带宽*/
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <sys/msg.h>
#include <time.h>
#include <sys/wait.h>

struct msgid_ds
{
    long mtype; // 消息类型
    char mtext[1024]; // 消息内容
};


int main(int argc, char *argv[]) {

    if (argc < 3)
    {
        printf("Usage: %s <num_messages> <message_size>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    long num_messages = atoll(argv[1]); // 消息数
    long message_size = atoll(argv[2]); // 每条消息的大小
    char *buffer = malloc(message_size); // 分配一个堆缓冲区来存储消息
    long overall_bytes = (long)message_size * num_messages; // 总数据大小
    key_t key; // 消息队列键值
    int msgid; // 消息队列ID
    struct msgid_ds msg_info; // 消息队列信息结构体
    key = ftok(".", 'a'); // 生成消息队列键值
    if (key == -1) {
        perror("ftok");
        exit(EXIT_FAILURE);
    }
    

    switch (fork())
    {
    case -1:
        perror("fork");
        exit(EXIT_FAILURE);
        break;
    case 0:
        // 子进程
        sleep(3); // 等待父进程创建消息队列
        msgid = msgget(key, 0666); // 获取消息队列ID
        if (msgid == -1) {
            perror("msgget");
            exit(EXIT_FAILURE);
        }
        
        struct timespec start, end; // 定义开始时间和结束时间变量
        clock_gettime(CLOCK_MONOTONIC, &start); // 获取开始时间

        for (long i = 0; i < num_messages; i ++) // 从消息队列接收数据，每次接收一个消息大小，直到数据传输完毕。
        {
            if (msgrcv(msgid, &msg_info, message_size, 1, 0) == -1) // 接收消息
            {
                perror("msgrcv");
                exit(EXIT_FAILURE);
            }
        }

        if (msgctl(msgid, IPC_RMID, NULL) == -1) // 删除消息队列
        {
                perror("msgctl");
                exit(EXIT_FAILURE);
        }

        clock_gettime(CLOCK_MONOTONIC, &end); // 获取结束时间
        double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9; // 计算传输时间
        double bandwidth = overall_bytes / elapsed_time; // 计算带宽
        printf("子进程接收完毕，共接收 %ld 字节数据，耗时 %.6f 秒，带宽 %.2f 字节/秒\n", overall_bytes, elapsed_time, bandwidth); // 输出接收完毕信息
        exit(EXIT_SUCCESS);
        
        break;
    
    default:
        // 父进程
        msgid = msgget(key, IPC_CREAT | 0666); // 创建消息队列
        if (msgid == -1) {
            perror("msgget");
            exit(EXIT_FAILURE);
        }
        
        for (long i = 0; i < num_messages; i ++) // 向消息队列发送数据，每次发送一个消息大小，直到数据传输完毕。
        {
            long msg_ts = message_size; // 每次发送固定大小的消息
            msg_info.mtype = 1; // 设置消息类型为1
            memcpy(msg_info.mtext, buffer, msg_ts); // 设置消息内容
            if (msgsnd(msgid, &msg_info, msg_ts, 0) == -1) // 发送消息
            {
                perror("msgsnd");
                exit(EXIT_FAILURE);
            }
        }
        printf("父进程发送完毕，共发送 %ld 字节数据\n", overall_bytes); // 输出发送完毕信息
        wait(NULL); // 等待子进程结束
        exit(EXIT_SUCCESS);
        break;
    }

    return 0;
}