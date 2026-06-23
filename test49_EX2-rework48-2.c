#include "semun.h"              // 包含 semun 联合体的定义
#include "svshm_xfr.h"          // 包含共享内存传输相关的定义和函数声明

int
main(int argc, char *argv[])
{
    int semid, shmid, bytes, xfrs; // 声明信号集 ID、共享内存 ID、传输的字节数和传输的次数变量
    struct shmseg *shmp;            // shmseg 结构体指针变量，用于访问共享内存中的数据
    union semun dummy;          // 声明 semun 联合体变量，用于 semctl 函数的参数, union和struct的区别在于，union中的所有成员共享同一块内存，而struct中的每个成员都有自己的内存空间。。

    // 系统调用semget，创建一个新的信号集或获取一个已存在的信号集的 ID。

    semid = semget(SEM_KEY, 2, IPC_CREAT | OBJ_PERMS); // semget 参数：SEM_KEY 信号集的键值，2 信号集中的信号数量，IPC_CREAT 如果信号集不存在则创建，OBJ_PERMS 设置权限
    if (semid == -1)
        errExit("semget");

    if (initSemAvailable(semid, WRITE_SEM) == -1) // 自定义函数initSemAvailable ，初始化指定信号集中的某个信号为可用状态,可用状态指的是该信号的值被设置为1，表示可以被进程使用。
        errExit("initSemAvailable");
    if (initSemInUse(semid, READ_SEM) == -1) // 自定义函数initSemInUse，初始化指定信号集中的某个信号为不可用状态,不可用状态指的是该信号的值被设置为0，表示当前不可被进程使用。
        errExit("initSemInUse");

    // 系统调用shmget，创建一个新的共享内存段或获取一个已存在的共享内存段的 ID。

    shmid = shmget(SHM_KEY, sizeof(struct shmseg), IPC_CREAT | OBJ_PERMS); // shmget 参数：SHM_KEY 共享内存的键值，sizeof(struct shmseg) 共享内存的大小，IPC_CREAT 如果共享内存不存在则创建，OBJ_PERMS 设置权限。
    if (shmid == -1)
        errExit("shmget");

    shmp = shmat(shmid, NULL, 0); // 系统调用shmat，用于将共享内存段附加到调用进程的地址空间。它的参数包括共享内存段的 ID（shmid），一个指针（shmaddr）用于指定附加的地址（NULL 表示由系统选择），以及一些标志（shmflg）。
    if (shmp == (void *) -1)
        errExit("shmat");

    for (xfrs = 0, bytes = 0; ; xfrs++, bytes += shmp->cnt) {
        if (reserveSem(semid, WRITE_SEM) == -1)        
            errExit("reserveSem");

        shmp->cnt = read(STDIN_FILENO, shmp->buf, BUF_SIZE);
        if (shmp->cnt == -1)
            errExit("read");

        if (releaseSem(semid, READ_SEM) == -1)         
            errExit("releaseSem");

        if (shmp->cnt == 0)
            break;
    }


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
