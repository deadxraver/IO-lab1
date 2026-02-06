#ifndef _KERNEL_H

#define _KERNEL_H

struct sbi_ret {
  long error;
  union {
    long value;
    unsigned long uvalue;
  };
};

#endif // !_KERNEL_H
