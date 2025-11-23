#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    // 检查参数数量
    if (argc != 2) {
        // 打印错误信息到标准错误输出（文件描述符2）
        fprintf(2, "Usage: sleep <ticks>\n");
        exit(1);
    }
    
    // 将字符串参数转换为整数
    int ticks = atoi(argv[1]);
    
    // 调用系统调用 sleep
    sleep(ticks);
    
    // 正常退出
    exit(0);
}