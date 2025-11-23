#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// 筛选函数，处理从左邻管道传来的数字
void sieve(int left_pipe[2]) {
    int prime;
    int right_pipe[2];
    int n;
    
    // 关闭左管道的写端，我们只需要读
    close(left_pipe[1]);
    
    // 从左管道读取第一个数字，它一定是素数
    if (read(left_pipe[0], &prime, sizeof(prime)) != sizeof(prime)) {
        // 如果没有数字可读，结束这个进程
        close(left_pipe[0]);
        exit(0);
    }
    
    // 打印找到的素数
    printf("prime %d\n", prime);
    
    // 创建右管道，用于向下一级进程传递数字
    if (pipe(right_pipe) < 0) {
        fprintf(2, "primes: pipe failed\n");
        exit(1);
    }
    
    // 创建子进程来处理下一级筛选
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "primes: fork failed\n");
        exit(1);
    }
    
    if (pid == 0) {
        // 子进程：递归调用 sieve 处理右管道
        close(left_pipe[0]);  // 子进程不需要左管道
        sieve(right_pipe);
    } else {
        // 父进程：继续处理当前级别的筛选
        
        // 关闭右管道的读端（子进程会处理）
        close(right_pipe[0]);
        
        // 从左管道读取剩余的数字
        while (read(left_pipe[0], &n, sizeof(n)) == sizeof(n)) {
            // 如果数字不能被当前素数整除，传递给下一级
            if (n % prime != 0) {
                if (write(right_pipe[1], &n, sizeof(n)) != sizeof(n)) {
                    fprintf(2, "primes: write error\n");
                    exit(1);
                }
            }
        }
        
        // 关闭所有管道
        close(left_pipe[0]);
        close(right_pipe[1]);
        
        // 等待子进程结束
        wait(0);
    }
    exit(0);
}

int main(int argc, char *argv[])
{
    int initial_pipe[2];
    
    // 创建初始管道
    if (pipe(initial_pipe) < 0) {
        fprintf(2, "primes: pipe failed\n");
        exit(1);
    }
    
    // 创建第一个筛选进程
    int pid = fork();
    if (pid < 0) {
        fprintf(2, "primes: fork failed\n");
        exit(1);
    }
    
    if (pid == 0) {
        // 子进程：开始筛选过程
        sieve(initial_pipe);
    } else {
        // 父进程：向管道输入数字 2-35
        
        // 关闭管道的读端（我们只需要写）
        close(initial_pipe[0]);
        
        for (int i = 2; i <= 35; i++) {
            if (write(initial_pipe[1], &i, sizeof(i)) != sizeof(i)) {
                fprintf(2, "primes: write failed for %d\n", i);
                exit(1);
            }
        }
        
        // 关闭写端，表示输入结束
        close(initial_pipe[1]);
        
        // 等待筛选过程结束
        wait(0);
    }
    
    exit(0);
}