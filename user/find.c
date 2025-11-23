#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// 函数声明
void find(char *path, char *target);

int main(int argc, char *argv[])
{
    // 检查参数数量
    if (argc != 3) {
        fprintf(2, "Usage: find <directory> <filename>\n");
        exit(1);
    }
    
    // 调用find函数开始搜索
    find(argv[1], argv[2]);
    
    exit(0);
}

void find(char *path, char *target)
{
    char buf[512];  // 缓冲区用于构建完整路径
    char *p;
    int fd;
    struct dirent de;
    struct stat st;
    
    // 打开目录
    if ((fd = open(path, 0)) < 0) {
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }
    
    // 获取目录状态信息
    if (fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }
    
    // 检查是否为目录
    if (st.type != T_DIR) {
        fprintf(2, "find: %s is not a directory\n", path);
        close(fd);
        return;
    }
    
    // 检查路径长度是否合理
    if (strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)) {
        fprintf(2, "find: path too long\n");
        close(fd);
        return;
    }
    
    // 复制基础路径到缓冲区
    strcpy(buf, path);
    p = buf + strlen(buf);
    *p++ = '/';  // 添加路径分隔符
    
    // 读取目录中的每个条目
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
        // 跳过空条目
        if (de.inum == 0)
            continue;
        
        // 跳过 "." 和 ".." 目录
        if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            continue;
        
        // 将文件名添加到路径中
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;  // 确保字符串以null结尾
        
        // 获取文件状态
        if (stat(buf, &st) < 0) {
            fprintf(2, "find: cannot stat %s\n", buf);
            continue;
        }
        
        // 如果是目录，递归搜索
        if (st.type == T_DIR) {
            find(buf, target);
        }
        // 如果是文件，检查文件名是否匹配
        else if (st.type == T_FILE) {
            if (strcmp(de.name, target) == 0) {
                printf("%s\n", buf);
            }
        }
    }
    
    // 关闭目录
    close(fd);
}