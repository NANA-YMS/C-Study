#include "svshm_xfr.h"

int
main(int argc, char *argv[])
{
    int semid, shmid, xfrs, bytes;
    struct shmseg *shmp;

    /* main 函数用途：
       作为 reader 进程，从 System V 共享内存中读取 writer 传入的数据，
       并使用两个二进制信号量与 writer 进程交替同步访问。

       参数说明：
       argc：命令行参数个数，本程序未使用。
       argv：命令行参数数组，本程序未使用。 */

    /* 获取 writer 创建的信号量集和共享内存的 ID。 */

    semid = semget(SEM_KEY, 0, 0);
    if (semid == -1)
        errExit("semget");

    shmid  = shmget(SHM_KEY, 0, 0);
    if (shmid == -1)
        errExit("shmget");

    /* 将共享内存设置为只读，因为当前进程只负责读取。 */

    shmp = shmat(shmid, NULL, SHM_RDONLY);
    if (shmp == (void *) -1)
        errExit("shmat");

    /* 将共享内存中的数据块传输到标准输出。 */

    for (xfrs = 0, bytes = 0; ; xfrs++) {
        /* 等待轮到 reader 读取。 */
        if (reserveSem(semid, READ_SEM) == -1)
            errExit("reserveSem");

        /* 如果 writer 已经遇到 EOF，就结束读取。 */
        if (shmp->cnt == 0)
            break;
        bytes += shmp->cnt;

        if (write(STDOUT_FILENO, shmp->buf, shmp->cnt) != shmp->cnt)
            fatal("partial/failed write");

        /* 释放写信号量，把控制权交回给 writer。 */
        if (releaseSem(semid, WRITE_SEM) == -1)
            errExit("releaseSem");
    }

    if (shmdt(shmp) == -1)
        errExit("shmdt");

    /* 再给 writer 一次执行机会，这样它可以完成清理工作。 */

    if (releaseSem(semid, WRITE_SEM) == -1)
        errExit("releaseSem");

    fprintf(stderr, "Received %d bytes (%d xfrs)\n", bytes, xfrs);
    exit(EXIT_SUCCESS);
}
