#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern char **environ;



//getenv环境变量

int pgv() {
    char* ms00 = NULL;
    putenv("USERAA=Miaomiaomiao");
    
    char* Content_1 = getenv("USERAA");
    printf("%s\n", Content_1);
    return 0;
}


//模拟 unsetenv() 逻辑

int suv() {
    int ms00 = 0;
    const char *ms01 = "USERAA";
    //读取字符串长度；
    size_t len = strlen(ms01);

    for(ms00; environ[ms00] != NULL; ){
        //判断+ “=”号匹配
        if (strncmp(environ[ms00],ms01,len) == 0 && environ[ms00][len] == '=')
        {
            for (int ms02 = ms00; environ[ms02] != NULL; ms02++)
            {
                environ[ms02] = environ[ms02 + 1];
            }
            
        } else {
            ms00++;
        }

    }
    return 0;
}

int bl() {
    int ms01 = 0;
    for(ms01; environ[ms01] != NULL ;ms01++ ){
        printf("%s\n",environ[ms01]);
    }
}



int main() {
    pgv();
    printf("\n————————————————————— 第一次遍历环境变量包含“USERAA” —————————————————————\n");
    bl();
    printf("\n————————————————————— 删除环境变量“USERAA” —————————————————————\n");
    suv();
    printf("\n————————————————————— 第二次遍历环境变量不包含“USERAA” —————————————————————\n");
    bl();
    return 0;
}