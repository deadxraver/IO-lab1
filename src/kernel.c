#include "kernel.h"

extern char __bss[], __bss_end[], __stack_top[];

void kernel_main(void) {
  for (;;);
}

__attribute__((section(".text.boot")))
__attribute__((naked))
void boot(void) {
  __asm__ __volatile__(
    "mv sp, %[stack_top]\n"
    "j kernel_main\n"
    :
    : [stack_top] "r" (__stack_top)
  );
}

struct sbi_ret sbi_call(void) {
  return (struct sbi_ret) {.error = 0, .value = 0};
}
