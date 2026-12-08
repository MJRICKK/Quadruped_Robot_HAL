/**
  ******************************************************************************
  * @file    sysmem.c
  * @brief   动态堆内存管理模块（为C标准库malloc/calloc/free提供底层_sbrk堆顶扩展服务）
  ******************************************************************************
  */

#include <errno.h>
#include <stdint.h>
#include <stddef.h>

/**
  * @brief 当前堆内存分配上界水位指针
  */
static uint8_t *__sbrk_heap_end = NULL;

/**
  * @brief  在SRAM的.bss段末尾(_end)至主栈保护边界(_estack - _Min_Stack_Size)之间动态扩展堆区
  * @param  incr 申请扩展或收缩的字节数
  * @retval void* 分配成功返回原堆顶地址，越界溢出时返回(void *)-1并置errno=ENOMEM
  */
void *_sbrk(ptrdiff_t incr)
{
  extern uint8_t _end;             /* 链接脚本定义的.bss段结束地址（堆起始地址） */
  extern uint8_t _estack;          /* 链接脚本定义的SRAM物理顶端地址 */
  extern uint32_t _Min_Stack_Size; /* 链接脚本定义的MSP主栈最小保留字节数 */
  const uint32_t stack_limit = (uint32_t)&_estack - (uint32_t)&_Min_Stack_Size;
  const uint8_t *max_heap = (uint8_t *)stack_limit;
  uint8_t *prev_heap_end;

  if (NULL == __sbrk_heap_end)
  {
    __sbrk_heap_end = &_end;
  }

  if (__sbrk_heap_end + incr > max_heap)
  {
    errno = ENOMEM;
    return (void *)-1;
  }

  prev_heap_end = __sbrk_heap_end;
  __sbrk_heap_end += incr;

  return (void *)prev_heap_end;
}

#if defined(__PICOLIBC__)
__strong_reference(_sbrk, sbrk);
#endif
