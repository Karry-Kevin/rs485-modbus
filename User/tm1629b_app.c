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

u8 seg[8] = {0x00};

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

void tm1629b_set_bit(u8 addr, u8 data) { seg[addr] |= data; }
void tm1629b_clr_bit(u8 addr, u8 data) { seg[addr] &= ~data; }

#define SET(addr, data) tm1629b_set_bit(addr, data)
#define CLR(addr, data) tm1629b_clr_bit(addr, data)

u8 flag_ram_clear;
void tm1629b_ram_clear(void) {
  for (u8 i = 0; i < 8; i++) {
    seg[i] = 0;
  }
  // flag_ram_clear = 1;
}

void tm1629b_clear_point_beween_num(void)
{
  CLR(0,BIT5);  //colon
  CLR(2,BIT5);  //colon
  CLR(2,BIT6);  //top point
  CLR(4,BIT6);  //top point
}

#if 0
void tm1629b_update(void) {
  // if (SYNC(flag_ram_clear)) {
  //   for (u8 i = 0; i < 10; i++) {
  //     seg[i] = 0;
  //   }
  // }

  // CS_L;

    tm1629b_write_reg(8, seg[0]);
    DelayMs(1000);
    seg[0] = 0xff;
    tm1629b_write_reg(8, seg[0]);
    DelayMs(1000);
    seg[0] = 0X00;

  for (int i = 0; i < sizeof(seg) / sizeof(seg[0]); i++) {
    for(int j = 0x00 ; j < 8 ; j++)
    {
      seg[i] |= (0x01 << j);
      tm1629b_write_reg(i+8, seg[i]);
      DelayMs(500);
    }
    // tm1629b_write_reg(i, 0x00);

    seg[i] = 0x00;
    tm1629b_write_reg(i+8, seg[i]);
    DelayMs(1000);
    seg[i] = 0xff;
    tm1629b_write_reg(i+8, seg[i]);
    DelayMs(1000);
    // seg[i] = 0xFF;
    // tm1629b_write_reg(i+8, seg[i]);
  }
}

#else

void tm1629b_update(void) {
  // if (SYNC(flag_ram_clear)) {
  //   for (u8 i = 0; i < 10; i++) {
  //     seg[i] = 0;
  //   }
  // }

  // CS_L;
  for (int i = 0; i < sizeof(seg) / sizeof(seg[0]); i++) {
    tm1629b_write_reg(i+8, seg[i]);
  }
  
}
#endif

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
    /*23*/ 0b11110110U, /*A*/ 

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
    {{4-1, 6}, {6-1, 6}, {8-1, 5}, {8-1, 6}, {2-1, 5}, {4-1, 5}, {6-1, 5}},
    {{4-1, 4}, {6-1, 4}, {6-1, 3}, {8-1, 4}, {2-1, 3}, {4-1, 3}, {8-1, 3}},
    {{4-1, 2}, {6-1, 2}, {8-1, 1}, {8-1, 2}, {2-1, 1}, {4-1, 1}, {6-1, 1}},
    {{3-1, 8}, {5-1, 8}, {7-1, 7}, {7-1, 8}, {1-1, 7}, {3-1, 7}, {5-1, 7}},
};

typedef struct {
  u8 num[4];
  u8 is_blink[4];
} w_num_t;

w_num_t w_num;
void w_num_set(u8 i, u8 n) { w_num.num[i] = n; }
void w_num_clr(u8 i) { w_num.num[i] = 10; }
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

void w_num_disp(void) {
  for (u8 i = 0; i < 4; i++) {
    w_num_abs_t *k = num_abs[i];
    u8 v = num_table[w_num.num[i]];
    for (u8 j = 0; j < 7; j++) {
      if (v & 0x80) {
        SET(k->addr, BIT(k->data));
      } else {
        CLR(k->addr, BIT(k->data));
      }
      // PRINT("I:%d D:%d K:%d,%d V:%d\n", i, w_num.num[i], k->addr, k->data,
      //       BIT(k->data));
      v <<= 1;
      k++;
    }
  }
}
void W_oC_disp(void) {
  w_num_set(3, 11);
  SET(2, BIT6);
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
  w_num_clr(0);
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
// void W_PERCENT_disp(void) { SET(3, BIT2); }
// void W_M_disp(void) { SET(2, BIT8); }
void W_dot_2_disp(void) { SET(4, BIT6); }
void W_dot_2_clear(void) { CLR(4, BIT6); }

void W_DEFAULT_BG_disp(void) {
  // SET(1, BIT5);

  // SET(7, BIT5);
  // SET(7, BIT7);
  // SET(7, BIT8);
  // SET(8, BIT2);
  // SET(8, BIT3);
  // SET(8, BIT4);

  // SET(2, BIT6);

  // if (!is_power_off()) W_FAN_rotate_disp();
  // if (is_mb_oilpump()) W_OILPUMP_disp();
  // if (get_timing_on_en() || get_timing_off_en()) W_CLOCK_disp();
  // W_RF_disp();
  W_MODE_disp();
  // W_CLEANING_MODE_disp();
  W_ONLY_FAN_MODE_disp();
  W_VOICE_disp();
  W_BLE_PAIR_disp();
  W_BLE_disp();
  W_AUTO_SS_disp();
  W_ENHANSE_HEATING_MODE_disp();
  W_START_LIGHT_disp();
}

void W_START_LIGHT_disp(void)
{
  if(mbfr.run_status_get >= TASK_Self_Test && mbfr.run_status_get <= TASK_Shutdown || is_auto_control_ex() 
    ||  mbfr.run_status_get == TASK_OnlyFanRun || mbfr.run_status_get == TASK_Cleaning || mbfr.run_status_get == TASK_AUTO_SS)
  {
    SET(4,BIT5);
    SET(6,BIT5);
    SET(6,BIT6);
  }
  else
  {
    CLR(4,BIT5);
    CLR(6,BIT5);
    CLR(6,BIT6);
  }

}

void W_ENHANSE_HEATING_MODE_disp(void)
{
  if(flash.hot_mode == 2)
  {
    SET(6,BIT4);
  }
  else
  {
    CLR(6,BIT4);
  }
}

void W_AUTO_SS_disp(void)
{
  if(is_auto_control_ex() && mbfr.run_status_get == TASK_IdleMode)
  // if(mbfr.run_status_get == TASK_AUTO_SS)
  {
    SET(1, BIT2);
  }
  else
  {
    CLR(1, BIT2);
  }

  if(is_auto_control_ex() && mbfr.run_status_get > TASK_IdleMode)
  {
    SET(1, BIT4);
  }
  else
  {
    CLR(1, BIT4);
  }
}

void W_VOICE_disp(void)
{
  if(flash.sound_switch)
  {
    SET(4, BIT4);
  }
  else
  {
    CLR(4, BIT4);
  }
}

void W_BLE_PAIR_disp(void)
{
  if(is_ble_rc_pair())  //
  {
    static u8 i;
    CYCLE_0(i, 40);
    BETWEEN(i, 1, 20)
    {
      SET(1,BIT6);
    }

    BETWEEN(i, 20, 40)
    {
      CLR(1,BIT6);
    }
  }
  else
  {
    if(flash.rf_addr == 0x00 && flash.rf_addr_h2 == 0x00)  // no rf addr
    {
      CLR(1,BIT6);
    }
    else
    {
      SET(1, BIT6);
    }
  }
}
void W_BLE_disp(void) //ble_pair
{
  if(get_ble_conn())
  {
    SET(2,BIT4);
  }
  else
  {
    CLR(2,BIT4);
  }
}

void W_MODE_disp(void)
{
  if(flash.temp_type == TEMP_TYPE_AUTO)
  {
    SET(0, BIT8);
    CLR(0, BIT6);
  }
  else
  {
    CLR(0, BIT8);
    SET(0, BIT6);
  }
}

// void W_CLEANING_MODE_disp(void)
// {
//   if(mbfr.run_status_get == TASK_Cleaning)
//   {
//     SET(0, BIT3);
//   }
//   else
//   {
//     CLR(0, BIT3);
//   }
// }

void W_ONLY_FAN_MODE_disp(void)
{
  if(mbfr.run_status_get == TASK_OnlyFanRun)
  {
    SET(0, BIT3);
  }
  else
  {
    CLR(0, BIT3);
  }
}

void W_FAN_disp(void) {
  // SET(1, BIT4);
  // SET(1, BIT6);
  // SET(1, BIT7);
  // SET(1, BIT8);
  // SET(2, BIT2);
  // SET(2, BIT3);
  // SET(2, BIT4);
}
void W_FAN_rotate_disp(void) {
  // W_FAN_disp();
  // static u8 i;
  // CYCLE_0(i, 12);
  // BETWEEN(i, 1, 2) { CLR(1, BIT6); }
  // BETWEEN(i, 3, 4) { CLR(1, BIT4); }
  // BETWEEN(i, 5, 6) { CLR(1, BIT8); }
  // BETWEEN(i, 7, 8) { CLR(2, BIT4); }
  // BETWEEN(i, 9, 10) { CLR(2, BIT3); }
  // BETWEEN(i, 11, 12) { CLR(2, BIT2); }
  // SET(1, BIT7);
}

void W_MOUNTAIN_disp(void) { SET(2, BIT3); }

void W_TEMP_SHELL_disp(void) { SET(9, 1); }

void W_RF_disp(void) {
  if (is_rf_paring()) {
    // SET(8, BIT8);
    // SET(9, BIT3);
    // SET(9, BIT4);
    // SET(8, BIT7);

    static u8 i;
    // CYCLE_0(i, 80);
    // BETWEEN(i, 1, 20) {
    //   CLR(9, BIT3);
    //   CLR(9, BIT4);
    //   CLR(8, BIT8);
    // }
    // BETWEEN(i, 21, 41) {
    //   CLR(9, BIT3);
    //   CLR(9, BIT4);
    // }
    // BETWEEN(i, 41, 60) { CLR(9, BIT3); }

    CYCLE_0(i, 40);
    BETWEEN(i, 1, 20) {
      SET(1, BIT6);
    }

    BETWEEN(i, 20, 40) {
      CLR(1, BIT6);
    }

  } else if (flash.rf_addr) {
    // SET(8, BIT8);
    // SET(9, BIT3);
    // SET(9, BIT4);
    // SET(8, BIT7);
      SET(1, BIT6);
  }
}

void W_CLOCK_disp(void) { 
  // SET(8, BIT5);
 }

void W_COLON_disp(void) { 
  SET(0, BIT5);
  SET(2, BIT5);

}

void W_HZ_disp(void) {
  //  SET(3, BIT1); 
  }
void W_RPM_disp(void) {
  //  SET(3, BIT3); 
  }
void W_V_disp(void) { 
  // SET(3, BIT4);
 }

void W_OILPUMP_disp(void) { 
  // SET(2, BIT5);
 }
void W_OPTION_disp(void) { 
  SET(0, BIT4);
 }

void test_(uint8_t i,uint8_t j)
{
    SET(i, j);

}
void W_decorate_bar(void) {
}
void W_decorate_bar_on(void) {
  // w_num_set(2,17);
  // w_num_set(3,18);
  // static u8 i;
  // CYCLE_0(i, 30);
  // BETWEEN(i, 1, 10) { SET(TM1650_DIG2, BIT8); }
  // BETWEEN(i, 11, 20) {
  //   w_num_set(2,17);
  //   w_num_set(3,18);
  // }
  // BETWEEN(i, 21, 30) {
  //   SET(TM1650_DIG4, BIT8);
  //   SET(TM1650_DIG4, BIT7);
  // }




}
void W_decorate_bar_off(void) {
  // CLR(TM1650_DIG4, BIT8);
  // CLR(TM1650_DIG3, BIT8);
  // CLR(TM1650_DIG2, BIT8);
  // CLR(TM1650_DIG1, BIT8);
  // CLR(TM1650_DIG4, BIT7);
  // static u8 i;
  // CYCLE_0(i, 30);
  // BETWEEN(i, 1, 10) {
  //   SET(TM1650_DIG4, BIT8);
  //   SET(TM1650_DIG4, BIT7);
  // }
  // BETWEEN(i, 11, 20) {
  //   SET(TM1650_DIG3, BIT8);
  //   SET(TM1650_DIG1, BIT8);
  // }
  // BETWEEN(i, 21, 30) { SET(TM1650_DIG2, BIT8); }

  // //   SET(TM1650_DIG4, BIT8);
  // //   SET(TM1650_DIG3, BIT8);
  // //   SET(TM1650_DIG2, BIT8);
  // //   SET(TM1650_DIG1, BIT8);
  // //   SET(TM1650_DIG4, BIT7);
  // //   static u8 i;
  // //   CYCLE_0(i, 30);
  // //   BETWEEN(i, 1, 10) { CLR(TM1650_DIG2, BIT8); }
  // //   BETWEEN(i, 11, 20) {
  // //     CLR(TM1650_DIG3, BIT8);
  // //     CLR(TM1650_DIG1, BIT8);
  // //   }
  // //   BETWEEN(i, 21, 30) {
  // //     CLR(TM1650_DIG4, BIT8);
  // //     CLR(TM1650_DIG4, BIT7);
  // //   }


  CLR(4,BIT5);
  CLR(6,BIT5);
  CLR(6,BIT6);
}


void W_standby_disp(void)
{

  static u8 i;
  CYCLE_0(i, 80);
  BETWEEN(i, 1, 30)
  {
    SET(1,BIT6);
  }
  BETWEEN(i, 20, 120)
  {
    CLR(1,BIT6);
  }
}
