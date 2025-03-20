#ifndef USER_INCLUDE_UTIL_H_
#define USER_INCLUDE_UTIL_H_

#include "main.h"

#define SYNC(flag) (flag == 1 ? (flag = 0, 1) : 0)

#define SWAP16(x) (((x) >> 8) | ((x) << 8))

#define SWAP32(x)                                                        \
  (((x) >> 24) | (((x) >> 8) & 0x0000FF00) | (((x) & 0x0000FF00) << 8) | \
   ((x) << 24))

#define CYCLE_0_EX(x, y, change) x = (x + change + y) % y
#define CYCLE_0(x, y) CYCLE_0_EX(x, y, 1)

#define APPROACH_ZERO(x) \
  do {                   \
    if ((x) > 0) {       \
      (x)--;             \
    }                    \
  } while (0)

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// #define LIMIT_VALUE(v, c, min, max)     \
//   do {                                  \
//       (v) += (c);                       \
//       if ((v) > (max)) {                \
//         (v) = (max);                    \
//       } else if ((v) < (min)) {         \
//         (v) = (min);                    \
//       }                                 \
//   } while (0)

#define BETWEEN(s, x, y) if (s >= x && s <= y)

void print_hex(const u8 *data, u8 len);

void print_hex_ex(u8 *title, const u8 *buf, u8 sz);

u16 crc16_modbus(u8 *arr, u8 len);

void endian_change_u16(u16 *value);

void endian_change_u32(u32 *value);

void cycle_units(int *num, int increment, int min, int max);
void cycle_tens(int *num, int increment, int min, int max);
void cycle_hundreds(int *num, int increment, int min, int max);
void cycle_thousands(int *num, int increment, int min, int max);
void cycle_value(int *num, int increment, int min, int max);

void cycle_value_stuckly(int *num, int increment, int min, int max);

void limit_value_u8(u8 *num, int increment, int min, int max);

double fast_pow(double base, int exp);
#endif /* USER_INCLUDE_UTIL_H_ */
