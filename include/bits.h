#ifndef BITS_H
#define BITS_H

#include <stdint.h>

#define BIT_MASK(n)         (1U << (n))

#define SET_BIT(reg, n)     ((reg) |= BIT_MASK(n))
#define CLEAR_BIT(reg, n)   ((reg) &= ~BIT_MASK(n))
#define TOGGLE_BIT(reg, n)  ((reg) ^= BIT_MASK(n))
#define READ_BIT(reg, n)    (((reg) >> (n)) & 1U)

#endif /* BITS_H */