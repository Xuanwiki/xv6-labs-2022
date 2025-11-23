#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"

int main(int argc, char *argv[])
{
    char buf[1024];  // 缓冲区用于存储输入
    char *lines[128]; // 存储每行的指针
    int line_count = 0;
    char *xargv[MAXARG]; // 执行命令的参数数组
    int i, j, n;
    char *p;
    
    // 检查参数
    if (argc < 2) {
        fprintf(2, "Usage: xargs <command> [args...]\n");
        exit(1);
    }
    
    // 读取所有标准输入
    p = buf;
    while ((n = read(0, p, sizeof(buf) - (p - buf) - 1)) > 0) {
        p += n;
        if (p - buf >= sizeof(buf) - 1) {
            fprintf(2, "xargs: input too long\n");
            exit(1);
        }
    }
    if (n < 0) {
        fprintf(2, "xargs: read error\n");
        exit(1);
    }
    
    *p = 0; // 确保以null结尾
    
    // 如果没有任何输入，直接退出
    if (p == buf) {
        exit(0);
    }
    
    // 分割输入为行
    lines[0] = buf;
    line_count = 1;
    
    for (i = 0; i < p - buf; i++) {
        if (buf[i] == '\n') {
            buf[i] = 0; // 将换行符替换为null终止符
            if (i + 1 < p - buf) {
                lines[line_count] = &buf[i + 1];
                line_count++;
                if (line_count >= sizeof(lines) / sizeof(lines[0])) {
                    fprintf(2, "xargs: too many lines\n");
                    exit(1);
                }
            }
        }
    }
    
    // 为每一行执行命令
    for (i = 0; i < line_count; i++) {
        // 跳过空行
        if (lines[i][0] == 0) {
            continue;
        }
        
        // 构建参数数组
        // 首先复制原始命令和参数
        for (j = 0; j < argc - 1; j++) {
            xargv[j] = argv[j + 1];
        }
        
        // 添加当前行作为最后一个参数
        xargv[argc - 1] = lines[i];
        xargv[argc] = 0; // 参数数组以null结尾
        
        // 创建子进程执行命令
        int pid = fork();
        if (pid == 0) {
            // 子进程
            exec(xargv[0], xargv);
            // 如果exec返回，说明执行失败
            fprintf(2, "xargs: exec %s failed\n", xargv[0]);
            exit(1);
        } else if (pid > 0) {
            // 父进程等待子进程完成
            wait(0);
        } else {
            fprintf(2, "xargs: fork failed\n");
            exit(1);
        }
    }
    
    exit(0);
}