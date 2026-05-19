#define _GNU_SOURCE

#include <signal.h>
#include "signal_functions.h"        
#include "tlpi_hdr.h"

static int sigCnt[NSIG]; // []定义静态数组sigCnt int声明该数组的每位都是int类型 长度为系统常量(大小=系统所有信号总量)
static volatile sig_atomic_t gotSigint = 0;
// volatile:规定从内存中读取防止系统优化 sig_atomic_t:信号原子性 必须一次读完该变量 不能分割
// NSIG是系统常量 等于系统内信号总量
static void handler(int sig) // 定义信号处理器 接受int类型的value输入
{
    if(sig == SIGINT)  // 判断 如果是SIGINT信号 则🚀
        gotSigint = 1;
    else
        sigCnt[sig]++; // 除此之外的信号 对应传入的信号编号 在数组的对应位置+1
}

int main(int argc, char* argv[]) // argc接受传入命令行参数的数量 []定义了argv是一个数组 char*定义argv是一枚指针(该指针指向该数组首位——argv[]数组 从0开始 对应传入的字符串) 且声明该argv[]数组的每位都是指针类型 数组以NULL结尾 每个字符串以\0结束.
{
    int n,numSecs; // 定义两个整型变量
    
    //利用可移植性更好的sigaction()替换signal()
    struct sigaction acg = {0}; // 定义sigaction结构体 acg 并且初始化(清零/空)整块acg结构体内存
    //memset(&acg, 0, sizeof(struct sigaction)); 不会用 先不用
    acg.sa_handler = handler; // 为acg地址设置信号处理器
    sigemptyset(&acg.sa_mask); // 初始化并清空信号集
    acg.sa_flags = 0; // SA_RESTART标识:使进程在系统调用期间 如果捕获信号被唤醒则进行自动休眠 防止系统调用被信号打断 /// 但是这里的系统调用就是sleep() RA_RESTART会导致反复休眠 进程无法被信号准时唤醒 所以不设标识

    sigset_t pendingMask, blockingMask,emptyMask; // 定义两个信号集p b e;

    printf("%s: PID is %ld\n",argv[0],(long)getpid()); // 将argv数组的首位(一般是启动程序的名称) 作为输出前缀 而后将本进程pid转为long格式 作为PID的is输出

    //2
    
    for(n = 1; n < NSIG; n++) //建立for循环 遍历信号列表 将每个对应编号的信号进行注册(下次捕获时置入信号处理器进行处理) 并且不返回任何值
    {  
        if (n == SIGKILL || n == SIGSTOP) // 这两个信号是通常需要被忽略的 原本signal()时捕获这两个会自动失败 但是切换到sigaction()后总之就是可能会有问题 所以忽略这两个信号.
        {
            continue;
        }
        
        (void) sigaction(n, &acg, NULL); // void 显式忽略sigaction的返回值
    }    
    
    
    //3
    if(argc > 1) // 判断 如果输入的命令行参数数量大于1 则执行 也就是只要不是只单纯启动程序都会执行
    {
        numSecs = getInt(argv[1],GN_GT_0,NULL); // TLPI作者的自定义函数 当命令行参数数量大于零(不为空)时 获取命令行参数的第2个字段(实际上因为这里设定第二个输入是个数字所以才直接转换 否则第二个参数也可能是又一个字符串 比如five 那样就转换不了了)将其转换为int类型并将其赋给numSecs 且不打印错误返回字段

            sigfillset(&blockingMask); //将信号集blockingMask初始化并将所有系统信号填入
            if(sigprocmask(SIG_SETMASK,&blockingMask,NULL) == -1) // 判断 检查写入信号掩码的函数是否出错
                errExit("sigproMask"); // 报错打印

            printf("%s: sleeping for %d seconds\n",argv[0], numSecs); // 打印 以当前程序名称为前缀 以上面获得的int numSecs作为等待时间
            sleep(numSecs); // 等待对应时间

            if (sigpending(&pendingMask) == -1) // 获取当前进程的等待信号集 将其写入信号集变量p的内存地址 并检查sigpending函数是否成功执行
            {
                errExit("sigpending"); // 报错打印
            }

            printf("%s: pending signals are: \n", argv[0]); // 打印 以当前程序名称为前缀
            printSigset(stdout, "\t\t", &pendingMask); //自定义函数 将指定信号集的内容以指定格式(制表位分隔)打印至对应位置(File* 一个指针指向标准输出→stdout 这里我们一般是屏幕)


            sigemptyset(&emptyMask);    // 初始化并清空信号集e
            if(sigprocmask(SIG_SETMASK,&emptyMask, NULL) == -1) // 以空信号集e写入本进程的信号掩码 并检查函数是否成功执行
                errExit("sigpromask"); // 报错打印


    }

    while (!gotSigint) // 构建条件循环(gotSigint为先前全局变量定义的0 !逻辑运算符非 !gotSigint即为1 即 while条件真时死循环(我必须要说明 这里死循环是一个局部说明)) ,收到信号后 handler 将其修改为 1，循环结束
    {
        continue; // 每次循环到此跳过剩余内容开始下一次循环 但是本来内容就是空的 所以就一直跳过一直循环.
    }
    
    for(n = 1; n < NSIG; n++) // 构建循环 遍历系统信号 每次循环的信号编号为n
     if(sigCnt[n] != 0) // 判断 如果sigCnt数组中 第n个元素非0则执行 即如果有任意信号被捕获则执行
        printf("%s: signal %d caught %d time%s\n", argv[0], n, sigCnt[n], (sigCnt[n] == 1) ? "" : "s");
        // 输出 (前缀)%s-程序名 %d1-信号编号,即第n个信号 %d2-读取sigCnt里的信号 %s-判断-如果第n个信号捕获次数等于1 则不输出 字面意义上看就是 1 time(这个地方搞这么细节干什么) 如果不为1(即复数 且不为0 否则无法触发if判断)则输出s(即times) 无论如何 都要换行.

    exit(EXIT_SUCCESS); // 退出函数 执行成功则以SUCCESS状态返回value1;
}