// 系统调用vfork()使子进程优先执行

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>  // 必须包含这个头文件才能使用 wait()
#include <fcntl.h>     // 必须包含这个头文件才能使用 fcntl, O_APPEND 等

int main(int argc, char* argv[]){
    int istack = 222;
    switch (vfork())
    {
    case -1:
        perror("vfork");
        exit(EXIT_FAILURE);
    
    case 0:
    sleep(3); //休眠/等待3秒 实际上因为是vfork()，就算你用永远休眠 也不会出触发父进程 这是为了保证子进程的优先级。

        write(STDOUT_FILENO,"Child executing\n",16);
        istack *= 3;
        _exit(EXIT_SUCCESS);
    
    default:
        write(STDOUT_FILENO,"Parent executing\n",17);
        printf("istack=%d\n",istack);
        exit(EXIT_SUCCESS);
    }
}