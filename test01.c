#include <stdio.h>
#define P 3.14159

int add(int a, int b); /*函数声明*/

int add(int a, int b) /*函数定义*/
    {
        return a + b ;
}

int main() {
    int x = 1, y = 2;
    printf("the sum of %d and %d is %d\n",x,y,add(x,y));
    printf("分隔");
    printf("the sum of %d and %d is %d",x,y,add(x,y));
    printf("分隔");
    return 0;
}