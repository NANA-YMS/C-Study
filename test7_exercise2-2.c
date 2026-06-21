#include <stdio.h>
#include <stddef.h>
#include <unistd.h>

typedef struct Block //定义区块结构体Block typedef定义结构体别名
{
    size_t size; //定义大小类型整数变量size 用来判断空间大小
    int is_free; //定义整形int 用以判断该区块是否被占用
    struct Block* next; //定义结构体指针next 指向下一个区块（每个区块的next指针都指向下一个区块）
} Block; //结构体别名

void* global_base = NULL; //空地址指针

void* my_malloc(size_t size) {
    if (size <= 0) //检测传入参数是否小于等于0
    {
        return NULL;
    }   


    Block* current = (Block*)global_base; //令全局变量强制转换为指针类型 通过赋值令current指向同global_base相同的内存 以自定义结构体Block设定的格式进行读取
    
    //向系统遍历便遍历 申请一块大内存
    while (current != NULL) //检查current是否为空值（是否停止循环）
    {
        if (current->is_free && current->size >= size) //逻辑与运算符 如果current空闲且符合传入的大小啧继续 
        {
            current->is_free = 0;
        
            return (void*)(current + 1); //指针运算中 +1 代表将地址向前移动该类型所占用的地址 即返回紧随其后的内存空间
        }
        current = current->next; //发现 malloc 遍历中缺少 current = current->next 会导致死循环
    }
        //申请新数据
        size_t total_size = sizeof(Block) + size; // 元数据 + 用户所需空间的大小
        Block* new_block = sbrk (total_size); //通过sbrk()函数堆高堆顶

        if (new_block == (void*)-1)
        {
            return NULL; //操作系统没办法给更多内存了
        }
    
        new_block->size = size; //初始化传入内存大小
        new_block->is_free = 0; //使内存占用
        new_block->next = NULL; //使指针为空

        new_block->next = (Block*)global_base; //把新区块挂到链表的头部
        global_base = new_block;

        //返回数据区地址
        return (void*)(new_block + 1);
}

//自定义free
void my_free(void* ptr){
    if (ptr == NULL)
    {
        return;
    }
0

    //传数据地址 则回退 找回元数据
    Block* block = (Block*)ptr - 1;

    //标记空间空闲 方便下次使用
    block->is_free = 1;
}

int main() {
    int cmd;
    size_t size;
    void* p = NULL;

    printf("1: 申请内存  2: 释放内存  0: 退出\n");

    while (1) {
        printf("\n输入指令(1/2/0): ");
        scanf("%d", &cmd);

        if (cmd == 1) {
            printf("输入申请大小: ");
            scanf("%zu", &size);
            p = my_malloc(size);
            printf("申请成功，地址: %p\n", p);
        } 
        else if (cmd == 2) {
            my_free(p);
            printf("已释放刚才申请的内存: %p\n", p);
            p = NULL;
        } 
        else if (cmd == 0) {
            break;
        }
    }
    return 0;
}