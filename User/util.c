#include "main.h"

void print_hex(const u8 *data, u8 len) {
  for (u8 i = 0; i < len; i++) {
    PRINT("%02X ", data[i]);
    if ((i + 1) % 16 == 0) {
      PRINT("\n");
    }
  }
  PRINT("\n");
}
void print_hex_ex(u8 *title, const u8 *buf, u8 sz) {
  int i;
  size_t offset = 0;
  if (title) {
    PRINT("\n%s\n", title);
  }
  while (offset < sz) {
    PRINT("[%04d]  ", offset);
    for (i = 0; i < 8; i++) {
      if (offset + i < sz) {
        PRINT("%02x ", buf[offset + i]);
      } else {
        PRINT("   ");
      }
    }
    // Print ASCII representation
    /* PRINT("   |");
    for (i = 0; i < 8 && offset + i < sz; i++) {
        if (isprint(buf[offset + i])) {
            PRINT("%c", buf[offset + i]);
        } else {
            PRINT(".");
        }
    }
    PRINT(" |");
    */
    PRINT("\n");
    offset += 8;
  }
}

void endian_change_u16(u16 *value) {
  *value = ((*value & 0x00FF) << 8) | ((*value & 0xFF00) >> 8);
}

void endian_change_u32(u32 *value) {
  *value = ((*value & 0x000000FF) << 24) | ((*value & 0x0000FF00) << 8) |
           ((*value & 0x00FF0000) >> 8) | ((*value & 0xFF000000) >> 24);
}

void invert_u8(u8 *src) {
  u8 temp = 0;

  for (u8 i = 0; i < 8; i++) {
    if (*src & (1 << i)) {
      temp |= 1 << (7 - i);
    }
  }
  *src = temp;
}
void invert_u16(u16 *src) {
  u16 temp = 0;

  for (u8 i = 0; i < 16; i++) {
    if (*src & (1 << i)) {
      temp |= 1 << (15 - i);
    }
  }
  *src = temp;
}
void invert_u32(u32 *src) {
  u32 temp = 0;

  for (u8 i = 0; i < 32; i++) {
    if (*src & (1 << i)) {
      temp |= 1 << (31 - i);
    }
  }
  *src = temp;
}
u16 crc16_modbus(u8 *arr, u8 len) {
  u16 wCRCin = 0xFFFF;
  u16 wCPoly = 0x8005;
  u8 wChar = 0;

  while (len--) {
    wChar = *(arr++);
    invert_u8(&wChar);
    wCRCin ^= (wChar << 8);

    for (u8 i = 0; i < 8; i++) {
      if (wCRCin & 0x8000) {
        wCRCin = (wCRCin << 1) ^ wCPoly;
      } else {
        wCRCin = wCRCin << 1;
      }
    }
  }
  invert_u16(&wCRCin);
  return (wCRCin);
}

u8 bcc(u8 *data, u8 length) {
  u8 i;
  u8 bcc = 0;
  while (length--) bcc ^= *data++;
  return bcc;
}

void itoa(int value, char *str, int base) {
  char *rc;
  char *ptr;
  char *low;

  // 设置字符串指针
  rc = ptr = str;

  // 设置数字起始位置
  low = ptr;

  // 转换
  do {
    *ptr++ = "0123456789abcdef"[value % base];
    value /= base;
  } while (value);

  // 字符串反转
  *ptr-- = '\0';
  while (low < ptr) {
    char tmp = *low;
    *low++ = *ptr;
    *ptr-- = tmp;
  }
}

void cycle_units(int *num, int increment, int min, int max) {
  // 获取个位数字
  int units = *num % 10;

  // 循环加减
  units += increment;

  // 确保在 min-max 之间循环
  if (units < min) {
    units = max - ((min - units - 1) % (max - min + 1));
  } else if (units > max) {
    units = min + ((units - max - 1) % (max - min + 1));
  }

  // 更新原始数字，保留其他位
  *num = (*num / 10) * 10 + units;  // 更新原始数字
}

void cycle_tens(int *num, int increment, int min, int max) {
  // 获取十位数字
  int tens = (*num / 10) % 10;

  // 循环加减
  tens += increment;

  // 确保在 min-max 之间循环
  if (tens < min) {
    tens = max - ((min - tens - 1) % (max - min + 1));
  } else if (tens > max) {
    tens = min + ((tens - max - 1) % (max - min + 1));
  }

  // 更新原始数字，保留其他位
  *num = (*num % 10) + (tens * 10) + (*num / 100) * 100;  // 更新原始数字
}

void cycle_hundreds(int *num, int increment, int min, int max) {
  // 获取百位数字
  int hundreds = (*num / 100) % 10;

  // 循环加减
  hundreds += increment;

  // 确保在 min-max 之间循环
  if (hundreds < min) {
    hundreds = max - ((min - hundreds - 1) % (max - min + 1));
  } else if (hundreds > max) {
    hundreds = min + ((hundreds - max - 1) % (max - min + 1));
  }

  // 更新原始数字，保留其他位
  *num =
      (*num % 100) + (hundreds * 100) + (*num / 1000) * 1000;  // 更新原始数字
}

void cycle_thousands(int *num, int increment, int min, int max) {
  // 获取千位数字
  int thousands = (*num / 1000) % 10;

  // 循环加减
  thousands += increment;

  // 确保在 min-max 之间循环
  if (thousands < min) {
    thousands = max - ((min - thousands - 1) % (max - min + 1));
  } else if (thousands > max) {
    thousands = min + ((thousands - max - 1) % (max - min + 1));
  }

  // 更新原始数字，保留其他位
  *num = (thousands * 1000) + (*num % 1000);  // 更新原始数字
}
void cycle_value(int *num, int increment, int min, int max) {
  // 进行加减操作
  *num += increment;

  // 确保在 min-max 之间循环
  if (*num > max) {
    *num = min;  // 超出最大值，直接赋值为最小值
  } else if (*num < min) {
    *num = max;  // 超出最小值，直接赋值为最大值
  }
}
void cycle_value_stuckly(int *num, int increment, int min, int max) {
  // 进行加减操作
  *num += increment;

  // 确保在 min-max 之间循环
  if (*num > max && *num != max) {
    *num = max;  //
  } else if (*num > max) {
    *num = min;
  } else if (*num < min && *num != min) {
    *num = min;  // 超出最小值，直接赋值为最大值
  } else if (*num < min) {
    *num = max;
  }
}

void limit_value_u8(u8 *num, int increment, int min, int max) {
  u8 t = *num;
  // 进行加减操作
  t += increment;

  // 确保在 min-max 之间
  if (t > max) {
    t = max;  // 超过最大值，设置为最大值
  } else if (t < min) {
    t = min;  // 低于最小值，设置为最小值
  }
  *num = t;
}

double fast_pow(double base, int exp) {
    if (exp < 0) {
        base = 1.0 / base;
        exp = -exp;
    }
    double result = 1.0;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= base;
        }
        base *= base;
        exp /= 2;
    }
    return result;
}
