// fork()之后，父、子进程竞争输出信息 

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 必须包含这个头文件才能使用 wait()
#include <fcntl.h>     // 必须包含这个头文件才能使用 fcntl, O_APPEND 等

int main(int argc,char* argv[])
{
    int numchild,j;
    pid_t childpid;

    if(argc > 1 && strcmp(argv[1],"help") == 0)
        {
    fprintf(stderr, "Usage: %s [num-children]\n", argv[0]);
    exit(EXIT_FAILURE);
    }
    
    numchild = (argc > 1) ? atoi(argv[1]) : 1; 
    if (numchild <= 0) numchild = 1; // 简易的手动范围检查
    
    setbuf(stdout,NULL);

    for (j  = 0; j < numchild; j++)
    {
        switch (childpid = fork())
        {
        case -1:
            perror("fork");
            exit(EXIT_FAILURE);
        
        case 0:
            printf("%d child\n",j);
            _exit(EXIT_SUCCESS);
        
        default:
            printf("%d parent\n", j);
            wait(NULL);
            break;
        }
    }
    exit(EXIT_SUCCESS);
}