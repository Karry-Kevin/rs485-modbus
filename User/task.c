#include "main.h"
#include "mb_rtu_slave.h"
#include "mb.h"
#include "led_engine.h"

#define USER_EVT_1 0x0001

tmosTaskID task_10ms_id;
tmosTaskID task_20ms_id;
tmosTaskID task_50ms_id;
tmosTaskID task_100ms_id;


void led_test_init(void)
{
  GPIOA_ModeCfg(GPIO_Pin_13, GPIO_ModeOut_PP_20mA);
  GPIOA_ModeCfg(GPIO_Pin_12, GPIO_ModeOut_PP_20mA);
}

void led_toggle(void)
{
  static u8 flag = 0x00;
  if(flag)
  {
    flag = 0x00;
    GPIOA_SetBits(GPIO_Pin_13);
    GPIOA_SetBits(GPIO_Pin_12);
  }
  else
  {
    flag = 0x01;
    GPIOA_ResetBits(GPIO_Pin_13);
    GPIOA_ResetBits(GPIO_Pin_12);
  }
}
tmosEvents task_10ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {
    adc_ticks();
    mb_turn_in_handle();
    comp_auto_control_impl();
    MB_Slave_Poll();
    adc_handle();

    tmos_start_task(task_10ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(10));
    return events ^ USER_EVT_1;
  }
}

tmosEvents task_20ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {
    // button_app_ticks();
    // button_handle();
    tmos_start_task(task_20ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(20));
    return events ^ USER_EVT_1;
  }
}

tmosEvents task_50ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {

    tmos_start_task(task_50ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(50));
    return events ^ USER_EVT_1;
  }
}

tmosEvents task_100ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {
    // led_toggle();

    flash_proc();
    led_engine_poll();

    timing_handle();
    _mb_handle();

    ble_pair_without_password_fsm();
    ble_rc_tick();
    tmos_start_task(task_100ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(100));
    return events ^ USER_EVT_1;
  }
}



void app_init(void) {
  ble_init();
  DelayMs(100);
  adc_init();

  e3mu_init();
  uart_init();
  timing_init();
  Tim0_Init();
  MB_Slave_Init(9600);

  // led_test_init();
  led_engine_init();


  task_10ms_id = TMOS_ProcessEventRegister(task_10ms);
  tmos_start_task(task_10ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(10));
  task_20ms_id = TMOS_ProcessEventRegister(task_20ms);
  tmos_start_task(task_20ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(20));
  task_50ms_id = TMOS_ProcessEventRegister(task_50ms);
  tmos_start_task(task_50ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(50));
  task_100ms_id = TMOS_ProcessEventRegister(task_100ms);
  tmos_start_task(task_100ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(100));
  
}