#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_ALLOCS 1000000

int main(int argc, char *argv[]) 
{
    // 将指针数组移出栈空间（使用 static），防止 1,000,000 个指针导致栈溢出（Stack Overflow）
    static char *ptr[MAX_ALLOCS];
    int freeStep, freeMin, freeMax, blockSize, numAllocs, j;
    char *endptr;
    long val;

    printf("\n");

    // 1. 命令行参数检查与解析（替代 usageErr）
    if (argc < 3 || strcmp(argv[1], "--help") == 0) {
        fprintf(stderr, "用法: %s num-allocs block-size [step [min [max]]]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // 解析 num-allocs
    errno = 0;
    val = strtol(argv[1], &endptr, 10);
    if (errno != 0 || *endptr != '\0' || val <= 0) {
        fprintf(stderr, "错误: 参数 'num-allocs' 必须是一个大于 0 的整数: %s\n", argv[1]);
        exit(EXIT_FAILURE);
    }
    numAllocs = (int)val;

    if (numAllocs > MAX_ALLOCS) {
        fprintf(stderr, "错误: num-allocs 不能大于 %d\n", MAX_ALLOCS);
        exit(EXIT_FAILURE);
    }

    // 解析 block-size
    errno = 0;
    val = strtol(argv[2], &endptr, 10);
    if (errno != 0 || *endptr != '\0' || val <= 0) {
        fprintf(stderr, "错误: 参数 'block-size' 必须是一个大于 0 的整数: %s\n", argv[2]);
        exit(EXIT_FAILURE);
    }
    blockSize = (int)val;
    
    // 如果未提供可选参数，则设定默认值
    if (argc > 3) {
        errno = 0;
        val = strtol(argv[3], &endptr, 10);
        if (errno != 0 || *endptr != '\0' || val <= 0) {
            fprintf(stderr, "错误: 参数 'step' 必须是一个大于 0 的整数: %s\n", argv[3]);
            exit(EXIT_FAILURE);
        }
        freeStep = (int)val;
    } else {
        freeStep = 1;
    }

    if (argc > 4) {
        errno = 0;
        val = strtol(argv[4], &endptr, 10);
        if (errno != 0 || *endptr != '\0' || val <= 0) {
            fprintf(stderr, "错误: 参数 'min' 必须是一个大于 0 的整数: %s\n", argv[4]);
            exit(EXIT_FAILURE);
        }
        freeMin = (int)val;
    } else {
        freeMin = 1;
    }

    if (argc > 5) {
        errno = 0;
        val = strtol(argv[5], &endptr, 10);
        if (errno != 0 || *endptr != '\0' || val <= 0) {
            fprintf(stderr, "错误: 参数 'max' 必须是一个大于 0 的整数: %s\n", argv[5]);
            exit(EXIT_FAILURE);
        }
        freeMax = (int)val;
    } else {
        freeMax = numAllocs;
    }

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