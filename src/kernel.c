#include "kernel.h"

extern char __bss[], __bss_end[], __stack_top[];

void kernel_main(void) {
  for (;;) {
  prints("Enter number from 1 to 4:");
  print_newline();
    char c = getchar();
    putchar(c);
    print_newline();
    switch (c){
      case '1':
        struct sbiret ret = sbi_get_impl_version();
        printi(ret.value);
        print_newline();
        break;
      case '2':
        prints("Enter hart number: ");
        long c = getchar();
        putchar(c);
        print_newline();
        struct sbiret ret = sbi_hart_get_status(c - '0');
        if (ret.error) {
          prints("Error: ");
          printi(ret.error);
          print_newline();
        }
        else {
          prints("State ID: ");
          printi(ret.value);
          print_newline();
        }
        break;
      case '3':
        sbi_hart_stop();
        print_newline();
        break;
      case '4':
        sbi_shutdown();
        print_newline();
        break;
      default:
        prints("Unknown number\n");
        print_newline();
        break;
    }
  }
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

struct sbiret sbi_call(long arg0, long arg1, long arg2, long arg3, long arg4, long arg5, long fid, long eid) {
  register long a0 __asm__("a0") = arg0;
  register long a1 __asm__("a1") = arg1;
  register long a2 __asm__("a2") = arg2;
  register long a3 __asm__("a3") = arg3;
  register long a4 __asm__("a4") = arg4;
  register long a5 __asm__("a5") = arg5;
  register long a6 __asm__("a6") = fid;
  register long a7 __asm__("a7") = eid;

  __asm__ __volatile__(
    "ecall"
    : "=r"(a0), "=r"(a1)
    : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a6), "r"(a7)
    : "memory"
  );
  return (struct sbiret) {.error = a0, .value = a1};
}

long legacy_sbi_call(long arg0, long arg1, long arg2, long arg3, long arg4, long arg5, long fid, long eid) {
  return sbi_call(arg0, arg1, arg2, arg3, arg4, arg5, fid, eid).error;
}

long getchar(void) {
  long c;
  do {
    c = legacy_sbi_call(0, 0, 0, 0, 0, 0, 0, GETCHAR_CALL);
  } while (c == GETCHAR_ERR);
  return c;
}

long putchar(long ch) {
  return legacy_sbi_call(ch, 0, 0, 0, 0, 0, 0, PUTCHAR_CALL);
}

void prints(char* s) {
  for (; *s; ++s) {
    putchar(*s);
  }
}

void sbi_shutdown(void) {
  sbi_call(0, 0, 0, 0, 0, 0, 0, SBI_SHUTDOWN_ECALL);
}

struct sbiret sbi_get_impl_version(void) {
  return sbi_call(0, 0, 0, 0, 0, 0, 2, 0x10);
}

void printi(long n) {
  if (n < 0) {
    putchar('-');
    n = -n;
  }
  if (n == 0) {
    putchar('0');
  }
  while (n) {
    putchar(n % 10 + '0');
    n /= 10;
  }
}

struct sbiret sbi_hart_stop(void) {
  return sbi_call(0, 0, 0, 0, 0, 0, 0x1, HART_STATE_MANAGMENT_EXT_EID);
}

struct sbiret sbi_hart_get_status(unsigned long hartid) {
  return sbi_call(hartid, 0, 0, 0, 0, 0, 2, HART_STATE_MANAGMENT_EXT_EID);
}

void print_newline(){
  putchar('\n');
}
