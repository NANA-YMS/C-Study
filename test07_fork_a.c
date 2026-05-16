// 系统调用fork()-进程物理地址独立

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

static int idata = 111;

int main(){
    int istack =222;
    pid_t childPid;

    switch (childPid = fork())
    {
    case -1:
        perror("fork");
        exit(EXIT_FAILURE);
    case 0:
        idata *= 3;
        istack *= 3;
        break;
    default:
        sleep(3);
        break;
    }


    printf("PID=%ld %s idata=%d istack=%d\n",(long) getpid(),
        (childPid == 0) ? "(child)":"(parent)",idata,istack);
        
    exit(EXIT_FAILURE);
}

//值得一提的是此处隐性内涵的一个技术名为写时复制COW（Copy-on-Write）