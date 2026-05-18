#ifndef ERR_EXIT_H
#define ERR_EXIT_H

#include <stdio.h>
#include <stdlib.h>

static inline void errExit(const char* txt) {
    perror(txt);          // 正确使用 perror，只传一个字符串参数
    exit(EXIT_FAILURE);   // 退出程序
}

#endif