/*************************************************************************\
*                  Copyright (C) Michael Kerrisk, 2016.                   *
*                                                                         *
* This program is free software. You may use, modify, and redistribute it *
* under the terms of the GNU General Public License as published by the   *
* Free Software Foundation, either version 3 or (at your option) any      *
* later version. This program is distributed without any warranty.  See   *
* the file COPYING.gpl-v3 for details.                                    *
\*************************************************************************/

/* Listing 44-7 */

/* fifo_seqnum_server.c

   An example of a server using a FIFO to handle client requests.
   The "service" provided is the allocation of unique sequential
   numbers. Each client submits a request consisting of its PID, and
   the length of the sequence it is to be allocated by the server.
   The PID is used by both the server and the client to construct
   the name of the FIFO used by the client for receiving responses.

   The server reads each client request, and uses the client's FIFO
   to send back the starting value of the sequence allocated to that
   client. The server then increments its counter of used numbers
   by the length specified in the client request.

   See fifo_seqnum.h for the format of request and response messages.

   The client is in fifo_seqnum_client.c.
*/
#include <signal.h>
#include "fifo_seqnum.h"

int
main(int argc, char *argv[])
{
    int serverFd, dummyFd, clientFd; //定义三个整型变量，分别用于存储服务器端FIFO的文件描述符、一个额外的写文件描述符以及客户端FIFO的文件描述符。
    char clientFifo[CLIENT_FIFO_NAME_LEN];  //定义一个字符数组，用于存储客户端FIFO的名称，长度为CLIENT_FIFO_NAME_LEN。
    struct request req; //定义一个结构体变量req，用于存储客户端发送的请求信息，包括客户端的PID和所需序列的长度。
    struct response resp; //定义一个结构体变量resp，用于存储服务器发送给客户端的响应信息，包括分配给客户端的序列的起始值。
    int seqNum = 0;                     //定义一个整型变量seqNum，并初始化为0，用于跟踪服务器分配的序列号的当前值。

    /* Create well-known FIFO, and open it for reading */

    umask(0);                           //设置文件创建掩码为0，以确保创建的FIFO具有所需的权限。
    if (mkfifo(SERVER_FIFO, S_IRUSR | S_IWUSR | S_IWGRP) == -1  //创建一个命名管道（FIFO），其路径为SERVER_FIFO，并设置权限为用户可读写，组可写。如果创建失败且错误不是因为FIFO已存在，则调用errExit函数打印错误信息并退出程序。
            && errno != EEXIST)
        errExit("mkfifo %s", SERVER_FIFO);
    serverFd = open(SERVER_FIFO, O_RDONLY); //以只读方式打开服务器端FIFO，并将返回的文件描述符存储在serverFd中。如果打开失败，则调用errExit函数打印错误信息并退出程序。
    if (serverFd == -1)
        errExit("open %s", SERVER_FIFO);

    /* Open an extra write descriptor, so that we never see EOF */

    dummyFd = open(SERVER_FIFO, O_WRONLY);  //以只写方式打开服务器端FIFO，并将返回的文件描述符存储在dummyFd中。这样做是为了确保服务器端FIFO始终有一个写端存在，从而避免在没有客户端连接时出现EOF（文件结束）情况。如果打开失败，则调用errExit函数打印错误信息并退出程序。
    if (dummyFd == -1)
        errExit("open %s", SERVER_FIFO);

    /* Let's find out about broken client pipe via failed write() */

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)    errExit("signal");  //设置对SIGPIPE信号的处理方式为忽略（SIG_IGN），以便在向已关闭的客户端FIFO写入数据时不会导致程序终止。如果设置失败，则调用errExit函数打印错误信息并退出程序。
    //SIGPIPE信号通常在向一个已经关闭的管道或FIFO写入数据时产生。通过忽略这个信号，服务器可以在尝试写入客户端FIFO时捕获错误，而不会因为信号而终止。

    for (;;) {                         //无限循环，服务器将持续运行，等待客户端请求。每次循环迭代中，服务器会读取一个客户端请求，处理它，并发送响应。
        if (read(serverFd, &req, sizeof(struct request))    //从服务器端FIFO中读取客户端请求数据，并将其存储在req结构体中。如果读取的字节数不等于req结构体的大小，则表示读取失败或数据不完整，服务器会打印错误信息并继续等待下一个请求。
                != sizeof(struct request)) {
            fprintf(stderr, "Error reading request; discarding\n");
            continue;                   //继续等待下一个客户端请求。
        }

        snprintf(clientFifo, CLIENT_FIFO_NAME_LEN, CLIENT_FIFO_TEMPLATE,    //根据客户端请求中的PID，构建客户端FIFO的名称，并将其存储在clientFifo字符数组中。CLIENT_FIFO_TEMPLATE是一个格式字符串，用于生成客户端FIFO的路径。
                (long) req.pid);
        clientFd = open(clientFifo, O_WRONLY);  //以只写方式打开客户端FIFO，以便向客户端发送响应。如果打开失败，服务器会打印错误信息并继续等待下一个请求。
        if (clientFd == -1) {           //如果打开客户端FIFO失败，打印错误信息并继续等待下一个请求。
            errMsg("open %s", clientFifo);
            continue;
        }

        //所以上面的代码段中，服务器在接收到客户端请求后，会根据客户端的PID构建客户端FIFO的名称，并尝试打开该FIFO以便发送响应。如果打开失败，服务器会记录错误并继续等待下一个请求。

        resp.seqNum = seqNum;   //将当前的序列号赋值给响应结构体中的seqNum字段，以便发送给客户端。
        if (write(clientFd, &resp, sizeof(struct response)) //向客户端FIFO写入响应数据，包括分配给客户端的序列号。如果写入的字节数不等于resp结构体的大小，则表示写入失败，服务器会打印错误信息。
                != sizeof(struct response))
            fprintf(stderr, "Error writing to FIFO %s\n", clientFifo);  //打印错误信息，指示向客户端FIFO写入数据时发生错误。
        if (close(clientFd) == -1)  //关闭客户端FIFO的文件描述符。如果关闭失败，服务器会打印错误信息。
            errMsg("close");

        seqNum += req.seqLen;           //更新序列号，将其增加客户端请求中指定的序列长度，以便为下一个客户端请求分配新的序列号。
        //上述代码段中，服务器在成功向客户端发送响应后，会关闭客户端FIFO的文件描述符，并更新序列号，以便为下一个客户端请求分配新的序列号。整个过程确保了每个客户端都能获得唯一的序列号范围。
    }
}
