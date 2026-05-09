#include <stdio.h>

int gg = 1;
int T();
int P();
int p1();
int p2();

int p1(){
    for (int i = 1; i < 10; i++) {
        for (int j = 1; j <= i; j++) {
            printf("%dx%d=%d \t",j,i,i*j);
        }
        printf("\n");
    }
    return 0;
}

int p2() {
    int i = 1, j = 6;
    for ( ; i < j; ) {
        
        //虽然这段是意外，但这不重要 正好测试了判断边界的情况
        if (i >= j)
        {
            /* code */
            printf("触发continue\n");
            j += 10000;
            printf("%d",j);
            continue;
        }

        //嗯，这段炸了据我推测 大抵是因为在该判断条件触发后 使j的值上涨 然后原本的判断条件更新 然后不管有没有continue，只要每次i=j，j就上涨 然后i又＜j符合循环条件 于是死循环...
        /*
        if (i == j - 1)
        {
            printf("触发continue\n");
            j += 10000;
            printf("%d",j);
            continue;
        }
        */

        //虽然上面那段是意外，但还是不重要，看我再写一段——
        if (i == 4)
        {
            printf("触发continue —————→ ");
            //j += 5;
            printf("j = %d\n",j);
            i += 1;
            continue;
        }
        

        printf("%d - %d 待机中\n",i,j);
        i++;
    }
    printf("\n");
    return 0;
}

int T() {
    for ( gg; gg<3; gg++) {
        printf("for字段：gg的值是%d，目前＜3\n", gg);
    }
    return gg;
}

int P() {
    do {
        printf("do-while字段：gg的值是%d，目前＜5\n", gg);
        gg++;
    } while (gg < 5);
    printf("\n");
    return gg;
}

//这个函数就不用全局声明了，直接在main里调用，反正C语言从上到下读取 p3()排在main()前面，所以main()里调用p3()的时候，p3()已经被定义了，不会报错，当然 放在后面就不行。
int p3() {
    int i = 0;
    printf("\n这是p3()函数\n");
    while(i < 5) {
        printf("%d", i);
        i++;

        if (i == 6)
        {
            labo:
            printf("goto跳转成功\n");
            goto endd;
        }
        
    }
    printf("\n");
    goto labo;
    endd:
    return 0;
}

//————————————————————————————————————————————————————————————

int main() {
    T();
    P();
    p2();
    p3();
    while(gg < 10) {
        printf("while字段：gg的值是%d，目前＜10\n", gg);
        gg++;
    }
    printf("\n");
    printf("久违的九九乘法表👇\n");
    p1();
    printf("实际上\\t作为制表符确实能排的更整齐 但是对于九九乘法表来说 我果然还是喜欢用\" \"来分隔因为这样更紧凑 话说我对\\的理解居然是正确的吗 转义转义字符就可以输出转义字符...好绕啊。");
    
    /*
    有意思的无限循环。
    for( ; ; ){
      printf("该循环会永远执行下去！\n");
    }
    */
    
    return 0;
}