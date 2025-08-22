#include "main.h"

#define USER_EVT_1 0x0001

tmosTaskID task_10ms_id;
tmosTaskID task_20ms_id;
tmosTaskID task_50ms_id;
tmosTaskID task_100ms_id;

tmosEvents task_10ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {
    // RemoteCodeProcess();
    // if (UART_SendHoldTime > 0x00) {
    //   if (--UART_SendHoldTime == 0) {
    //     UART_Direction_RX;
    //   }
    // }
    // rf_handle();
    HP20X_DataProcess();
    disp_mq_handle();
    // disp_mq_test_handle();
    // tm1650_update();


  // typedef struct {
  //   union {
  //     u8 data[1];
  //     struct {
  //       u8 none_1 : 2;
  //       u8 k1 : 1;
  //       u8 k2 : 1;
  //       u8 none_2 : 2;
  //       u8 k3 : 1;
  //       u8 k4 : 1;
  //     };
  //   };
  // } data_t;
  //   data_t data;
  //   tm1629b_read_key(&data.data);
    // w_num_set(0,((data>>4)&0x0F%100)/10);
    // w_num_set(1,((data>>4)&0x0F%10)/1);

    // w_num_set(2,((data)&0x0F%100)/10);
    // w_num_set(3,((data)&0x0F%10)/1);

    // w_num_set(0,(data%10000)/1000);
    // w_num_set(1,(data%1000)/100);

    // w_num_set(2,(data%100)/10);
    // w_num_set(3,(data%10)/1);

    // w_num_set(0,data.k1); //上调
    // w_num_set(1,data.k2); //电源
    // w_num_set(2,data.k3); //设置
    // w_num_set(3,data.k4); //下调


    w_num_disp();

    tm1629b_update();

    // adc_ticks();
    wt588e.ticks(&wt588e);
    mb_turn_in_handle();
    comp_auto_control_impl();
    tmos_start_task(task_10ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(10));
    return events ^ USER_EVT_1;
  }
}

tmosEvents task_20ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {
    button_app_ticks();
    button_handle();
    disp_mq_send((evt_t){G_UPDATE});  // !?
    tmos_start_task(task_20ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(20));
    return events ^ USER_EVT_1;
  }
}

tmosEvents task_50ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {

    // if (DataChangeUpdataTime > 0) {
    //   if (--DataChangeUpdataTime == 0) {
    //     CRC16_CHECK(&SystemParameter.U8_DATA[4], ROM_CHECK_LENGHT);
    //     SystemParameter.Struct.CRC_DATA.DATA = CRC_DATA.CRC_REG;
    //     IAP_Data_ReadWrite(WRITE_DATA, 0, &SystemParameter, ROM_DATA_LENGHT);
    //   }
    // }
    // if (UART_ReceiveTime > 0) {
    //   UART_ReceiveTime--;
    // } else {
    //   UART_ReceiveIndex = 0x00;
    // }
    // SystemCountUpdate();
    // SerialDataTransmit();
    // UART_DataProcessing();
    // comp_bl_sm();
    tmos_start_task(task_50ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(50));
    return events ^ USER_EVT_1;
  }
}

tmosEvents task_100ms(tmosTaskID task_id, tmosEvents events) {
  if (events & USER_EVT_1) {

    // disp_loop();

    flash_proc();
    wt588e_handle(&wt588e);
    timing_handle();
    // WT588F_AudioPlay();
    _mb_handle();
    // adc_handle();


    ble_pair_without_password_fsm();
    ble_rc_tick();
    tmos_start_task(task_100ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(100));
    return events ^ USER_EVT_1;
  }
}

void app_init(void) {
  ble_init();
  DelayMs(100);
  // adc_init();
  // TM1650_init();

  e3mu_init();
  key_init();
  uart_init();
  tm1629b_init();


  disp_init();
  // rf_init();
  timing_init();
  HP20X_Initial();
  // EC11_Init();
  // Tim0_Init();
  wt588e_init(&wt588e);
  DelayMs(500);
  wt588e.set_play_index(&wt588e,0x01);
  wt588e_handle(&wt588e);
  DelayMs(400);

  task_10ms_id = TMOS_ProcessEventRegister(task_10ms);
  tmos_start_task(task_10ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(10));
  task_20ms_id = TMOS_ProcessEventRegister(task_20ms);
  tmos_start_task(task_20ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(20));
  task_50ms_id = TMOS_ProcessEventRegister(task_50ms);
  tmos_start_task(task_50ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(50));
  task_100ms_id = TMOS_ProcessEventRegister(task_100ms);
  tmos_start_task(task_100ms_id, USER_EVT_1, MS1_TO_SYSTEM_TIME(100));
  
}