#pragma once

#include "stdbool.h"

typedef signed char i8;
typedef short i16;
typedef int i32;
typedef long long i64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define True 1
#define False 0

typedef union {
  struct {
    u8 l;
    u8 h;
  } p;
  u16 w;
} u16_u;
