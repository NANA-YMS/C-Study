/*************************************************************************\
*                  Copyright (C) Michael Kerrisk, 2016.                   *
*                                                                         *
* This program is free software. You may use, modify, and redistribute it *
* under the terms of the GNU General Public License as published by the   *
* Free Software Foundation, either version 3 or (at your option) any      *
* later version. This program is distributed without any warranty.  See   *
* the file COPYING.gpl-v3 for details.                                    *
\*************************************************************************/

/* Listing 44-8 */

/* fifo_seqnum_client.c

   A simple client that uses a well-known FIFO to request a (trivial)
   "sequence number service". This client creates its own FIFO (using a
   convention agreed upon by client and server) which is used to receive a reply
   from the server. The client then sends a request to the server consisting of
   its PID and the length of the sequence it wishes to be allocated. The client
   then reads the server's response and displays it on stdout.

   See fifo_seqnum.h for the format of request and response messages.

   The server is in fifo_seqnum_server.c.
*/
#include "fifo_seqnum.h"

static char clientFifo[CLIENT_FIFO_NAME_LEN];   //定义一个静态字符数组clientFifo，用于存储客户端FIFO的名称，长度为CLIENT_FIFO_NAME_LEN。这个FIFO名称是根据客户端的PID生成的，用于接收服务器的响应。

static void             //定义一个静态函数removeFifo，用于在程序退出时删除客户端FIFO
removeFifo(void)    //void指定该函数不接受任何参数，也不返回任何值。它的主要功能是清理资源，确保在程序退出时不会留下不必要的FIFO文件。
{
    unlink(clientFifo); //调用unlink函数删除客户端FIFO文件，以清理资源。unlink函数用于删除文件或FIFO，确保在程序退出时不会留下不必要的FIFO文件。
}

int
main(int argc, char *argv[])
{
    int serverFd, clientFd; //定义两个整型变量，分别用于存储服务器端FIFO的文件描述符和客户端FIFO的文件描述符。
    struct request req; //定义一个结构体变量req，用于存储客户端发送的请求信息，包括客户端的PID和所需序列的长度。
    struct response resp;   //定义一个结构体变量resp，用于存储服务器发送给客户端的响应信息，包括分配给客户端的序列的起始值。

    if (argc > 1 && strcmp(argv[1], "--help") == 0) //检查命令行参数，如果第一个参数是"--help"，则调用usageErr函数打印用法信息并退出程序。
        usageErr("%s [seq-len...]\n", argv[0]); //usageErr函数用于显示程序的正确使用方法，帮助用户了解如何运行客户端程序。

    //上述代码段中，客户端程序首先检查命令行参数，如果用户请求帮助信息，则显示用法说明。接下来，客户端将创建一个唯一的FIFO名称，用于接收服务器的响应，并在程序退出时确保删除该FIFO，以避免资源泄漏。

    umask(0);                   //设置文件创建掩码为0，以确保创建的FIFO具有所需的权限。
    snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,    //根据客户端的PID，构建客户端FIFO的名称，并将其存储在clientFifo字符数组中。CLIENT_FIFO_TEMPLATE是一个格式字符串，用于生成客户端FIFO的路径。 CLENT_FIFO_NAME_LEN是clientFifo数组的长度，确保不会发生缓冲区溢出。
            (long) getpid());
    if (mkfifo(clientFifo, S_IRUSR | S_IWUSR | S_IWGRP) == -1   //创建一个命名管道（FIFO），其路径为clientFifo，并设置权限为用户可读写，组可写。如果创建失败且错误不是因为FIFO已存在，则调用errExit函数打印错误信息并退出程序。
                && errno != EEXIST)
        errExit("mkfifo %s", clientFifo);

    if (atexit(removeFifo) != 0)    //atexit函数用于注册一个在程序正常退出时调用的函数，这里注册了removeFifo函数，以确保在程序退出时删除客户端FIFO。如果注册失败，则调用errExit函数打印错误信息并退出程序。
        errExit("atexit");

    //上述代码段中，客户端程序创建了一个唯一的FIFO名称，并尝试创建该FIFO。如果创建失败且错误不是因为FIFO已存在，则打印错误信息并退出程序。接着，客户端注册了一个退出处理函数removeFifo，以确保在程序退出时删除客户端FIFO，避免资源泄漏。

    req.pid = getpid(); //将当前进程的PID赋值给请求结构体中的pid字段，以便服务器能够识别客户端并将响应发送回正确的FIFO。
    req.seqLen = (argc > 1) ? getInt(argv[1], GN_GT_0, "seq-len") : 1;  //根据命令行参数设置请求结构体中的seqLen字段。如果用户提供了一个参数，则使用getInt函数将其转换为整数，并确保其大于0；如果没有提供参数，则默认设置为1。

    serverFd = open(SERVER_FIFO, O_WRONLY); //以只写方式打开服务器端FIFO，并将返回的文件描述符存储在serverFd中。如果打开失败，则调用errExit函数打印错误信息并退出程序。
    if (serverFd == -1)
        errExit("open %s", SERVER_FIFO);

    if (write(serverFd, &req, sizeof(struct request)) !=    //向服务器端FIFO写入请求数据，包括客户端的PID和所需序列的长度。如果写入的字节数不等于req结构体的大小，则表示写入失败，客户端会调用fatal函数打印错误信息并退出程序。
            sizeof(struct request))
        fatal("Can't write to server");

    //上述代码段中，客户端程序将当前进程的PID和所需序列的长度封装在请求结构体中，并通过服务器端FIFO发送给服务器。如果写入失败，客户端会打印错误信息并退出程序。

    clientFd = open(clientFifo, O_RDONLY);  //以只读方式打开客户端FIFO，以便接收服务器的响应。如果打开失败，则调用errExit函数打印错误信息并退出程序。
    if (clientFd == -1)
        errExit("open %s", clientFifo);

    if (read(clientFd, &resp, sizeof(struct response))  //从客户端FIFO中读取服务器的响应数据，并将其存储在resp结构体中。如果读取的字节数不等于resp结构体的大小，则表示读取失败，客户端会调用fatal函数打印错误信息并退出程序。
            != sizeof(struct response))
        fatal("Can't read response from server");

    printf("%d\n", resp.seqNum);
    exit(EXIT_SUCCESS);
    //上述代码段中，客户端程序打开了客户端FIFO以接收服务器的响应，并从中读取响应数据。如果读取失败，客户端会打印错误信息并退出程序。最后，客户端将服务器分配的序列号打印到标准输出，并正常退出程序。
}
