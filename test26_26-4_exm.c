#include <signal.h>
#include <string.h>
#include <libgen.h>             /* For basename() declaration */ //注意此为作者自定义宏
#include "tlpi_hdr.h"           //注意此为作者自定义宏

#define CMD_SIZE 200

pid_t childPid;
pid_t fatherPid;

/*
static void oneexit(int sig1,void *arg){
    kill(fatherPid,SIGCHLD);
}
*/ //多此一举 子进程退出自动向父进程发出该信号...

static void handler(int sig){

}

int
main(int argc, char *argv[])
{
    struct sigaction mama;
    sigset_t fmask,emask;
    char cmd[CMD_SIZE];

    setbuf(stdout, NULL);       /* Disable buffering of stdout */

    memset(&mama,0,sizeof(mama));
    mama.sa_handler = handler;
    mama.sa_flags = SA_RESETHAND; //要是再看不到这个标志说什么信号会影响到后面的system我弄死你

    sigemptyset(&emask);
    sigemptyset(&fmask);
    sigaddset(&fmask,SIGCHLD);
    sigprocmask(SIG_SETMASK,&fmask,NULL);
    sigaction(SIGCHLD,&mama,NULL); //注册信号

    printf("Parent PID=%ld\n", (long) getpid());

    switch (childPid = fork()) {
    case -1:
        errExit("fork");

    case 0:     /* Child: immediately exits to become zombie */
        printf("Child (PID=%ld) exiting\n", (long) getpid());
        _exit(EXIT_SUCCESS);

    default:    /* Parent */
        sigsuspend(&emask);
        snprintf(cmd, CMD_SIZE, "ps | grep %s", basename(argv[0]));
        sigprocmask(SIG_SETMASK,&emask,NULL);
        system(cmd);            /* View zombie child */

        /* Now send the "sure kill" signal to the zombie */

        if (kill(childPid, SIGKILL) == -1)
            errMsg("kill");
        sleep(3);               /* Give child a chance to react to signal */
        printf("After sending SIGKILL to zombie (PID=%ld):\n", (long) childPid);
        system(cmd);            /* View zombie child again */

        exit(EXIT_SUCCESS);
    }
}
