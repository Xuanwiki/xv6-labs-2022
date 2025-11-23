#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    // 创建两个管道
    // pipe1: 父进程写 -> 子进程读
    // pipe2: 子进程写 -> 父进程读
    int pipe1[2], pipe2[2];
    char buffer[1];
    
    // 创建第一个管道
    if (pipe(pipe1) < 0) {
        fprintf(2, "pingpong: pipe1 failed\n");
        exit(1);
    }
    
    // 创建第二个管道
    if (pipe(pipe2) < 0) {
        fprintf(2, "pingpong: pipe2 failed\n");
        exit(1);
    }
    
    // 创建子进程
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "pingpong: fork failed\n");
        exit(1);
    }
    
    if (pid == 0) {
        // 子进程代码
        
        // 关闭不需要的管道端
        close(pipe1[1]);  // 关闭pipe1的写端（父进程写，子进程读）
        close(pipe2[0]);  // 关闭pipe2的读端（子进程写，父进程读）
        
        // 从父进程读取字节
        if (read(pipe1[0], buffer, 1) != 1) {
            fprintf(2, "pingpong: child read error\n");
            exit(1);
        }
        
        // 打印接收信息
        printf("%d: received ping\n", getpid());
        
        // 将字节写回父进程
        if (write(pipe2[1], buffer, 1) != 1) {
            fprintf(2, "pingpong: child write error\n");
            exit(1);
        }
        
        // 关闭剩余的管道端
        close(pipe1[0]);
        close(pipe2[1]);
        
        exit(0);
    } else {
        // 父进程代码
        
        // 关闭不需要的管道端
        close(pipe1[0]);  // 关闭pipe1的读端（父进程写，子进程读）
        close(pipe2[1]);  // 关闭pipe2的写端（子进程写，父进程读）
        
        // 向子进程发送一个字节
        buffer[0] = 'X';  // 可以是任意字节
        if (write(pipe1[1], buffer, 1) != 1) {
            fprintf(2, "pingpong: parent write error\n");
            exit(1);
        }
        
        // 等待子进程返回字节
        if (read(pipe2[0], buffer, 1) != 1) {
            fprintf(2, "pingpong: parent read error\n");
            exit(1);
        }
        
        // 打印接收信息
        printf("%d: received pong\n", getpid());
        
        // 关闭剩余的管道端
        close(pipe1[1]);
        close(pipe2[0]);
        
        // 等待子进程结束
        wait(0);
        exit(0);
    }
}