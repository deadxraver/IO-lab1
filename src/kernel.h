#ifndef _KERNEL_H

#define _KERNEL_H

#define PUTCHAR_CALL 0x01
#define GETCHAR_CALL 0x02
#define GETCHAR_ERR  -1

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

#endif // !_KERNEL_H
