#include "main.h"

typedef struct {
  u8 b1 : 1;
  u8 b2 : 1;
  u8 b3 : 1;
  u8 b4 : 1;
  u8 b5 : 1;
  u8 b6 : 1;
  u8 b7 : 1;
  u8 b8 : 1;
} seg_t;

u8 seg[10];

// typedef enum {
//   W_RF,
//   W_SETTING,
//   W_CLOCK,
//   W_MOUNTAIN,
//   W_BATTERY,
//   W_TEMP_WATER,
//   W_TEMP_FIRE,
//   W_NUM,
//   W_PU,
//   W_OIL_STATION,
//   W_FAN,
//   W_FIRE,
//   W_OILPUMP,
//   W_TEMP_CELSIUS,
//   W_SMOKE,
//   W_DEFAULT_BG,
// } widgets_t;

typedef struct {
  u8 visible;
  int value;
} widget_t;

// typedef struct {
// } widgets_manager_t;

void tm1721_set_bit(u8 addr, u8 data) { seg[addr] |= data; }
void tm1721_clr_bit(u8 addr, u8 data) { seg[addr] &= ~data; }

#define SET(addr, data) tm1721_set_bit(addr, data)
#define CLR(addr, data) tm1721_clr_bit(addr, data)

u8 flag_ram_clear;
void tm1721_ram_clear(void) {
  for (u8 i = 0; i < 10; i++) {
    seg[i] = 0;
  }
  // flag_ram_clear = 1;
}

void tm1721_update(void) {
  // if (SYNC(flag_ram_clear)) {
  //   for (u8 i = 0; i < 10; i++) {
  //     seg[i] = 0;
  //   }
  // }
  for (int i = 0; i < sizeof(seg) / sizeof(seg[0]); i++) {
    tm1721_write_reg(i, seg[i]);
  }
}

u8 num_table[] = {
    /*00*/ 0b11011110U,
    /*01*/ 0b01010000U,
    /*02*/ 0b11101100U,
    /*03*/ 0b11111000U,
    /*04*/ 0b01110010U,
    /*05*/ 0b10111010U,
    /*06*/ 0b10111110U,
    /*07*/ 0b11010000U,
    /*08*/ 0b11111111U,
    /*09*/ 0b11111010U,
    /*10*/ 0b00000000U, /* */
    /*11*/ 0b10001110U, /*C*/
    /*12*/ 0b00100000U, /*-*/
    /*13*/ 0b11100010U, /*上口*/
    /*14*/ 0b00001110U, /*L*/
    /*15*/ 0b01110110U, /*H*/
    /*16*/ 0b10100110U, /*F*/
    /*17*/ 0b11010110U, /*N*/
    /*18*/ 0b00111100U, /*下口*/
    /*19*/ 0b11100110U, /*P*/
    /*20*/ 0b01011110U, /*U*/
    /*21*/ 0b10101110U, /*E*/
    /*22*/ 0b00111110U, /*b*/
    /*23*/ 0b11110111U, /*A*/
};

typedef struct {
  u8 addr;
  u8 data;
  /*
   - 1
 7| |2
   - 3
 6| |4
   - 5
  */
} w_num_abs_t;

w_num_abs_t num_abs[4][7] = {
    {{6, 8}, {6, 7}, {7, 3}, {6, 6}, {6, 5}, {7, 2}, {7, 4}},
    {{5, 8}, {5, 7}, {6, 3}, {5, 6}, {5, 5}, {6, 2}, {6, 4}},
    {{4, 8}, {4, 7}, {5, 3}, {4, 6}, {4, 5}, {5, 2}, {5, 4}},
    {{3, 8}, {3, 7}, {4, 2}, {3, 6}, {3, 5}, {4, 1}, {4, 3}},
};

typedef struct {
  u8 num[4];
  u8 is_blink[4];
} w_num_t;

// w_num_t w_num;
// void w_num_set(u8 i, u8 n) { w_num.num[i] = n; }
// void w_num_clr(u8 i) { w_num.num[i] = 10; }
// void W_NUM_disp(void) {
//   for (u8 i = 0; i < 4; i++) {
//     w_num_abs_t *k = num_abs[i];
//     u8 v = num_table[w_num.num[i]];
//     for (u8 j = 0; j < 7; j++) {
//       if (v & 0x80) {
//         SET(k->addr, BIT(k->data));
//       } else {
//         CLR(k->addr, BIT(k->data));
//       }
//       // PRINT("I:%d D:%d K:%d,%d V:%d\n", i, w_num.num[i], k->addr, k->data,
//       //       BIT(k->data));
//       v <<= 1;
//       k++;
//     }
//   }
// }
void W_oC_disp(void) {
  w_num_set(3, 11);
  SET(4, BIT4);
}
void W_OC_disp(void) {
  w_num_set(2, 13);
  w_num_set(3, 11);
}
void W_H_disp(void) { w_num_set(0, 15); }
void W_on_disp(void) {
  w_num_set(2, 18);
  w_num_set(3, 17);
}
void W_off_disp(void) {
  w_num_set(1, 18);
  w_num_set(2, 16);
  w_num_set(3, 16);
}
void W_of_disp(void) {
  w_num_set(2, 18);
  w_num_set(3, 16);
}
void W_HF_disp(void) {
  w_num_set(0, 15);
  w_num_set(1, 16);
}
void W_L_disp(void) {
  w_num_set(0, 14);
  w_num_set(1, 12);
}
void W_NAGA_disp(void) { w_num_set(0, 12); }
void W_PERCENT_disp(void) { SET(3, BIT2); }
void W_M_disp(void) { SET(2, BIT8); }
void W_dot_2_disp(void) { SET(5, BIT1); }
void W_dot_2_clear(void) { CLR(5, BIT1); }
void W_DEFAULT_BG_disp(void) {
  SET(9, BIT8);  // T2
  SET(6, BIT8);  // T3
  SET(6, BIT2);  // T5

  // if (flash.temp_unit == TEMP_TYPE_C) SET(2, BIT6);
  if (mbfr.run_status_get >= 6 && mbfr.run_status_get <= 8) {
    W_decorate_bar_off();
  } else if (mbfr.run_status_get != 0) {
    W_decorate_bar_on();
  } else if(1 == is_auto_control_ex()) {
    W_decorate_bar_blink();
  } else {
    W_decorate_bar();
  }
  if (0 != mbfr.run_status_get) W_FAN_rotate_disp();
  if (is_mb_oilpump()) W_OILPUMP_disp();
  if (get_timing_on_en() || get_timing_off_en()) W_CLOCK_disp();
  W_RF_disp();
}

void W_FAN_disp(void) {
  SET(1, BIT4);
  SET(1, BIT6);
  SET(1, BIT7);
  SET(1, BIT8);
  SET(2, BIT2);
  SET(2, BIT3);
  SET(2, BIT4);
}
void W_FAN_rotate_disp(void) {
  W_FAN_disp();
  static u8 i;
  CYCLE_0(i, 12);
  BETWEEN(i, 1, 2) { CLR(1, BIT6); }
  BETWEEN(i, 3, 4) { CLR(1, BIT4); }
  BETWEEN(i, 5, 6) { CLR(1, BIT8); }
  BETWEEN(i, 7, 8) { CLR(2, BIT4); }
  BETWEEN(i, 9, 10) { CLR(2, BIT3); }
  BETWEEN(i, 11, 12) { CLR(2, BIT2); }
  SET(1, BIT7);
}

void W_MOUNTAIN_disp(void) { SET(8, BIT1); }

void W_TEMP_SHELL_disp(void) { SET(9, 1); }

void W_RF_disp(void) {
  if (is_rf_paring()) {
    SET(8, BIT8);
    SET(9, BIT3);
    SET(9, BIT4);
    SET(8, BIT7);

    static u8 i;
    CYCLE_0(i, 80);
    BETWEEN(i, 1, 20) {
      CLR(9, BIT3);
      CLR(9, BIT4);
      CLR(8, BIT8);
    }
    BETWEEN(i, 21, 41) {
      CLR(9, BIT3);
      CLR(9, BIT4);
    }
    BETWEEN(i, 41, 60) { CLR(9, BIT3); }
  } else if (flash.rf_addr) {
    SET(8, BIT8);
    SET(9, BIT3);
    SET(9, BIT4);
    SET(8, BIT7);
  }
}

void W_CLOCK_disp(void) { SET(8, BIT5); }

void W_OILPUMP_disp(void) { SET(2, BIT6); }
void W_OILGUN_disp(void) { SET(6, BIT1); }
void W_OPTION_disp(void) { SET(2, BIT8); }

void W_decorate_bar(void) {
  SET(1, BIT6);  // T19
  SET(1, BIT7);  // T20
  SET(1, BIT5);  // T18
  SET(1, BIT8);  // T21
  SET(2, BIT1);  // T17
  SET(1, BIT4);  // T22
  SET(2, BIT2);  // T16
  SET(1, BIT3);  // T23
  SET(2, BIT3);  // T15
  SET(1, BIT2);  // T24
  SET(2, BIT4);  // T14
  SET(1, BIT1);  // T25
}
void W_decorate_bar_on(void) {
  CLR(1, BIT6);  // T19
  CLR(1, BIT7);  // T20
  CLR(1, BIT5);  // T18
  CLR(1, BIT8);  // T21
  CLR(2, BIT1);  // T17
  CLR(1, BIT4);  // T22
  CLR(2, BIT2);  // T16
  CLR(1, BIT3);  // T23
  CLR(2, BIT3);  // T15
  CLR(1, BIT2);  // T24
  CLR(2, BIT4);  // T14
  CLR(1, BIT1);  // T25
  static u8 i;
  CYCLE_0(i, 60);
  BETWEEN(i, 1, 60) {
    SET(1, BIT6);  // T19
    SET(1, BIT7);  // T20
  }
  BETWEEN(i, 11, 60) {
    SET(1, BIT5);  // T18
    SET(1, BIT8);  // T21
  }
  BETWEEN(i, 21, 60) {
    SET(2, BIT1);  // T17
    SET(1, BIT4);  // T22
  }
  BETWEEN(i, 31, 60) {
    SET(2, BIT2);  // T16
    SET(1, BIT3);  // T23
  }
  BETWEEN(i, 41, 60) {
    SET(2, BIT3);  // T15
    SET(1, BIT2);  // T24
  }
  BETWEEN(i, 51, 60) {
    SET(2, BIT4);  // T14
    SET(1, BIT1);  // T25
  }
}
void W_decorate_bar_off(void) {
  W_decorate_bar();
  static u8 i;
  CYCLE_0(i, 60);
  BETWEEN(i, 1, 60) {
    CLR(2, BIT4);  // T14
    CLR(1, BIT1);  // T25
  }
  BETWEEN(i, 11, 60) {
    CLR(2, BIT3);  // T15
    CLR(1, BIT2);  // T24
  }
  BETWEEN(i, 21, 60) {
    CLR(2, BIT2);  // T16
    CLR(1, BIT3);  // T23
  }
  BETWEEN(i, 31, 60) {
    CLR(2, BIT1);  // T17
    CLR(1, BIT4);  // T22
  }
  BETWEEN(i, 41, 60) {
    CLR(1, BIT5);  // T18
    CLR(1, BIT8);  // T21
  }
  BETWEEN(i, 51, 60) {
    CLR(1, BIT6);  // T19
    CLR(1, BIT7);  // T20
  }
}
void W_decorate_bar_blink(void) {
  __BLINKON {
    SET(1, BIT6);  // T19
    SET(1, BIT7);  // T20
    SET(1, BIT5);  // T18
    SET(1, BIT8);  // T21
    SET(2, BIT1);  // T17
    SET(1, BIT4);  // T22
    SET(2, BIT2);  // T16
    SET(1, BIT3);  // T23
    SET(2, BIT3);  // T15
    SET(1, BIT2);  // T24
    SET(2, BIT4);  // T14
    SET(1, BIT1);  // T25
  }
  __BLINKOFF {
    CLR(1, BIT6);  // T19
    CLR(1, BIT7);  // T20
    CLR(1, BIT5);  // T18
    CLR(1, BIT8);  // T21
    CLR(2, BIT1);  // T17
    CLR(1, BIT4);  // T22
    CLR(2, BIT2);  // T16
    CLR(1, BIT3);  // T23
    CLR(2, BIT3);  // T15
    CLR(1, BIT2);  // T24
    CLR(2, BIT4);  // T14
    CLR(1, BIT1);  // T25
  }
}

void W_ERROR_disp(void) {
  static u8 i;
  CYCLE_0(i, 60);
  u8 error = get_error();
  // error = 3;
  if (error == 1 || error == 2) {  // 电压
    BETWEEN(i, 1, 30) { CLR(6, BIT2); }
  } else if (error == 3) {  // 点火塞
    BETWEEN(i, 1, 30) { CLR(2, BIT5); }
    BETWEEN(i, 31, 60) { SET(2, BIT5); }
  } else if (error == 4) {  // 油泵
    BETWEEN(i, 1, 30) { CLR(2, BIT6); }
    BETWEEN(i, 31, 60) { SET(2, BIT6); }
  } else if (error == 5 || error == 9) {  // 加热温度过高或传感器
    // BETWEEN(i, 1, 30) { CLR(1, BIT2); }
  } else if (error == 6) {  // 电机
    // BETWEEN(i, 1, 30) {
    //   CLR(3, BIT1);
    //   CLR(3, BIT2);
    //   CLR(3, BIT4);
    //   CLR(2, BIT8);
    //   CLR(2, BIT7);
    //   CLR(2, BIT6);
    //   CLR(3, BIT3);
    // }
  } else if (error == 7) {  // 断线
    // BETWEEN(i, 1, 30) { SET(3, BIT5); }
  } else if (error == 8 || error == 10) {  // 火焰熄灭或点火失败
    // BETWEEN(i, 1, 30) {
    //   CLR(1, BIT8);
    //   CLR(1, BIT7);
    //   CLR(1, BIT4);
    //   CLR(1, BIT3);
    //   CLR(1, BIT6);
    //   CLR(1, BIT5);
    // }
  }
}


void W_COLON_disp(void) { SET(7, BIT1); }

void W_HZ_disp(void) { SET(3, BIT1); }
void W_RPM_disp(void) { SET(3, BIT3); }
void W_V_disp(void) { SET(3, BIT4); }

void W_OILPUMP_disp(void) { SET(2, BIT5); }
void W_OPTION_disp(void) { SET(8, BIT6); }