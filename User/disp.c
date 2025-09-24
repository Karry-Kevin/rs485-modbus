#include "main.h"

#define FREEZE_TIME 60
#define DORMANCY_TIME 1500

BLINK_DEF;

#define PAGE(page_name)   \
  [page_name] = {         \
      page_name##_init,   \
      page_name##_update, \
      page_name##_exit,   \
      page_name##_input,  \
  }

void page_jump_to(page_t page);
void page_jump_to_show(uint8_t sth,uint8_t time);

void PAGE_MAIN_init(evt_t evt);
void PAGE_MAIN_update(evt_t evt);
void PAGE_MAIN_exit(evt_t evt);
void PAGE_MAIN_input(evt_t evt);

void PAGE_REMOTE_init(evt_t evt);
void PAGE_REMOTE_update(evt_t evt);
void PAGE_REMOTE_exit(evt_t evt);
void PAGE_REMOTE_input(evt_t evt);

void PAGE_OILPUMP_init(evt_t evt);
void PAGE_OILPUMP_update(evt_t evt);
void PAGE_OILPUMP_exit(evt_t evt);
void PAGE_OILPUMP_input(evt_t evt);

void PAGE_TIMING_init(evt_t evt);
void PAGE_TIMING_update(evt_t evt);
void PAGE_TIMING_exit(evt_t evt);
void PAGE_TIMING_input(evt_t evt);

void PAGE_SETTING_init(evt_t evt);
void PAGE_SETTING_update(evt_t evt);
void PAGE_SETTING_exit(evt_t evt);
void PAGE_SETTING_input(evt_t evt);

void PAGE_ERROR_init(evt_t evt);
void PAGE_ERROR_update(evt_t evt);
void PAGE_ERROR_exit(evt_t evt);
void PAGE_ERROR_input(evt_t evt);

void PAGE_BLE_PAIR_init(evt_t evt);
void PAGE_BLE_PAIR_update(evt_t evt);
void PAGE_BLE_PAIR_exit(evt_t evt);
void PAGE_BLE_PAIR_input(evt_t evt);

void PAGE_SHOW_init(evt_t evt);
void PAGE_SHOW_update(evt_t evt);
void PAGE_SHOW_exit(evt_t evt);
void PAGE_SHOW_input(evt_t evt);

void PAGE_STANDBY_init(evt_t evt);
void PAGE_STANDBY_update(evt_t evt);
void PAGE_STANDBY_exit(evt_t evt);
void PAGE_STANDBY_input(evt_t evt);

disp_manage_t disp = {
    .page_prev = PAGE_NULL,
    .page_now = PAGE_MAIN,
};

fn_disp_page_t disp_page[10] = {PAGE(PAGE_MAIN),     PAGE(PAGE_REMOTE),
                               PAGE(PAGE_OILPUMP),  PAGE(PAGE_TIMING),
                               PAGE(PAGE_SETTING),  PAGE(PAGE_ERROR),
                               PAGE(PAGE_BLE_PAIR), PAGE(PAGE_SHOW),
                               PAGE(PAGE_STANDBY)};

typedef struct {
} widgets_t;

#define MQ_SIZE 10

typedef struct {
  evt_t evt[MQ_SIZE];
  u8 r;
  u8 w;
} disp_mq_t;

disp_mq_t mq;

static inline void disp_mq_init(void) {
  tmos_memset(&mq.evt, 0, sizeof(mq.evt));
  mq.r = 0;
  mq.w = 0;
}

void disp_mq_send(evt_t evt) {
  if ((mq.w + 1) % MQ_SIZE == mq.r) return;
  if (evt.page == PAGE_NULL) evt.page = disp.page_now;
  mq.evt[mq.w] = evt;
  mq.w = (mq.w + 1) % MQ_SIZE;
}

static inline void disp_mq_recv(evt_t* evt) {
  evt->type = EVT_NULL;
  if (mq.w == mq.r) return;
  *evt = mq.evt[mq.r];
  mq.r = (mq.r + 1) % MQ_SIZE;
}

static uint32_t standby_time = 1500;
void reset_standby_time(void) {
  standby_time = 1500;
}
void standby_handle(void)
{
  APPROACH_ZERO(standby_time);
  if(standby_time == 0x00)
  {
    if(disp.page_now != PAGE_STANDBY)
    {
      page_jump_to(PAGE_STANDBY);
    }
  }
}
void disp_mq_handle(void) {
  BLINK_TICK;
  // disp_mq_send((evt_t){G_UPDATE});  // !?

  standby_handle();

  if(mbfr.run_status_get != TASK_IdleMode || is_auto_control_ex() || mbfr.error > 0x01 || mbfr.oilrate > 0x00)
  {
    reset_standby_time();
  }
  evt_t evt;
  disp_mq_recv(&evt);
  if (evt.type == EVT_NULL) return;
  if (evt.page != disp.page_now && evt.type != G_EXIT) return;

  if(evt.type == I_BTN_INPUT && evt.pl2 != NONE_PRESS)
  {
    reset_standby_time();
  }

  switch (evt.type) {
    case G_INIT:
      disp_page[evt.page].init(evt);
      break;
    case G_UPDATE:
      disp_page[evt.page].update(evt);
      break;
    case G_EXIT:
      disp_page[evt.page].exit(evt);
      break;
    case I_BTN_INPUT:
      disp_page[evt.page].btn_input(evt);
      break;
    default:
      break;
  }
}

void disp_mq_test_handle(void) {
  BLINK_TICK;
  // disp_mq_send((evt_t){G_UPDATE});  // !?

  static uint8_t data = 0x01;
  evt_t evt;
  disp_mq_recv(&evt);
  if (evt.type == EVT_NULL) return;
  if (evt.page != disp.page_now && evt.type != G_EXIT) return;
  switch (evt.type) {

    case I_BTN_INPUT:
    {
      u8 btn_id = evt.pl1;
      PressEvent pevt = evt.pl2;
      u8 repeat = evt.pl3;

      PRINT("PEVT:%d,BTN_ID:%d,BTN_CNT:%d\n", pevt, btn_id, repeat);
      switch (btn_id) {
        case BTN_UP:
          data <<= 1;
          tm1629b_write_reg(0x00,data);
          break;
      }
    }
    break;
    default:
      break;
  }
}


void disp_init(void) {
  disp_mq_init();
  page_jump_to(PAGE_MAIN);
}

void page_jump_to(page_t page) {
  disp_mq_send((evt_t){G_EXIT, 0, 0, 0, disp.page_now});
  disp.page_prev = disp.page_now;
  disp.page_now = page;
  disp_mq_send((evt_t){G_INIT, 0, 0, 0, disp.page_now});
  disp_mq_send((evt_t){G_UPDATE, 0, 0, 0, disp.page_now});
}

struct {
  i32 src;
  u8 index;
  u8 freeze;
  u16 dormancy;
  u16 on_off_freeze;
  u8 on_off_target;
} MAIN_st;

enum {
  MAIN_TEMP_ENV,
  MAIN_TEMP_SHELL,
  MAIN_TEMP_SET,
  MAIN_VOL,
  MAIN_ALTITUDE,
  MAIN_TIMING,
};

void set_main_st_on_off_freeze(u8 is_on) {
  MAIN_st.on_off_target = is_on;
  MAIN_st.on_off_freeze = 250;
}

void temp_set_is_changed(void) {
  MAIN_st.freeze = 100;
  MAIN_st.index = MAIN_TEMP_SET;
}

void page_main_dormancy_awake(void) { MAIN_st.dormancy = DORMANCY_TIME; }

void PAGE_MAIN_init(evt_t evt) {
  MAIN_st.index = MAIN_TEMP_ENV;
  page_main_dormancy_awake();
  // TM1650_write_pwm(0);
}

void PAGE_MAIN_update(evt_t evt) {
  APPROACH_ZERO(MAIN_st.freeze);
  APPROACH_ZERO(MAIN_st.dormancy);
  APPROACH_ZERO(MAIN_st.on_off_freeze);
  if (MAIN_st.freeze == 1) MAIN_st.index = MAIN_TEMP_ENV;

  // if (MAIN_st.dormancy == 0 && mbfr.run_status_get == TASK_IdleMode) {
  // TM1650_write_pwm(62);  // TODO dormancy
  // tm1629b_ram_clear();
  // return;
  // } else
  // TM1650_write_pwm(0);

  tm1629b_ram_clear();
  switch (MAIN_st.index) {
    case MAIN_TEMP_ENV:
      MAIN_st.src = get_temp_env();
      // MAIN_st.src = ptc_temp;
      if (MAIN_st.src < 0) {
        MAIN_st.src = -MAIN_st.src;
        W_NAGA_disp();
      } else {
        w_num_clr(0);
      }
      w_num_set(1, MAIN_st.src / 10);
      w_num_set(2, MAIN_st.src % 10);
      W_oC_disp();
      break;
    case MAIN_TEMP_SHELL:
      // W_TEMP_SHELL_disp();
      MAIN_st.src = get_temp_shell();
      if (MAIN_st.src < 0) {
        MAIN_st.src = -MAIN_st.src;
        W_NAGA_disp();
      } else {
        w_num_clr(0);
      }
      if (MAIN_st.src > 99) {
        w_num_set(0, MAIN_st.src / 100 % 10);
        w_num_set(1, MAIN_st.src / 10 % 10);
        w_num_set(2, MAIN_st.src % 10);
      } else {
        w_num_set(1, MAIN_st.src / 10 % 10);
        w_num_set(2, MAIN_st.src % 10);
      }
      W_oC_disp();
      break;
    case MAIN_TEMP_SET:
      if (get_temp_type() == TEMP_TYPE_AUTO) {
        MAIN_st.src = get_temp_set();
        w_num_clr(0);
        w_num_set(1, MAIN_st.src / 10);
        w_num_set(2, MAIN_st.src % 10);
        W_oC_disp();
      } else {
        MAIN_st.src = get_temp_lv();
        W_L_disp();
        w_num_set(2, MAIN_st.src / 10);
        w_num_set(3, MAIN_st.src % 10);
      }
      break;
    case MAIN_VOL:
      MAIN_st.src = get_vol();
      if (MAIN_st.src <= 99) {
        w_num_clr(0);
        w_num_clr(1);
        w_num_set(2, MAIN_st.src / 10 % 10);
        w_num_set(3, MAIN_st.src % 10);
      } else {
        w_num_clr(0);
        w_num_set(1, MAIN_st.src / 100);
        w_num_set(2, MAIN_st.src / 10 % 10);
        w_num_set(3, MAIN_st.src % 10);
      }
      W_dot_2_disp();
      // W_V_disp();
      break;
    case MAIN_ALTITUDE:
      W_MOUNTAIN_disp();
      MAIN_st.src = get_altitude();
      // 21400 = 2140.0


      if (MAIN_st.src / 10 <= 9) {
        w_num_clr(0);
        w_num_clr(1);
        w_num_set(2, MAIN_st.src / 10 % 10);
        w_num_set(3, MAIN_st.src % 10);
        W_dot_2_disp();
      }
      else if (MAIN_st.src / 10 <= 99) {
        w_num_clr(0);
        w_num_set(1, MAIN_st.src / 100 % 10);
        w_num_set(2, MAIN_st.src / 10 % 10);
        w_num_set(3, MAIN_st.src % 10);
        W_dot_2_disp();
      }
      else if (MAIN_st.src / 10 <= 999) {
        w_num_set(0, MAIN_st.src / 1000 % 10);
        w_num_set(1, MAIN_st.src / 100 % 10);
        w_num_set(2, MAIN_st.src / 10 % 10);
        w_num_set(3, MAIN_st.src % 10);
        W_dot_2_disp();
      }
      else if (MAIN_st.src / 10 <= 9999) {
        w_num_set(0, MAIN_st.src / 10000 % 10);
        w_num_set(1, MAIN_st.src / 1000 % 10);
        w_num_set(2, MAIN_st.src / 100 % 10);
        w_num_set(3, MAIN_st.src / 10 % 10);
        W_dot_2_clear();
        // W_dot_2_disp();
      }
      // else if (MAIN_st.src / 10 <= 99) {
      //   w_num_clr(0);
      //   w_num_set(1, MAIN_st.src / 100);
      //   w_num_set(2, MAIN_st.src / 10 % 10);
      //   w_num_set(3, MAIN_st.src % 10);
      //   W_dot_2_disp();
      // } else if (MAIN_st.src / 10 <= 999) {
      //   w_num_set(0, MAIN_st.src / 1000);
      //   w_num_set(1, MAIN_st.src / 100 % 10);
      //   w_num_set(2, MAIN_st.src / 10 % 10);
      //   w_num_set(3, MAIN_st.src % 10);
      //   W_dot_2_disp();
      // } else {
      //   w_num_set(0, MAIN_st.src / 10000);
      //   w_num_set(1, MAIN_st.src / 1000 % 10);
      //   w_num_set(2, MAIN_st.src / 100 % 10);
      //   w_num_set(3, MAIN_st.src / 10 % 10);
      // }
      // W_M_disp();
      break;
    case MAIN_TIMING:
      if (get_timing_on_en()) {
        w_num_set(0, get_timing_on_h() / 10);
        w_num_set(1, get_timing_on_h() % 10);
        w_num_set(2, get_timing_on_m() / 10);
        w_num_set(3, get_timing_on_m() % 10);
        __BLINKON w_num_clr(0);
        __BLINKOFF W_COLON_disp();

      } else if (get_timing_off_en()) {
        w_num_set(0, get_timing_off_h() / 10);
        w_num_set(1, get_timing_off_h() % 10);
        w_num_set(2, get_timing_off_m() / 10);
        w_num_set(3, get_timing_off_m() % 10);
        __BLINKON w_num_clr(1);
        __BLINKOFF W_COLON_disp();
      } else {
        CYCLE_0(MAIN_st.index, 6);
      }
      break;
    default:
      break;
  }

  W_DEFAULT_BG_disp();
  if (MAIN_st.on_off_freeze != 0) {
    __BLINKON {
      w_num_clr(0);
      w_num_clr(1);
      w_num_clr(2);
      w_num_clr(3);
      tm1629b_clear_point_beween_num();
    }
    __BLINKOFF {
      w_num_clr(0);
      w_num_clr(1);
      w_num_clr(2);
      w_num_clr(3);
      tm1629b_clear_point_beween_num();
      if (MAIN_st.on_off_target)
        W_on_disp();
      else
        W_off_disp();
    }
    if (MAIN_st.on_off_target)
      W_decorate_bar_on();
    else
      W_decorate_bar_off();
  }
  if (is_error()) page_jump_to(PAGE_ERROR);
  w_num_disp();
}

void PAGE_MAIN_exit(evt_t evt) {
  // TM1650_write_pwm(0);
  tm1629b_ram_clear();
}

void PAGE_MAIN_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;

  page_main_dormancy_awake();
  // PRINT("PEVT:%d,BTN_ID:%d,BTN_CNT:%d\n", pevt, btn_id, repeat);
  switch (btn_id) {
    case BTN_POWERON:
      if (pevt == LONG_PRESS_START)
        mb_power_change();
      // else if (pevt == PRESS_REPEAT && repeat == 2)
      //   mb_clean();
      else if (pevt == PRESS_REPEAT && repeat == 4)
        mb_only_fan();
      break;
    case BTN_UP:
    case BTN_DOWN:
      switch (pevt) {
        case PRESS_DOWN:
          temp_set_is_changed();
          MAIN_st.index = MAIN_TEMP_SET;
          temp_set_change(btn_id == BTN_UP ? 1 : -1);
          break;
        case LONG_PRESS_START:
          // page_jump_to(btn_id == BTN_UP ? PAGE_REMOTE : PAGE_OILPUMP);
          if(btn_id == BTN_UP)
          {
            ble_rc_start_pair();
          }
          else
          {
            page_jump_to(PAGE_OILPUMP);
          }
          // page_jump_to(btn_id == BTN_UP ? PAGE_MAIN : PAGE_OILPUMP);
          break;
      }
      break;
    case BTN_ENTER:
      switch (pevt) {
        case PRESS_REPEAT:
          switch (repeat) {
            case 1:
              CYCLE_0(MAIN_st.index, 6);
              if ((MAIN_st.index == MAIN_TIMING &&
                   !(get_timing_on_en() || get_timing_off_en())))
                CYCLE_0(MAIN_st.index, 6);
              break;
            case 2:
              temp_set_is_changed();
              temp_type_change();
              break;
            case 3:
              language_change();
              break;
            case 4:
              auto_control_change();
              break;
            case 5:
              hot_mode_change();
              break;
            case 6:
              sound_mute_change();
              break;
            }
          break;
        case LONG_PRESS_START:
          page_jump_to(PAGE_TIMING);
          break;
      }
      break;
  }
}

struct {
  u8 freeze;
} REMOTE_st;

void PAGE_REMOTE_init(evt_t evt) {}
void PAGE_REMOTE_update(evt_t evt) {
  APPROACH_ZERO(REMOTE_st.freeze);
  tm1629b_ram_clear();
  W_HF_disp();
  if (is_rf_paring()) {
    __BLINKON { W_RF_disp(); }
  } else
    W_RF_disp();
  w_num_set(2, 12);
  w_num_set(3, get_rf_protocal());

  if (!REMOTE_st.freeze) __BLINKON {
      w_num_clr(2);
      w_num_clr(3);
    }
  w_num_disp();
  W_DEFAULT_BG_disp();
}
void PAGE_REMOTE_exit(evt_t evt) {}
void PAGE_REMOTE_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;
  REMOTE_st.freeze = FREEZE_TIME;
  switch (btn_id) {
    case BTN_UP:
    case BTN_DOWN:
      switch (pevt) {
        case PRESS_DOWN:
          rf_protocal_set(btn_id == BTN_UP ? 1 : 2);
          rf_start_paring();
          break;
      }
      break;
    case BTN_ENTER:
      // switch (pevt) {
      //   case PRESS_REPEAT:
      page_jump_to(PAGE_MAIN);
      //     break;
      // }
      break;
    case BTN_POWERON:
      page_jump_to(PAGE_MAIN);
      break;
  }
}

struct {
  u8 is_on;
} OILPUMP_st;

void PAGE_OILPUMP_init(evt_t evt) { OILPUMP_st.is_on = 0; }
void PAGE_OILPUMP_update(evt_t evt) {
  tm1629b_ram_clear();
  W_H_disp();
  w_num_set(1, 10);
  // mb_oilpump_set(OILPUMP_st.is_on);
  if (OILPUMP_st.is_on)
    W_on_disp();
  else
    W_of_disp();

  __BLINKON {
    w_num_clr(1);
    w_num_clr(2);
    w_num_clr(3);
  }
  w_num_disp();
  W_DEFAULT_BG_disp();
}
void PAGE_OILPUMP_exit(evt_t evt) {
  if (get_mb_oilpump_status_set()) {
    mb_oilpump_set(0);
  }
}
void PAGE_OILPUMP_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;
  switch (btn_id) {
    case BTN_UP:
    case BTN_DOWN:
      switch (pevt) {
        case PRESS_DOWN:
          OILPUMP_st.is_on = btn_id == BTN_UP ? 1 : 0;
          mb_oilpump_set(OILPUMP_st.is_on);
          if (btn_id == BTN_UP)
            WT588F_Play_Index(20);
          else
            WT588F_Play_Index(21);
          break;
      }
      break;
    case BTN_ENTER:
      switch (pevt) {
        case PRESS_REPEAT:
          page_jump_to(PAGE_MAIN);
          break;
      }
      break;
      // case BTN_POWERON:
      //   page_jump_to(PAGE_MAIN);
      //   break;
  }
}

struct {
  u8 index;
  u8 cursor;
  u8 num[4];
  u16 src;
  u16 freeze;
  int h;
  int m;
} TIMING_st;

enum {
  TIMING_ON,
  TIMING_ON_TIME,
  TIMING_OFF,
  TIMING_OFF_TIME,
};

void PAGE_TIMING_init(evt_t evt) {
  TIMING_st.index = TIMING_ON;
  TIMING_st.cursor = 0;
}
void PAGE_TIMING_update(evt_t evt) {
  APPROACH_ZERO(TIMING_st.freeze);
  tm1629b_ram_clear();
  switch (TIMING_st.index) {
    case TIMING_ON:
      w_num_set(0, 1);
      w_num_set(1, 10);
      w_num_set(2, 18);
      if (get_timing_on_en())
        w_num_set(3, 17);
      else
        w_num_set(3, 16);
      break;
    case TIMING_ON_TIME:
      W_COLON_disp();
      w_num_set(0, TIMING_st.h / 10);
      w_num_set(1, TIMING_st.h % 10);
      w_num_set(2, TIMING_st.m / 10);
      w_num_set(3, TIMING_st.m % 10);
      // w_num_set(0, get_timing_on_h() / 10);
      // w_num_set(1, get_timing_on_h() % 10);
      // w_num_set(2, get_timing_on_m() / 10);
      // w_num_set(3, get_timing_on_m() % 10);
      if (!TIMING_st.freeze) __BLINKON {
          w_num_clr(TIMING_st.cursor);
        }
      break;
    case TIMING_OFF:
      w_num_set(0, 2);
      w_num_set(1, 10);
      w_num_set(2, 18);
      if (get_timing_off_en())
        w_num_set(3, 17);
      else
        w_num_set(3, 16);
      break;
    case TIMING_OFF_TIME:
      W_COLON_disp();
      w_num_set(0, TIMING_st.h / 10);
      w_num_set(1, TIMING_st.h % 10);
      w_num_set(2, TIMING_st.m / 10);
      w_num_set(3, TIMING_st.m % 10);
      // w_num_set(0, get_timing_off_h() / 10);
      // w_num_set(1, get_timing_off_h() % 10);
      // w_num_set(2, get_timing_off_m() / 10);
      // w_num_set(3, get_timing_off_m() % 10);
      if (!TIMING_st.freeze) __BLINKON {
          w_num_clr(TIMING_st.cursor);
        }
      break;
  }
  W_CLOCK_disp();
  w_num_disp();
  W_DEFAULT_BG_disp();
}
void PAGE_TIMING_exit(evt_t evt) {
  if (TIMING_st.index == TIMING_ON_TIME)
    set_timing_on_hm(TIMING_st.h, TIMING_st.m);
  else if (TIMING_st.index == TIMING_OFF_TIME)
    set_timing_off_hm(TIMING_st.h, TIMING_st.m);
}
void PAGE_TIMING_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;
  switch (btn_id) {
    case BTN_UP:
    case BTN_DOWN:
      switch (pevt) {
        case PRESS_DOWN:
          TIMING_st.freeze = FREEZE_TIME;
          if (TIMING_st.index == TIMING_ON) {
            set_timing_on_en(btn_id == BTN_UP ? 1 : 0);
          } else if (TIMING_st.index == TIMING_OFF) {
            set_timing_off_en(btn_id == BTN_UP ? 1 : 0);
          } else if (TIMING_st.index == TIMING_ON_TIME ||
                     TIMING_st.index == TIMING_OFF_TIME) {
            if (TIMING_st.cursor == 0)
              cycle_tens(&TIMING_st.h, btn_id == BTN_UP ? 1 : -1, 0, 9);
            else if (TIMING_st.cursor == 1)
              cycle_units(&TIMING_st.h, btn_id == BTN_UP ? 1 : -1, 0, 9);
            else if (TIMING_st.cursor == 2) {
              cycle_tens(&TIMING_st.m, btn_id == BTN_UP ? 1 : -1, 0, 5);
            } else if (TIMING_st.cursor == 3) {
              cycle_units(&TIMING_st.m, btn_id == BTN_UP ? 1 : -1, 0, 9);
            }
          }
          break;
      }
      break;
    case BTN_ENTER:
      switch (pevt) {
        TIMING_st.freeze = 0;
        case PRESS_DOWN:
          if (TIMING_st.index == TIMING_ON) {
            TIMING_st.cursor = 0;
            CYCLE_0(TIMING_st.index, 4);
            if (!get_timing_on_en())
              CYCLE_0(TIMING_st.index, 4);
            else {
              TIMING_st.h = get_timing_on_h();
              TIMING_st.m = get_timing_on_m();
            }
          } else if (TIMING_st.index == TIMING_ON_TIME) {
            CYCLE_0(TIMING_st.cursor, 4);
            if (TIMING_st.cursor == 0) {
              CYCLE_0(TIMING_st.index, 4);
              set_timing_on_hm(TIMING_st.h, TIMING_st.m);
            }
          } else if (TIMING_st.index == TIMING_OFF) {
            TIMING_st.cursor = 0;
            CYCLE_0(TIMING_st.index, 4);
            if (!get_timing_off_en()) {
              CYCLE_0(TIMING_st.index, 4);
              page_jump_to(PAGE_SETTING);
            } else {
              TIMING_st.h = get_timing_off_h();
              TIMING_st.m = get_timing_off_m();
            }
          } else if (TIMING_st.index == TIMING_OFF_TIME) {
            CYCLE_0(TIMING_st.cursor, 4);
            if (TIMING_st.cursor == 0) {
              CYCLE_0(TIMING_st.index, 4);
              page_jump_to(PAGE_SETTING);
              set_timing_off_hm(TIMING_st.h, TIMING_st.m);
            }
          }
          break;
        case LONG_PRESS_START:
          page_jump_to(PAGE_MAIN);
          break;
      }
      break;
  }
}

struct {
  u8 index;
  u8 cursor;
  int num[4];
  int src;
  u8 freeze;
  u8 pass_en;
} SETTING_st;

enum {
  SETTING_PASS_INPUT,
  SETTING_OIL_L,
  SETTING_OIL_H,
  SETTING_FANSPD_L,
  SETTING_FANSPD_H,
  SETTING_VOL,
  SETTING_POWER,
  SETTING_PASS_CHANGE_EN,
  SETTING_NEW_PASS,
};

void PAGE_SETTING_init(evt_t evt) {
  SETTING_st.index = SETTING_PASS_INPUT;
  SETTING_st.cursor = 0;
  SETTING_st.src = 0;
  SETTING_st.pass_en = 0;
}
void PAGE_SETTING_update(evt_t evt) {
  APPROACH_ZERO(SETTING_st.freeze);
  tm1629b_ram_clear();
  switch (SETTING_st.index) {
    case SETTING_PASS_INPUT:
      for (int i = 0; i < 4; i++) {
        if (SETTING_st.cursor == i) {
          w_num_set(i, (SETTING_st.src / (int)fast_pow(10, 3 - i)) % 10);
        } else {
          w_num_set(i, 12);
        }
      }
      // w_num_set(0, SETTING_st.src / 1000);
      // w_num_set(1, SETTING_st.src / 100 % 10);
      // w_num_set(2, SETTING_st.src / 10 % 10);
      // w_num_set(3, SETTING_st.src % 10);

      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(SETTING_st.cursor);
        }
      break;
    case SETTING_OIL_L:
      W_HZ_disp();
      w_num_set(0, 19);  // P
      w_num_set(1, 12);  // -
      W_dot_2_disp();
      w_num_set(2, SETTING_st.src / 10);
      w_num_set(3, SETTING_st.src % 10);
      if (!SETTING_st.freeze) __BLINKON {
          W_dot_2_clear();
          w_num_clr(2);
          w_num_clr(3);
        }
      break;
    case SETTING_OIL_H:
      W_HZ_disp();
      w_num_set(0, 19);  // P
      w_num_set(1, 12);  // -
      W_dot_2_disp();
      w_num_set(2, SETTING_st.src / 10);
      w_num_set(3, SETTING_st.src % 10);
      if (!SETTING_st.freeze) __BLINKON {
          W_dot_2_clear();
          w_num_clr(2);
          w_num_clr(3);
        }
      break;
    case SETTING_FANSPD_L:
      W_RPM_disp();
      w_num_set(0, SETTING_st.src / 1000);
      w_num_set(1, SETTING_st.src / 100 % 10);
      w_num_set(2, SETTING_st.src / 10 % 10);

      w_num_set(3, 0);
      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(SETTING_st.cursor);
        }
      break;
    case SETTING_FANSPD_H:
      W_RPM_disp();
      w_num_set(0, SETTING_st.src / 1000);
      w_num_set(1, SETTING_st.src / 100 % 10);
      w_num_set(2, SETTING_st.src / 10 % 10);
      w_num_set(3, 0);
      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(SETTING_st.cursor);
        }
      break;
    case SETTING_VOL:
      W_V_disp();
      w_num_set(0, 20);
      w_num_set(1, 12);
      w_num_set(2, SETTING_st.src / 10);
      w_num_set(3, SETTING_st.src % 10);
      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(2);
          w_num_clr(3);
        }
      break;
    case SETTING_POWER:
      w_num_set(0, 19);  // P
      w_num_set(1, 16);  // F
      w_num_set(2, 12);
      w_num_set(3, ((SETTING_st.src - 70) / 5) + 1);
      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(3);
        }
      break;
    case SETTING_PASS_CHANGE_EN:
      w_num_set(0, 10);
      w_num_set(1, 10);
      if (SETTING_st.pass_en)
        W_on_disp();
      else
        W_of_disp();
      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(2);
          w_num_clr(3);
        }
      break;
    case SETTING_NEW_PASS:
      for (int i = 0; i < 4; i++) {
        w_num_set(i, (SETTING_st.src / (int)fast_pow(10, 3 - i)) % 10);
      }
      if (!SETTING_st.freeze) __BLINKON {
          w_num_clr(SETTING_st.cursor);
        }
      break;
  }
  W_OPTION_disp();
  w_num_disp();
  W_DEFAULT_BG_disp();
}
void PAGE_SETTING_exit(evt_t evt) {}
void PAGE_SETTING_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;
  switch (btn_id) {
    case BTN_UP:
    case BTN_DOWN:
      switch (pevt) {
        case PRESS_DOWN:
          SETTING_st.freeze = FREEZE_TIME;

          if (SETTING_st.index == SETTING_PASS_INPUT) {
            if (SETTING_st.cursor == 0)
              cycle_thousands(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            if (SETTING_st.cursor == 1)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            if (SETTING_st.cursor == 2)
              cycle_tens(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            if (SETTING_st.cursor == 3)
              cycle_units(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);

          } else if (SETTING_st.index == SETTING_OIL_L) {
            cycle_value(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 8, 35);

          } else if (SETTING_st.index == SETTING_OIL_H) {
            cycle_value(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1,
                        MAX(flash.oil_l + 10, 20), 90);

          } else if (SETTING_st.index == SETTING_FANSPD_L) {
            if (SETTING_st.cursor == 0)
              cycle_thousands(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 1, 3);
            else if (SETTING_st.cursor == 1 && SETTING_st.src / 1000 == 1)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 3, 9);
            else if (SETTING_st.cursor == 1 && SETTING_st.src / 1000 == 2)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            else if (SETTING_st.cursor == 1 && SETTING_st.src / 1000 == 3)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 2);
            else if (SETTING_st.cursor == 2)
              cycle_tens(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            cycle_value_stuckly(&SETTING_st.src, 0, 1300, 3200);

          } else if (SETTING_st.index == SETTING_FANSPD_H) {
            if (SETTING_st.cursor == 0)
              cycle_thousands(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 3, 5);
            else if (SETTING_st.cursor == 1 && SETTING_st.src / 1000 == 3)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 2, 9);
            else if (SETTING_st.cursor == 1 && SETTING_st.src / 1000 == 4)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            else if (SETTING_st.cursor == 1 && SETTING_st.src / 1000 == 5)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 0);
            else if (SETTING_st.cursor == 2)
              cycle_tens(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            cycle_value_stuckly(&SETTING_st.src, 0, 3200, 5000);

          } else if (SETTING_st.index == SETTING_VOL) {
            cycle_value(&SETTING_st.src, btn_id == BTN_UP ? 12 : -12, 12, 24);

          } else if (SETTING_st.index == SETTING_POWER) {
            cycle_value(&SETTING_st.src, btn_id == BTN_UP ? 5 : -5, 70, 95);

          } else if (SETTING_st.index == SETTING_PASS_CHANGE_EN) {
            SETTING_st.pass_en = 1 - SETTING_st.pass_en;

          } else if (SETTING_st.index == SETTING_NEW_PASS) {
            if (SETTING_st.cursor == 0)
              cycle_thousands(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            if (SETTING_st.cursor == 1)
              cycle_hundreds(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            if (SETTING_st.cursor == 2)
              cycle_tens(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
            if (SETTING_st.cursor == 3)
              cycle_units(&SETTING_st.src, btn_id == BTN_UP ? 1 : -1, 0, 9);
          }
          break;
      }
      break;
    case BTN_ENTER:
      switch (pevt) {
        SETTING_st.freeze = 0;
        case PRESS_DOWN:
          if (SETTING_st.index == SETTING_PASS_INPUT) {
            CYCLE_0(SETTING_st.cursor, 4);
            if (SETTING_st.cursor == 0) {
              if (SETTING_st.src == flash.password || SETTING_st.src == 9009) {
                CYCLE_0(SETTING_st.index, 9);
                SETTING_st.src = flash.oil_l;
              } else
                SETTING_st.src = 0;
            }
          } else if (SETTING_st.index == SETTING_OIL_L) {
            flash.oil_l = SETTING_st.src;
            CYCLE_0(SETTING_st.index, 9);
            SETTING_st.src = flash.oil_h;
            cycle_value_stuckly(&SETTING_st.src, 0, MAX(flash.oil_l + 10, 20),
                                90);
          } else if (SETTING_st.index == SETTING_OIL_H) {
            flash.oil_h = SETTING_st.src;
            CYCLE_0(SETTING_st.index, 9);
            SETTING_st.src = flash.fanspd_l;
          } else if (SETTING_st.index == SETTING_FANSPD_L) {
            CYCLE_0(SETTING_st.cursor, 3);
            if (SETTING_st.cursor == 0) {
              flash.fanspd_l = SETTING_st.src;
              CYCLE_0(SETTING_st.index, 9);
              SETTING_st.src = flash.fanspd_h;
            }
          } else if (SETTING_st.index == SETTING_FANSPD_H) {
            CYCLE_0(SETTING_st.cursor, 3);
            if (SETTING_st.cursor == 0) {
              flash.fanspd_h = SETTING_st.src;
              CYCLE_0(SETTING_st.index, 9);
              SETTING_st.src = flash.vol;
            }
          } else if (SETTING_st.index == SETTING_VOL) {
            flash.vol = SETTING_st.src;
            CYCLE_0(SETTING_st.index, 9);
            SETTING_st.src = flash.power;
          } else if (SETTING_st.index == SETTING_POWER) {
            flash.power = SETTING_st.src;
            CYCLE_0(SETTING_st.index, 9);
          } else if (SETTING_st.index == SETTING_PASS_CHANGE_EN) {
            if (SETTING_st.pass_en) {
              CYCLE_0(SETTING_st.index, 9);
              SETTING_st.src = 0;
            } else {
              page_jump_to(PAGE_MAIN);
              flash_save();
            }
          } else if (SETTING_st.index == SETTING_NEW_PASS) {
            flash.password = SETTING_st.src;
            CYCLE_0(SETTING_st.cursor, 4);
            if (SETTING_st.cursor == 0) {
              page_jump_to(PAGE_MAIN);
              flash_save();
            }
          }
          break;
        case LONG_PRESS_START:
          page_jump_to(PAGE_MAIN);
          break;
      }
      break;
  }
}

void PAGE_BLE_PAIR_init(evt_t evt) { 
  // TM1650_write_pwm(0);
   }
void PAGE_BLE_PAIR_update(evt_t evt) {
  tm1629b_ram_clear();
  w_num_set(0, 22);
  w_num_set(1, 14);
  w_num_set(2, 21);
  __BLINKON {
    w_num_clr(0);
    w_num_clr(1);
    w_num_clr(2);
  }
  w_num_disp();
  W_DEFAULT_BG_disp();
}
void PAGE_BLE_PAIR_exit(evt_t evt) {}
void PAGE_BLE_PAIR_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;
  switch (btn_id) {
    case BTN_UP:
    case BTN_DOWN:
      switch (pevt) {
        case PRESS_DOWN:
          ble_pair_reject();
          break;
      }
      break;
    case BTN_ENTER:
      switch (pevt) {
        case PRESS_DOWN:
          ble_pair_accept();
          break;
      }
      break;
  }
}

struct {
  u8 err_sound_play_gap;
} ERROR_st;

void PAGE_ERROR_init(evt_t evt) {}
void PAGE_ERROR_update(evt_t evt) {
  u8 error = get_error();
  if (error > 0) {
    // tm1629b_clear_point_beween_num();
    tm1629b_ram_clear();
    w_num_set(0, 21);
    w_num_set(1, 12);
    w_num_set(2, error / 10);
    w_num_set(3, error % 10);
    __BLINKON { w_num_clr(1); }
    w_num_disp();
    // W_DEFAULT_BG_disp();
    APPROACH_ZERO(ERROR_st.err_sound_play_gap);
    if (ERROR_st.err_sound_play_gap == 0) {
      ERROR_st.err_sound_play_gap = 200;
      if(error <= 10)
      {
        WT588F_Play_Index(5 + error);
      }
    }
    W_DEFAULT_BG_disp();
  }
  if (!is_error()) page_jump_to(PAGE_MAIN);
}
void PAGE_ERROR_exit(evt_t evt) {}
void PAGE_ERROR_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;

  // PRINT("PEVT:%d,BTN_ID:%d,BTN_CNT:%d\n", pevt, btn_id, repeat);
  switch (btn_id) {
    case BTN_POWERON:
      if (pevt == LONG_PRESS_START) mb_power_change();
      break;
    // case BTN_UP:
    // case BTN_DOWN:
    //   switch (pevt) {
    //     case PRESS_REPEAT:
    //       temp_set_is_changed();
    //       MAIN_st.index = MAIN_TEMP_SET;
    //       temp_set_change(btn_id == BTN_UP ? 1 : -1);
    //       break;
    //     case LONG_PRESS_START:
    //       page_jump_to(btn_id == BTN_UP ? PAGE_REMOTE : PAGE_OILPUMP);
    //       break;
    //   }
    //   break;
    case BTN_ENTER:
      switch (pevt) {
        case PRESS_REPEAT:
          switch (repeat) {
            // case 1:
            //   page_jump_to(PAGE_MAIN);
            // CYCLE_0(MAIN_st.index, 6);
            // if ((WWWMAIN_st.index == MAIN_TIMING &&
            //      !(get_timing_on_en() || get_timing_off_en())))
            //   CYCLE_0(MAIN_st.index, 6);
            // break;
            // case 2:
            //   temp_set_is_changed();
            //   temp_type_change();
            //   break;
            // case 3:
            //   language_change();
            //   WT588F_Play_Index(1);
            //   break;
            case 3:
              language_change();
              break;
            case 6:
              sound_mute_change();
              break;
          }
          break;
        case LONG_PRESS_START:
          mb_power_change();
          break;
          // case LONG_PRESS_START:
          //   page_jump_to(PAGE_TIMING);
          //   break;
      }
      break;
  }
}

typedef enum { SHOW_AC,SHOW_HOT } SHOW;

struct {
  u8 target;
  u8 stay_tick;
} SHOW_st;

void PAGE_SHOW_init(evt_t evt) {}
void PAGE_SHOW_update(evt_t evt) {
  tm1629b_ram_clear();
  if (SHOW_st.target == SHOW_AC) {
    w_num_set(0, 23);
    w_num_set(1, 11);
    w_num_set(2, 12);
    w_num_set(3, flash.auto_control);
    w_num_disp();
  } else if (SHOW_st.target == SHOW_HOT) {
    w_num_set(0, 15);
    w_num_set(1, 18);
    w_num_set(2, 12);
    w_num_set(3, flash.hot_mode == 2 ? 1 : 0);
    w_num_disp();
  }
  APPROACH_ZERO(SHOW_st.stay_tick);
  if (!SHOW_st.stay_tick) page_jump_to(PAGE_MAIN);
  W_DEFAULT_BG_disp();
}
void PAGE_SHOW_exit(evt_t evt) {}
void PAGE_SHOW_input(evt_t evt) {}

void page_jump_to_show(uint8_t sth,uint8_t time) {
  SHOW_st.target = sth;
  SHOW_st.stay_tick = time;
  page_jump_to(PAGE_SHOW);
}


static uint16_t count = 0x00;
void PAGE_STANDBY_init(evt_t evt) {}
void PAGE_STANDBY_update(evt_t evt) {
  tm1629b_ram_clear();
  w_num_clr(0);
  w_num_clr(1); 
  w_num_clr(2);
  w_num_clr(3);
  w_num_disp();
  W_standby_disp();

  if(standby_time > 0x00)
  {
    page_jump_to(PAGE_MAIN);
  }
}
void PAGE_STANDBY_exit(evt_t evt) {}
void PAGE_STANDBY_input(evt_t evt) {
  u8 btn_id = evt.pl1;
  PressEvent pevt = evt.pl2;
  u8 repeat = evt.pl3;

  // PRINT("PEVT:%d,BTN_ID:%d,BTN_CNT:%d\n", pevt, btn_id, repeat);
  if(pevt != NONE_PRESS)
  {
    reset_standby_time();
    page_jump_to(PAGE_MAIN);
  }
}