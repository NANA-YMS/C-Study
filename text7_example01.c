#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_ALLOCS 1000000

// 辅助函数：将字符串安全地转换为正整数，替代原书中的 getInt()
long parse_int(const char *arg, const char *name) 
{
    char *endptr;
    errno = 0;
    long val = strtol(arg, &endptr, 10);

    // 检查是否转换成功，以及是否为正整数
    if (errno != 0 || *endptr != '\0' || val <= 0) {
        fprintf(stderr, "错误: 参数 '%s' 必须是一个大于 0 的整数: %s\n", name, arg);
        exit(EXIT_FAILURE);
    }
    return val;
}

int main(int argc, char *argv[]) 
{
    // 将指针数组移出栈空间（使用 static），防止 1,000,000 个指针导致栈溢出（Stack Overflow）
    static char *ptr[MAX_ALLOCS];
    int freeStep, freeMin, freeMax, blockSize, numAllocs, j;

    printf("\n");

    // 1. 命令行参数检查与解析（替代 usageErr）
    if (argc < 3 || strcmp(argv[1], "--help") == 0) {
        fprintf(stderr, "用法: %s num-allocs block-size [step [min [max]]]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    numAllocs = (int)parse_int(argv[1], "num-allocs");
    if (numAllocs > MAX_ALLOCS) {
        fprintf(stderr, "错误: num-allocs 不能大于 %d\n", MAX_ALLOCS);
        exit(EXIT_FAILURE);
    }

    blockSize = (int)parse_int(argv[2], "block-size");
    
    // 如果未提供可选参数，则设定默认值
    freeStep = (argc > 3) ? (int)parse_int(argv[3], "step") : 1;
    freeMin  = (argc > 4) ? (int)parse_int(argv[4], "min") : 1;
    freeMax  = (argc > 5) ? (int)parse_int(argv[5], "max") : numAllocs;

    if (freeMax > numAllocs) {
        fprintf(stderr, "错误: free-max (%d) 不能大于 num-allocs (%d)\n", freeMax, numAllocs);
        exit(EXIT_FAILURE);
    }

    // 2. 打印初始 program break 位置
    printf("Initial program break:          %10p\n", sbrk(0));

    // 3. 循环分配内存
    printf("Allocating %d*%d bytes\n", numAllocs, blockSize);
    for (j = 0; j < numAllocs; j++) {
        ptr[j] = malloc(blockSize);
        if (ptr[j] == NULL) {
            perror("错误: malloc 失败"); // 替代 errExit
            exit(EXIT_FAILURE);
        }
    }

    // 4. 打印分配内存后的 program break 位置
    printf("Program break is now:           %10p\n", sbrk(0));

    // 5. 按照指定的区间和步长释放内存
    printf("Freeing blocks from %d to %d in steps of %d\n", freeMin, freeMax, freeStep);
    for (j = freeMin - 1; j < freeMax; j += freeStep) {
        free(ptr[j]);
    }

    // 6. 打印释放内存后的 program break 位置
    printf("After free(), program break is: %10p\n", sbrk(0));

    exit(EXIT_SUCCESS);
}

/*
gcc -o mem_test mem_test.c
./mem_test 1000 1024 1 1 1000
./mem_test 1000 1024 2 1 1000
*/