/**
  ******************************************************************************
  * @file    syscalls.c
  * @brief   Newlib/Picolibc 标准C运行库底层系统调用桩函数（实现printf/scanf串口流重定向）
  ******************************************************************************
  */

#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include <sys/times.h>

extern int __io_putchar(int ch) __attribute__((weak)); /*!< 底层单字节输出弱符号（由Serial.c强定义覆盖） */
extern int __io_getchar(void) __attribute__((weak));   /*!< 底层单字节输入弱符号 */

char *__env[1] = { 0 };
char **environ = __env;

/**
  * @brief  初始化半主机调试句柄（裸机环境下为空实现）
  * @retval 无
  */
void initialise_monitor_handles(void)
{
}

/**
  * @brief  获取当前进程ID桩函数（裸机固定返回1）
  * @retval int 固定返回1
  */
int _getpid(void)
{
  return 1;
}

/**
  * @brief  发送进程信号桩函数（裸机无多进程，返回错误）
  * @param  pid 进程号
  * @param  sig 信号编号
  * @retval int 固定返回-1
  */
int _kill(int pid, int sig)
{
  (void)pid;
  (void)sig;
  errno = EINVAL;
  return -1;
}

/**
  * @brief  程序退出系统调用桩函数（进入死循环保护）
  * @param  status 退出状态码
  * @retval 无
  */
void _exit(int status)
{
  _kill(status, -1);
  while (1)
  {
  }
}

/**
  * @brief  标准输入流底层读取函数（供scanf/getchar调用）
  * @param  file 文件描述符
  * @param  ptr  接收缓冲区指针
  * @param  len  期望读取字节数
  * @retval int  实际读取字节数
  */
__attribute__((weak)) int _read(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    *ptr++ = (char)__io_getchar();
  }

  return len;
}

/**
  * @brief  标准输出流底层写入函数（供printf/puts调用，逐字符转发至Serial.c的__io_putchar）
  * @param  file 文件描述符
  * @param  ptr  待输出数据首地址
  * @param  len  待输出字节长度
  * @retval int  已写入字节长度
  */
__attribute__((weak)) int _write(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    __io_putchar(*ptr++);
  }
  return len;
}

/**
  * @brief  关闭文件描述符桩函数
  * @param  file 文件描述符
  * @retval int  固定返回-1
  */
int _close(int file)
{
  (void)file;
  return -1;
}

/**
  * @brief  获取已打开文件状态桩函数（标记为字符终端设备）
  * @param  file 文件描述符
  * @param  st   状态结构体指针
  * @retval int  固定返回0
  */
int _fstat(int file, struct stat *st)
{
  (void)file;
  st->st_mode = S_IFCHR;
  return 0;
}

/**
  * @brief  判断文件描述符是否为交互终端设备桩函数
  * @param  file 文件描述符
  * @retval int  固定返回1
  */
int _isatty(int file)
{
  (void)file;
  return 1;
}

/**
  * @brief  移动文件读写偏移指针桩函数
  * @param  file 文件描述符
  * @param  ptr  目标偏移量
  * @param  dir  基准方向
  * @retval int  固定返回0
  */
int _lseek(int file, int ptr, int dir)
{
  (void)file;
  (void)ptr;
  (void)dir;
  return 0;
}

/**
  * @brief  打开文件桩函数（裸机无文件系统，返回-1）
  * @param  path  文件路径
  * @param  flags 打开标志
  * @retval int   固定返回-1
  */
int _open(char *path, int flags, ...)
{
  (void)path;
  (void)flags;
  return -1;
}

/**
  * @brief  等待子进程结束桩函数
  * @param  status 状态输出指针
  * @retval int    固定返回-1
  */
int _wait(int *status)
{
  (void)status;
  errno = ECHILD;
  return -1;
}

/**
  * @brief  删除文件节点桩函数
  * @param  name 文件名
  * @retval int  固定返回-1
  */
int _unlink(char *name)
{
  (void)name;
  errno = ENOENT;
  return -1;
}

/**
  * @brief  获取进程执行时间统计桩函数
  * @param  buf 时间结构体指针
  * @retval clock_t 固定返回-1
  */
clock_t _times(struct tms *buf)
{
  (void)buf;
  return (clock_t)-1;
}

/**
  * @brief  按路径获取文件状态桩函数
  * @param  file 文件路径
  * @param  st   状态结构体指针
  * @retval int  固定返回0
  */
int _stat(const char *file, struct stat *st)
{
  (void)file;
  st->st_mode = S_IFCHR;
  return 0;
}

/**
  * @brief  创建硬链接桩函数
  * @param  old 原路径
  * @param  new 新路径
  * @retval int 固定返回-1
  */
int _link(char *old, char *new)
{
  (void)old;
  (void)new;
  errno = EMLINK;
  return -1;
}

/**
  * @brief  创建子进程桩函数
  * @retval int 固定返回-1
  */
int _fork(void)
{
  errno = EAGAIN;
  return -1;
}

/**
  * @brief  加载新程序映像桩函数
  * @param  name 程序名
  * @param  argv 参数数组
  * @param  env  环境变量数组
  * @retval int  固定返回-1
  */
int _execve(char *name, char **argv, char **env)
{
  (void)name;
  (void)argv;
  (void)env;
  errno = ENOMEM;
  return -1;
}

#if defined(__PICOLIBC__)
/**
  * @brief  Picolibc标准流单字符输出适配函数
  * @param  c    待输出字符
  * @param  file 文件流指针
  * @retval int  已输出字符
  */
static int starm_putc(char c, FILE *file)
{
  (void)file;
  __io_putchar(c);
  return c;
}

/**
  * @brief  Picolibc标准流单字符输入适配函数
  * @param  file 文件流指针
  * @retval int  读取到的字符
  */
static int starm_getc(FILE *file)
{
  unsigned char c;
  (void)file;
  c = (unsigned char)__io_getchar();
  return c;
}

static FILE __stdio = FDEV_SETUP_STREAM(starm_putc, starm_getc, NULL, _FDEV_SETUP_RW);

FILE *const stdin = &__stdio;
__strong_reference(stdin, stdout);
__strong_reference(stdin, stderr);

__strong_reference(_read, read);
__strong_reference(_write, write);
__strong_reference(_times, times);
__strong_reference(_execve, execve);
__strong_reference(_fork, fork);
__strong_reference(_link, link);
__strong_reference(_unlink, unlink);
__strong_reference(_stat, stat);
__strong_reference(_wait, wait);
__strong_reference(_open, open);
__strong_reference(_close, close);
__strong_reference(_lseek, lseek);
__strong_reference(_isatty, isatty);
__strong_reference(_fstat, fstat);
__strong_reference(_exit, exit);
__strong_reference(_kill, kill);
__strong_reference(_getpid, getpid);
#endif
