#include <stdio.h>
#include <stddef.h> // 提供 size_t
#include <unistd.h> // 提供 sbrk()

// 1. 定义区块的元数据结构体
typedef struct Block {
    size_t size;        // 用户实际可用的内存大小
    int is_free;        // 1 表示空闲，0 表示已被占用
    struct Block* next; // 指向下一个区块的指针
} Block;

// 2. 声明全局链表的起点（堆内存的开头）
void* global_base = NULL;

// 3. 实现自定义的 malloc
void* my_malloc(size_t size) {
    if (size <= 0) {
        return NULL;
    }

    // 顺着链表找一个足够大的空闲区块
    Block* current = (Block*)global_base;
    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            // 找到了合适的空闲块！标记为已占用
            current->is_free = 0;
            
            // 【指针操作提示】：current + 1 会跳过元数据，返回用户数据区的地址
            return (void*)(current + 1);
        }
        current = current->next; // 没找到，看下一个
    }

    // 如果链表里没有合适的空闲块，就需要向操作系统申请新内存
    size_t total_size = sizeof(Block) + size; // 元数据 + 用户需要的空间
    Block* new_block = sbrk(total_size);      // 推高堆顶
    
    if (new_block == (void*)-1) {
        return NULL; // 操作系统没办法给更多内存了
    }

    // 初始化这个新区块的元数据
    new_block->size = size;
    new_block->is_free = 0;
    new_block->next = NULL;

    // 把新区块挂到链表的头部（头插法，最简单）
    new_block->next = (Block*)global_base;
    global_base = new_block;

    // 返回数据区地址
    return (void*)(new_block + 1);
}

// 4. 实现自定义的 free
void my_free(void* ptr) {
    if (ptr == NULL) {
        return;
    }

    // 【指针操作提示】：用户传进来的是数据地址，我们减 1 往回退，找回元数据
    Block* block = (Block*)ptr - 1;

    // 把它标记为空闲，下次 malloc 就能重复利用它了
    block->is_free = 1;
}

// 5. 测试我们写的代码
int main() {
    printf("--- 开始分配内存 ---\n");

    // 申请一块能放 10 个整数的内存
    int* arr1 = (int*)my_malloc(10 * sizeof(int));
    if (arr1 != NULL) {
        arr1[0] = 99;
        arr1[9] = 88;
        printf("arr1 分配成功！arr1[0] = %d, arr1[9] = %d\n", arr1[0], arr1[9]);
    }

    // 再申请一块内存
    char* str = (char*)my_malloc(20 * sizeof(char));
    printf("str 分配成功，地址在: %p\n", (void*)str);

    // 释放第一块内存
    printf("\n--- 释放 arr1 ---\n");
    my_free(arr1);

    // 再次申请 10 个整数的空间
    // 因为刚刚释放了 arr1，这次 malloc 会在链表里直接找到刚才释放的那个空闲块重用
    int* arr2 = (int*)my_malloc(10 * sizeof(int));
    printf("arr2 分配成功，地址在: %p (对比上面，看是否重用了内存)\n", (void*)arr2);

    my_free(str);
    my_free(arr2);
    return 0;
}