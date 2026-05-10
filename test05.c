#include <string.h>
#include <stdio.h>

extern char **environ;

/*
int main() {
    const char *target = "USERAA";
    size_t len = strlen(target);

    for (int MS00 = 0; environ[MS00] != NULL; ) {
        // 1. 比较前 len 个字符是否匹配
        // 2. 并且确认匹配后的下一个字符是 '='
        if (strncmp(environ[MS00], target, len) == 0 && environ[MS00][len] == '=') {
            
            // 匹配到了，开始平移覆盖
            for (int MS02 = MS00; environ[MS02] != NULL; MS02++) {
                environ[MS02] = environ[MS02 + 1];
            }
            // 注意：这里不执行 MS00++，因为新的 environ[MS00] 需要重新检查
            
        } else {
            MS00++; // 没匹配到，移动到下一个索引
        }
    }
    return 0;
}
*/


int main() {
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