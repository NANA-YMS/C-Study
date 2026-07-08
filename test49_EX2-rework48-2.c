#include "se:un.h"     /* 定义 semun 联合体，供 semctl 使用 */
#include "svshm_xfr.h"
#include "/svshm_xfr"

int
main(int argc, char *argv[])
{
    int semid, shmid, bytes, xfrs;
    struct shmseg *shmp;
    union semun dummy;

    /* main 函数用途：
       作为 writer 进程，把标准输入的数据分块写入 System V 共享内存，
       并使用两个二进制信号量与 reader 进程交替同步访问。

       参数说明：
       argc：命令行参数个数，本程序未使用。
       argv：命令行参数数组，本程序未使用。 */

    /* 创建一个包含两个信号量的信号量集，并初始化为让 writer 先访问共享内存。 */

    semid = semget(SEM_KEY, 2, IPC_CREAT | OBJ_PERMS);
    if (semid == -1)
        errExit("semget");

    if (initSemAvailable(semid, WRITE_SEM) == -1)
        errExit("initSemAvailable");
    if (initSemInUse(semid, READ_SEM) == -1)
        errExit("initSemInUse");

    /* 创建共享内存，并附加到系统自动选择的地址。 */

    shmid = shmget(SHM_KEY, sizeof(struct shmseg), IPC_CREAT | OBJ_PERMS);
    if (shmid == -1)
        errExit("shmget");

    shmp = shmat(shmid, NULL, 0);
    if (shmp == (void *) -1)
        errExit("shmat");

    /* 将标准输入中的数据分块传输到共享内存。 */

    for (xfrs = 0, bytes = 0; ; xfrs++, bytes += shmp->cnt) {
        /* 等待轮到 writer 进行写入。 */
        if (reserveSem(semid, WRITE_SEM) == -1)
            errExit("reserveSem");

        shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
        if (shmp->cnt == -1)
            errExit("read");

        /* 释放读信号量，把控制权交给 reader。 */
        if (releaseSem(semid, READ_SEM) == -1)
            errExit("releaseSem");

        /* 是否已经到达 EOF？这里在把控制权交给 reader 之后再判断，
           这样 reader 才能看到 shmp->cnt 里的 0 值。 */

        if (shmp->cnt == 0)
            break;
    }

    /* 等待 reader 再次把控制权交还给 writer。
       这样可以确认 reader 已完成处理，然后删除 IPC 对象。 */

    if (reserveSem(semid, WRITE_SEM) == -1)
        errExit("reserveSem");

    if (semctl(semid, 0, IPC_RMID, dummy) == -1)
        errExit("semctl");
    if (shmdt(shmp) == -1)
        errExit("shmdt");
    if (shmctl(shmid, IPC_RMID, 0) == -1)
        errExit("shmctl");

    fprintf(stderr, "Sent %d bytes (%d xfrs)\n", bytes, xfrs);
    exit(EXIT_SUCCESS);
}
