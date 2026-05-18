#define _GNU_SOURCE

#include <errexit.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 包含 wait()
#include <fcntl.h>     // 包含 fcntl, O_APPEND 等
#include <signal.h>    // 包含信号处理相关函数
#include <errno.h>     // 包含 errno 和 EINTR 宏定义

void printSigset(FILE* of, const char* prefix, const sigset_t* sigset)
{
    int sig, cnt;
    
    cnt = 0;
    for(sig = 1; sig < NSIG; sig++)
    {
            if (sigismember(sigset, sig))
            {
                cnt++;
                fprintf(of, "%s%d (%s)\n", prefix, sig, strsignal(sig));
            }
            
    }

    if(cnt == 0)
        fprintf(of,"%s < empty signal set > \n", prefix);
}

int printSigMask(FILE* of, const char* msg)
{
    sigset_t currMask;
    
    if(msg != NULL)
        fprintf(of, "%s", msg);

    if(sigprocmask(SIG_BLOCK, NULL, &currMask) == -1)
        return -1;
    
    printSigset(of, "\t\t", &currMask);

    return 0;
}

int printPendingSigs(FILE* of, const char* msg)
{
    sigset_t pendingSigs;
    if (msg != NULL)
        fprintf(of,"%s",msg)

    if (sigpending(&pendingSigs) == -1) //返回目前进程的等待信号集，然后将其写入pendingSigs;
        return -1;

    printfSigset(of,"\t\t",&pending)
        
}