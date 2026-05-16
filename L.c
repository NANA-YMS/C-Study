#include <stdio.h>   // 标准输入输出头文件
#include <stdlib.h>  // exit() 函数需要
#include <unistd.h>  // environ 变量声明需要

extern char **environ;  // 声明环境变量数组

int main() {
    /*
    char **n1;
    char *getenv(const char *name);
    for (n1 = environ; *n1 != NULL; n1++) {
        puts(*n1);
    }
    */
    printf("PATH：%s\n",getenv("PATH"));
    return (EXIT_FAILURE);
}

//unsetenv("BYE");

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    // 设置环境变量 BYEE=HELLO WORLD
    // 1 = 如果已存在，覆盖它
    if (setenv("BYEE", "HELLO WORLD", 1) == -1) {
        perror("setenv failed");  // 标准错误提示
        exit(1);
    }

    // 打印看看是否成功
    printf("设置成功！BYEE = %s\n", getenv("BYEE"));

    return 0;
}