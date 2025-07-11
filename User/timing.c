#include "main.h"

#define HANDLE_TICK 100  // ms

typedef struct {
  u16 m;
  u8 en;
} timing_t;

typedef struct {
  timing_t on;
  timing_t off;
} timing_count_t;

timing_count_t t;
u16 gap_cnt;

u8 get_timing_on_en(void) { return t.on.en; }
u8 get_timing_on_h(void) { return t.on.m / 60; }
u8 get_timing_on_m(void) { return t.on.m % 60; }
u8 get_timing_off_en(void) { return t.off.en; }
u8 get_timing_off_h(void) { return t.off.m / 60; }
u8 get_timing_off_m(void) { return t.off.m % 60; }

void set_timing_on_en(u8 en) {
  t.on.en = en;
  gap_cnt = 60000 / HANDLE_TICK;
}
void set_timing_off_en(u8 en) {
  t.off.en = en;
  gap_cnt = 60000 / HANDLE_TICK;
}
void set_timing_on_hm(u8 h, u8 m) {
  t.on.m = h * 60 + m;
  if(t.on.m == 0) {
    t.on.en = 0;
  }
  gap_cnt = 60000 / HANDLE_TICK;
}
void set_timing_off_hm(u8 h, u8 m) {
  t.off.m = h * 60 + m;
  if(t.off.m == 0) {
    t.off.en = 0;
  }
  gap_cnt = 60000 / HANDLE_TICK;
}

void timing_init(void) {}

void timing_handle(void) {
  APPROACH_ZERO(gap_cnt);
  if (gap_cnt == 0) {
    gap_cnt = 60000 / HANDLE_TICK;
    if (t.on.en && t.on.m > 0) {
      if (--t.on.m == 0) {
        mb_power_on();
        t.on.en = 0;
      }
    } else if (t.on.en && t.on.m == 0) {
      t.on.en = 0;
    }
    if (t.off.en && t.off.m > 0) {
      if (--t.off.m == 0) {
        mb_power_off();
        t.off.en = 0;
      }
    } else if (t.off.en && t.off.m == 0) {
      t.off.en = 0;
    }
  }
}