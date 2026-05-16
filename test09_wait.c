// 系统调用wait()返回值

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 必须包含这个头文件才能使用 wait()
#include <fcntl.h>     // 必须包含这个头文件才能使用 fcntl, O_APPEND 等

int py(int a,int b){

    int c;
    c = a + b;
    return 5;
    
}

int main(){
    pid_t childPid;
    int status;

    childPid = fork();
    if(childPid == -1){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (childPid == 0)
    {
        exit(py(3,9));
    }
    if (wait(&status) == -1)
    {
        perror("wait");
        exit(EXIT_FAILURE);
    }
    if (WIFEXITED(status)) {
        printf("子进程正常退出，返回的结果是: %d\n", WEXITSTATUS(status));
    } else {
        printf("子进程异常退出\n");
    }
    return 0;
}