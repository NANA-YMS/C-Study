struct sigaction {
  void   (*sa_handler)(int);    /* 处理程序的地址 */
  sigset_t sa_mask;             /* 处理程序调用期间阻塞的信号 */
  int    sa_flag;               /* 控制处理程序调用的标志 */
  void   (*sa_restorer)(void);  /* 不用的应用程序*/
};

//————————————————————————//

// 1. 定义你的信号处理函数
void my_handler(int sig) {
    // 注意：信号处理函数内应尽量只调用异步信号安全（Async-Signal-Safe）的函数
    write(STDOUT_FILENO, " 成功捕获 SIGINT 信号！\n", 30);
}

int main() {
    // 2. 声明 sigaction 结构体变量
    struct sigaction act;

    // 3. 填充示例参数
    act.sa_handler = my_handler;        // 设置处理函数
    
//    sigemptyset(&act.sa_mask);          // 先清空信号集
//    sigaddset(&act.sa_mask, SIGQUIT);   // 将 SIGQUIT 加入阻塞掩码
    
    act.sa_flags = SA_RESTART;          // 设置控制标志：自动重启被中断的系统调用
    act.sa_restorer = NULL;             // 固定设为 NULL

    // 4. 注册信号
    // 让 SIGINT (Ctrl+C) 使用我们配置好的 act 参数
    if (sigaction(SIGINT, &act, NULL) < 0) {
        perror("sigaction 注册失败");
        return 1;
    }

    printf("信号处理程序已就绪，按 Ctrl+C 测试，按 Ctrl+\\ 看看在处理期间是否被阻塞...\n");
    
    // 让程序持续运行以等待信号
    while(1) {
        sleep(1);
    }

    return 0;
}