#ifndef DISP_H
#define DISP_H

typedef enum {
  PAGE_NULL,
  PAGE_MAIN,
  PAGE_REMOTE,
  PAGE_OILPUMP,
  PAGE_TIMING,
  PAGE_SETTING,
  PAGE_ERROR,
  PAGE_BLE_PAIR,
  PAGE_SHOW,
  PAGE_STANDBY,

} page_t;

typedef enum {
  EVT_NULL,
  G_INIT,
  G_UPDATE,
  G_EXIT,
  G_JUMP,
  I_ENCODER_ROLL,
  I_BTN_INPUT,
} evt_type_t;

typedef struct {
  evt_type_t type;
  u8 pl1;
  u8 pl2;
  u8 pl3;
  page_t page;
  void *pl4;
} evt_t;

typedef void (*fn_disp_init_t)(evt_t);
typedef void (*fn_disp_update_t)(evt_t);
typedef void (*fn_disp_exit_t)(evt_t);
typedef void (*fn_disp_btn_input_t)(evt_t);

typedef struct {
  fn_disp_init_t init;
  fn_disp_update_t update;
  fn_disp_exit_t exit;
  fn_disp_btn_input_t btn_input;
} fn_disp_page_t;

typedef struct {
  page_t page_prev;
  page_t page_now;
} disp_manage_t;

void disp_init(void);

void disp_mq_send(evt_t evt);

void disp_mq_handle(void);

void page_jump_to(page_t page);

extern u8 flash_freq;
extern u8 flash_period;
#define BLINK_DEF \
  u8 flash_freq;  \
  u8 flash_period = 100;
#define BLINK_TICK flash_freq = (flash_freq + 1) % flash_period
#define __BLINKON if (flash_freq % flash_period < flash_period / 2)
#define __BLINKON_EX(x) if (flash_freq % flash_period < flash_period / x)
#define __BLINKOFF else

void temp_set_is_changed(void);
#endif
