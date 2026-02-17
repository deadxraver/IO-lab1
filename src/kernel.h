#ifndef _KERNEL_H

#define _KERNEL_H

#define PUTCHAR_CALL 0x01
#define GETCHAR_CALL 0x02
#define GETCHAR_ERR  -1
#define SBI_SHUTDOWN_ECALL 0x08
#define HART_STATE_MANAGMENT_EXT_EID 0x48534D

struct sbiret {
  long error;
  union {
    long value;
    unsigned long uvalue;
  };
};

struct sbiret sbi_call(long arg0, long arg1, long arg2, long arg3, long arg4, long arg5, long fid, long eid);

long legacy_sbi_call(long arg0, long arg1, long arg2, long arg3, long arg4, long arg5, long fid, long eid);

long getchar(void);

long putchar(long ch);

void prints(char* s);

void printi(long n);

void sbi_shutdown(void);

struct sbiret sbi_get_impl_version(void);

struct sbiret sbi_hart_stop(void);

struct sbiret sbi_hart_get_status(unsigned long hartid);

void print_newline(void);

#endif // !_KERNEL_H
