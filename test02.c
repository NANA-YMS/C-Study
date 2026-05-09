#include <stdio.h>

int a = 1, b = 1;
int aifa;
int f(), g();


int main() {

    if ( a == 1 )
    {
        printf("a is 1\n");
    }
    else if ( a == 10 )
    {
        printf("a is 10\n");
    }
    else
    {
        printf("a is not 1 or 10\n");
    }

    g();

    if (aifa == 1) //第一次写成了“=”号，变成赋值了，我说怎么明明函数g输出false，结果aifa的值是1...
    {
        /* code */
        printf("条件为真 路径A跑通了\n");
    }
    else
    {
        printf("条件为假 路径B跑通了\n");
    }
    printf("到这句话的时候已经证明aifa的值 → %d ← 已经被main接收，\n至此，第一个基本投入脑力的完整C程序\n", aifa);
    
    return 0;
   
}

int g() {
    printf("请输入两个整数\n第一个：");
    scanf("%d", &a);
    printf("第二个：");
    scanf("%d", &b);
    aifa = a && b;
    f();
    return aifa;

}

int f() {
    if (aifa)
    {
        /* code */
        printf("g() is true\n");
    }
    else
    {
        printf("g() is false\n");
    }
    return 0;
}