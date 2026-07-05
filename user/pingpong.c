#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    int p2c[2]; // 父进程 -> 子进程 的管道
    int c2p[2]; // 子进程 -> 父进程 的管道
    char buf[1]; // 用于存储读取的一个字节

    // 1. 创建两个管道
    // pipe(fd) 会将 fd[0] 设为读端，fd[1] 设为写端
    if(pipe(p2c) < 0 || pipe(c2p) < 0) {
        fprintf(2, "pipe() failed\n");
        exit(1);
    }

    // 2. 创建子进程
    int pid = fork();

    if(pid < 0) {
        fprintf(2, "fork() failed\n");
        exit(1);
    }

    if(pid == 0) {
        // ================= 子进程逻辑 =================
        
        // 关闭不需要的管道端点（良好的编程习惯）
        close(p2c[1]); // 子进程不需要向 p2c 写入
        close(c2p[0]); // 子进程不需要从 c2p 读取

        // 从父进程读取一个字节
        if(read(p2c[0], buf, 1) > 0) {
            // 打印 ping 消息
            printf("%d: received ping\n", getpid());
            
            // 将读取到的字节原样写回给父进程
            write(c2p[1], buf, 1);
        }

        // 关闭剩余的描述符并退出
        close(p2c[0]);
        close(c2p[1]);
        exit(0);
        
    } else {
        // ================= 父进程逻辑 =================
        
        // 关闭不需要的管道端点
        close(p2c[0]); // 父进程不需要从 p2c 读取
        close(c2p[1]); // 父进程不需要向 c2p 写入

        // 发送一个字节（比如字符 'x'）给子进程
        write(p2c[1], "x", 1);

        // 等待接收子进程发回的字节
        if(read(c2p[0], buf, 1) > 0) {
            // 打印 pong 消息
            printf("%d: received pong\n", getpid());
        }

        // 关闭剩余的描述符
        close(p2c[1]);
        close(c2p[0]);
        
        // 等待子进程完全退出，防止产生僵尸进程
        wait(0); 
        exit(0);
    }
}