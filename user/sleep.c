#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  // 1. 检查命令行参数数量
  // argc 应该为 2 (argv[0] 是 "sleep", argv[1] 是 ticks 数量)
  if(argc != 2){
    // 文件描述符 2 代表标准错误输出 (stderr)
    fprintf(2, "Usage: sleep <ticks>\n");
    exit(1); // 异常退出
  }

  // 2. 将字符串参数转换为整数
  // atoi 是 xv6 在 user.h 中提供的库函数
  int ticks = atoi(argv[1]);

  // 3. 调用 xv6 提供的 sleep 系统调用
  sleep(ticks);

  // 4. 正常退出程序
  exit(0);
}