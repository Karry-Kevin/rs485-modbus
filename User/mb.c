#include "main.h"

#define HANDLE_TICK 100  // ms
#define UART_DIR_OUT GPIOA_SetBits(GPIO_Pin_10)
#define UART_DIR_IN GPIOA_ResetBits(GPIO_Pin_10)

const uint8_t oil_cap_table[] = {5, 7, 9, 10, 15, 20};
const uint8_t oil_type_table[] = {16, 22, 28, 32};

typedef struct {
  u8 head;           /* 起始字符 0xA6 */
  u8 len;            /* 不含本字节数据长度 */
  u8 product_id;     /* 产品类型 ID */
  u8 run_status_set; /* 机器运行状态 */
  u8 fuel_type;      /* 燃油类型 */
  u8 temp_l;         /* 加热温度下限 */
  u8 temp_h;         /* 加热温度上限 */
  u8 oil_l;          /* 最小泵油量 */
  u8 oil_h;          /* 最大泵油量 */
  u16 fanspd_l;      /* 最小风速 */
  u16 fanspd_h;      /* 最大风速 */
  u8 vol_work;       /* 工作电压 */
  u8 ignition_power; /* 点火塞功率 */
  u8 temp_type;      /* 控温类型 */
  u8 power_level;    /*输出功率级别*/
  u8 work_time;      /* 工作时间 */
  u16 altitude;      /* 海拔高度 */
  u8 heat_type;      /* 加热状态类型 */
  u8 r[2];           /* 保留 */
  u8 cnt;            /* 发送次数计数值 */
  u16 check;         /* 校验码 */
} __attribute__((packed)) mb_water_send_frame_t;
void mb_water_send_frame_init(mb_water_send_frame_t* f);
typedef struct {
  u8 head;               /* 起始字符 0x76 */
  u8 len;                /* 不含本字节数据长度 */
  u8 run_status_set;     /* 机器运行状态 */
  u8 temp_env;           /* 环境温度 */
  u8 temp_set;           /* 设定温度 */
  u8 oil_l;              /* 最小泵油量 */
  u8 oil_h;              /* 最大泵油量 */
  u16 fanspd_l;          /* 最小风速 */
  u16 fanspd_h;          /* 最大风速 */
  u8 vol_work;           /* 工作电压 */
  u8 hot_mode;           /* 强热模式 */
  u8 temp_type;          /* 控温类型 */
  u8 temp_l;             /* 加热温度下限 */
  u8 temp_h;             /* 加热温度上限 */
  u8 ignition_power;     /* 点火塞功率 */
  u8 oilpump_status_set; /* 手动泵油开关 */
  u8 oil_cap;            /* 油箱容量 */
  u8 oil_flow;           /* 油泵流量 */
  u16 altitude;          /* 海拔高度 */
  u16 check;             /* 校验码 */
} __attribute__((packed)) mb_wind_send_frame_t;
void mb_wind_send_frame_init(mb_wind_send_frame_t* f);

// typedef struct {
//   u8 head;            /* 起始字符 0x76 */
//   u8 len;             /* 不含本字节数据长度 */
//   u8 run_status_get;  /* 机器运行状态 */
//   u8 error;           /* 故障码 */
//   u16 vol;            /* 实时电压 */
//   u16 fanspd;         /* 实时风速 */
//   u16 fanvol;         /* 实时风扇电压 */
//   u16 temp_shell;     /* 实时壳体温度 */
//   u16 ignition_power; /* 实时点火塞功率 */
//   u16 ignition_curr;  /* 实时点火塞电流 */
//   u8 oilrate;         /* 实时油泵速率 */
//   u8 reserve1[3];     /* 保留 */
//   u8 oilpercent;      /* 实时油量百分比 */
//   u8 reserve2;        /* 保留 */
//   u16 check;          /* 校验码 */
// } __attribute__((packed)) mb_wind_recv_frame_t;
void mb_wind_recv_frame_parse(mb_wind_recv_frame_t* f, u8* raw);

struct {
  u8 send_gap;
  u8 turn_in_cnt;
  u16 lost_time_out;
} uart_status;

typedef struct {
  u8 head;              /* 起始字符 0xFF */
  u8 len;               /* 不含本字节数据长度 */
  u32 rf_addr;          /* 遥控地址 */
  u8 product_type;      /* 产品类型 */
  u8 fuel_type;         /* 燃料类型 */
  u8 language;          /* 语言 */
  u8 sound_switch;      /* 语音开关 */
  u8 temp_l;            /* 温度下限 */
  u8 temp_h;            /* 温度上限 */
  u8 oil_l;             /* 最小泵油频率 */
  u8 oil_h;             /* 最大泵油频率 */
  u16 fanspd_l;         /* 最小风机转速 */
  u16 fanspd_h;         /* 最大风机转速 */
  u8 vol;               /* 供电电压 */
  u8 ignition_power;    /* 点火塞功率 */
  u8 ctrl_type;         /* 控温类型 */
  u8 temp_set;          /* 设定温度 */
  u8 temp_display_type; /* 温度显示类型 */
  u8 auto_switch;       /* 自动启停开关 */
  u8 heat_type;         /* 加热类型(水暖) */
  u8 rf_type;           /* 遥控协议类型 */
  u16 manufacturer_id;  /* 厂商id */
  u8 reserve[2];        /* 保留 */
  u16 check;            /* 校验码 */
} pc_setting_recv_frame_t;
void pc_setting_recv_frame_parse(pc_setting_recv_frame_t* f, u8* raw);
#pragma pack(1)
typedef struct {
  u8 head;          /* 起始字符 0x89 */
  u8 len;           /* 不含本字节数据长度 */
  u8 uuid[8];       /* 设备唯一标识符 */
  u8 runtime[4];    /* 设备运行时间 */
  u16 ignition_cnt; /* 点火次数 */
  u32 reserved;     /* 保留 */
  u16 check;        /* 校验码 */
} mb_info_recv_frame_t;
void mb_info_recv_frame_parse(mb_info_recv_frame_t* f, u8* raw);

// mb_water_send_frame_t f = {
//     .head = 0x6A, .len = 24, .product_id = 0, .cmd = 0,
//    .fuel_type,
//    .temp_l,
//    .temp_h,
//    .oil_l,
//    .oil_h,
//    .fanspd_l,
//    .fanspd_h,
//    .vol_work,
//    .ignition_power,
//    .temp_type,
//    .power_level,
//    .work_time,
//    .altitude,
//    .heat_type,
//    .r[2],
//    .cnt,
//    .check,
// };

mb_wind_send_frame_t fw = {
    .head = 0x76,
    .len = 22,
    .run_status_set = 0,
    // .temp_env = 0,
    // .temp_set = 30,
    // .oil_l = 15,
    // .oil_h = 55,
    // .fanspd_l = SWAP16(1550),
    // .fanspd_h = SWAP16(4500),
    // .vol_work = 240,
    // .fuel_type = 0xFF,
    // .temp_type = 0x32,
    // .temp_l = 8,
    // .temp_h = 35,
    // .ignition_power = 5,
    .oilpump_status_set = 0,
    // .temp_shell_overheat = 250,
    // .mb_param_can_change = 0x47,
    // .altitude = SWAP16(0),
};

mb_wind_recv_frame_t mbfr;
u8 is_sending = 0;
void mb_send(void) {
  is_sending = 1;
  UART_DIR_OUT;
  mb_wind_send_frame_init(&fw);
  fw.check = SWAP16(crc16_modbus(&fw, sizeof(fw) - 2));
  UART1_SendString(&fw, sizeof(fw));
}

void uart_status_reset(void) { uart_status.lost_time_out = 200; }

u8 is_uart_status_lost(void) { return uart_status.lost_time_out == 0; }

void uart_init(void) {
  uart_status_reset();
  GPIOB_SetBits(bTXD1_);
  GPIOB_ModeCfg(bRXD1_, GPIO_ModeIN_PU);  // RXD-配置上拉输入
  GPIOB_ModeCfg(bTXD1_, GPIO_ModeOut_PP_5mA);
  UART1_DefInit();
  GPIOPinRemap(ENABLE, RB_PIN_UART1);  // 使能串口1引脚重映射
  UART_DIR_IN;
  UART1_BaudRateCfg(25000);
  UART1_ByteTrigCfg(UART_7BYTE_TRIG);
  UART1_INTCfg(ENABLE, RB_IER_RECV_RDY | RB_IER_LINE_STAT);
  PFIC_EnableIRQ(UART1_IRQn);

  //  uart1
  GPIOA_ModeCfg(GPIO_Pin_10, GPIO_ModeOut_PP_5mA);
}

static void mb_start_sending(void) {
  UART_DIR_OUT;
  uart_status.turn_in_cnt = 3;
}

uint16_t user_rx_buffer_length_mask = 1024 - 1;
uint16_t user_rx_buffer_write_index = 0;
uint8_t uart_rx_buffer[1024];

void mb_turn_in_handle(void) {
  APPROACH_ZERO(uart_status.turn_in_cnt);
  if (uart_status.turn_in_cnt == 1) {
    is_sending = 0;
    UART_DIR_IN;

    // while (R8_UART1_RFC) (void)R8_UART1_RBR;  // 清空接收缓冲区
    // tmos_memset(uart_rx_buffer, 0, 24);
    // user_rx_buffer_write_index = 0;
  }
}

void mb_handle(void) {
  APPROACH_ZERO(uart_status.lost_time_out);
  if (uart_status.send_gap-- == 0) {
    uart_status.send_gap = 3;
    mb_start_sending();

    mb_send();
  }
}

void mb_send_immediately(void) {
  //  uart_status.send_gap = 1;
}

u8 _is_power_off(void) {
  if (mbfr.run_status_get == 1 || mbfr.run_status_get == 2 ||
      mbfr.run_status_get == 3 || mbfr.run_status_get == 4 ||
      mbfr.run_status_get == 5 || mbfr.run_status_get == TASK_OnlyFanRun ||
      mbfr.run_status_get == TASK_Cleaning) {  // on
    return 0;
  } else if (mbfr.run_status_get == 0 || mbfr.run_status_get == 6 ||
             mbfr.run_status_get == 7 || mbfr.run_status_get == 8) {  // off
    return 1;
  }
}

extern void set_main_st_on_off_freeze(u8 is_on);

void run_status_set_clr(void) {
  if (!_is_power_off() && (fw.run_status_set == Old_PowerOn 
    || fw.run_status_set == START_CLEANING_MODE 
    || fw.run_status_set == Start_only_fan)) {
    fw.run_status_set = Old_Null;
    WT588F_Play_Index(2);
    set_main_st_on_off_freeze(1);
  }
  if (_is_power_off() && fw.run_status_set == Old_PowerOff) {
    fw.run_status_set = Old_Null;
    WT588F_Play_Index(5);
    set_main_st_on_off_freeze(0);
  }
  if (fw.run_status_set == Old_FuelReset && mbfr.oilpercent == 100) {
    fw.run_status_set = Old_Null;
  }
  static u8 last_state = 0x00;
  if (last_state != mbfr.run_status_get) {
    last_state = mbfr.run_status_get;
    fw.run_status_set = Old_Null;
  }
}

// __INTERRUPT
// __HIGH_CODE
// void UART1_IRQHandler(void) {
//   switch (UART1_GetITFlag()) {
//     case UART_II_LINE_STAT:  // 线路状态错误
//       UART1_GetLinSTA();
//       break;
//     case UART_II_RECV_RDY:
//     case UART_II_RECV_TOUT:
//       if (is_sending == 1) {
//         while (R8_UART1_RFC) (void)R8_UART1_RBR;  // 丢弃数据
//         return;
//       }

//       while (R8_UART1_RFC) {
//         uart_rx_buffer[user_rx_buffer_write_index++] = R8_UART1_RBR;
//       }

//       if (uart_rx_buffer[0] == 0x76 && uart_rx_buffer[1] == 0x16 &&
//           user_rx_buffer_write_index >= sizeof(mb_wind_recv_frame_t)) {
//         mb_wind_recv_frame_parse(&mbfr, uart_rx_buffer);
//         memset(uart_rx_buffer, 0, sizeof(uart_rx_buffer));
//       }
//       // pc_setting_recv_frame_parse(0, uart_rx_buffer);
//       if (uart_rx_buffer[0] == 0x89 && uart_rx_buffer[1] == 20 &&
//           user_rx_buffer_write_index >= sizeof(mb_info_recv_frame_t)) {
//         mb_info_recv_frame_parse(0, uart_rx_buffer);
//         memset(uart_rx_buffer, 0, sizeof(uart_rx_buffer));
//       }
//       uart_status_reset();
//       run_status_set_clr();
//       break;
//     default:
//       break;
//   }
// }
u8 get_ignition_current(void) { return mbfr.ignition_curr; }
i16 get_temp_shell(void) { return (i16)mbfr.temp_shell; }
u16 get_vol(void) { return mbfr.vol; }
u8 is_error(void) { return mbfr.error > 1 || is_uart_status_lost(); }
u8 get_error(void) {
  if (is_uart_status_lost()) {
    return 7;
  } else {
    return mbfr.error >= 1 ? mbfr.error - 1 : mbfr.error;
  }
}
u8 is_run_status_set_on(void) {
  return fw.run_status_set == Old_PowerOn ? 1 : 0;
}
u8 is_power_off(void) {
  if (_is_power_off())
    return 1;
  else
    return 0;
}

void mb_oilpump_set(u8 is_on) {
  if (mbfr.run_status_get != 0) return;
  if (is_on) {
    fw.oilpump_status_set = Old_PumpOil;
    // WT588F_Play_Index(20);
    // POWER_KEEP;
  } else {
    fw.oilpump_status_set = Old_ExitPumpOil;
    // WT588F_Play_Index(21);
    // POWER_RELEASE;
    mbfr.oilrate = 0;
  }
  mb_send_immediately();
}
u8 get_mb_oilpump_status_set(void) {
  if (fw.oilpump_status_set == Old_PumpOil)
    return 1;
  else if (fw.oilpump_status_set == Old_ExitPumpOil)
    return 0;
}
u8 is_mb_oilpump(void) { return mbfr.oilrate == 0 ? 0 : 1; }

void mb_oilpump_change(void) {
  if (get_mb_oilpump_status_set())
    mb_oilpump_set(0);
  else
    mb_oilpump_set(1);
}

u8 wait_complete_power_off = 0;
void mb_power_on(void) {
  if (!_is_power_off()) return;
  if (is_auto_control_ex()) {
    auto_control_ex_off();
  } else {
    if (flash.auto_control == 1) auto_control_ex_on(1);
    fw.run_status_set = Old_PowerOn;
    mb_send_immediately();
    wait_complete_power_off = 1;
  }
}

//void mb_on_complete_power_off(void) {
//  if (wait_complete_power_off == 1 && mbfr.run_status_get == 0 &&
//      fw.run_status_set != Old_PowerOn && fw.run_status_set != Start_only_fan) {
//    wait_complete_power_off = 0;
//    // POWER_RELEASE;
//    if (get_ble_conn() == 0 && get_error() == 0) {
//      page_jump_to(PAGE_DORMANCY);
//    }
//  }
//}
// 故障开不了机
void mb_on_error_power_off(void) {
  if (get_error() != 0 && mbfr.run_status_get == 0) {
    // POWER_RELEASE;
  }
}

void mb_on_oilpump_off(void) {
  u8 last_oilpump_rate = 0;
  if (last_oilpump_rate != mbfr.oilrate) {
    // 手动泵油停止
    if (last_oilpump_rate != 0 && mbfr.oilrate == 0 &&
        mbfr.run_status_get == 0) {
      // POWER_RELEASE;
    }
    last_oilpump_rate = mbfr.oilrate;
  }
}

void mb_power_off(void) {
  auto_control_ex_off();
  if (_is_power_off()) return;
  fw.run_status_set = Old_PowerOff;
  mb_send_immediately();
  // wait_complete_power_off = 1;
}
void mb_power_change(void) {
  if (is_power_off())
    mb_power_on();
  else
    mb_power_off();
}

void mb_wind_send_frame_init(mb_wind_send_frame_t* f) {
  // f->head = 0x76;
  // f->len = 22;

  if (f->run_status_set == 0xEF) f->run_status_set = 0;
  static u8 mbinfo_cnt = 10;
  if (mbinfo_cnt < 10) {
    mbinfo_cnt++;
  }
  if (mbinfo_cnt == 10 && f->run_status_set == 0) {
    mbinfo_cnt = 0;
    f->run_status_set = 0xEF;
  }
  f->temp_env = get_temp_env();
  f->temp_set = flash.temp_set;
  f->oil_l = flash.oil_l;
  f->oil_h = flash.oil_h;
  f->fanspd_l = SWAP16(flash.fanspd_l);
  f->fanspd_h = SWAP16(flash.fanspd_h);
  f->vol_work = flash.vol * 10;
  f->hot_mode = flash.hot_mode;
  f->temp_type = flash.temp_type == TEMP_TYPE_AUTO ? 0x32 : 0xCD;
  f->temp_l = flash.temp_l;
  f->temp_h = flash.temp_h;
  f->ignition_power = (flash.power - 65) / 5;
  // f->oilpump_status_set = 0;
  f->oil_cap = oil_cap_table[flash.oil_capacity];
  f->oil_flow = oil_type_table[flash.oil_flow];
  f->altitude = SWAP16(get_altitude() / 10);
}

void mb_wind_recv_frame_parse(mb_wind_recv_frame_t* f, u8* raw) {
  mb_wind_recv_frame_t* p = (mb_wind_recv_frame_t*)raw;

  u16 check = SWAP16(crc16_modbus(raw, sizeof(mb_wind_recv_frame_t) - 2));
  if (p->check != check) return;

  f->head = p->head;
  f->len = p->len;
  f->run_status_get = p->run_status_get;
  f->error = p->error;
  f->vol = SWAP16(p->vol);
  f->fanspd = SWAP16(p->fanspd);
  f->fanvol = SWAP16(p->fanvol);
  f->temp_shell = SWAP16(p->temp_shell);
  f->ignition_power = SWAP16(p->ignition_power);
  f->ignition_curr = SWAP16(p->ignition_curr);
  f->oilrate = p->oilrate;
  f->reserve1[3];
  f->oilpercent = p->oilpercent;
  f->reserve2;
  f->check = SWAP16(p->check);
}

pc_setting_recv_frame_t pcfr;
void pc_setting_recv_frame_parse(pc_setting_recv_frame_t* f, u8* raw) {
  pc_setting_recv_frame_t* p = (pc_setting_recv_frame_t*)raw;

  u16 check = SWAP16(crc16_modbus(raw, sizeof(pc_setting_recv_frame_t) - 2));
  if (p->check != check) return;
  if (p->head != 0xFF) return;

  flash.rf_addr = SWAP32(p->rf_addr);
  // f->product_type = p->product_type;
  flash.fuel_type = p->fuel_type;
  flash.language = p->language;
  // f->sound_switch = p->sound_switch;
  flash.temp_l = p->temp_l;
  flash.temp_h = p->temp_h;
  flash.oil_l = p->oil_l;
  flash.oil_h = p->oil_h;
  flash.fanspd_l = SWAP16(p->fanspd_l);
  flash.fanspd_h = SWAP16(p->fanspd_h);
  flash.vol = p->vol;
  flash.power = p->ignition_power;
  flash.temp_type = p->ctrl_type;
  flash.temp_set = p->temp_set;
  // f->temp_display_type = p->temp_display_type;
  flash.auto_control = p->auto_switch;
  // f->heat_type = p->heat_type;
  flash.rf_protocal = p->rf_type;
  // f->manufacturer_id = SWAP16(p->manufacturer_id);
  // f->check = SWAP16(p->check);
  flash_save();
}

MbInfo mb_info;

void mb_info_recv_frame_parse(mb_info_recv_frame_t* f, u8* raw) {
  mb_info_recv_frame_t* p = (mb_info_recv_frame_t*)raw;
  u16 check = SWAP16(crc16_modbus(raw, sizeof(mb_info_recv_frame_t) - 2));
  if (p->check != check) return;
  // if (p->check != 0x20B3) return;
  if (p->head != 0x89) return;
  tmos_memcpy(mb_info.uuid, p->uuid, 8);
  tmos_memcpy(mb_info.runtime, p->runtime, 4);
  mb_info.ignition_cnt = SWAP16(p->ignition_cnt);
}

void mb_clean(void) {
  if (mbfr.run_status_get == 0) {
   fw.run_status_set = START_CLEANING_MODE;
    wait_complete_power_off = 1;
    // POWER_KEEP;
  }
}

void mb_only_fan(void) {
  if (mbfr.run_status_get == 0) {
   fw.run_status_set = Start_only_fan;
    wait_complete_power_off = 1;
    // POWER_KEEP;
  }
}

void mb_reset_oil(void)
{
  fw.run_status_set = Reset_oil;
}

void mb_fuel_reset(void) {
  if (mbfr.oilpercent != 100) {
   fw.run_status_set = Old_FuelReset;
  }
}

#define UART_RX_BUF_SIZE 256
#define UART_RX_BUF_MASK (UART_RX_BUF_SIZE - 1)

typedef struct {
  volatile uint16_t read_index;
  volatile uint16_t write_index;
  uint8_t buffer[UART_RX_BUF_SIZE];
} uart_ring_buffer_t;

static uart_ring_buffer_t uart_rx_rb;
static uint8_t uart_rx_timeout_cnt = 0;

// ======================== 初始化函数 ========================
void uart_rx_buffer_init(void) {
  tmos_memset(&uart_rx_rb, 0, sizeof(uart_ring_buffer_t));
  uart_rx_timeout_cnt = 0;
}

// ======================== 中断处理函数 ========================
__INTERRUPT
__HIGH_CODE
void UART1_IRQHandler(void) {
  switch (UART1_GetITFlag()) {
    case UART_II_LINE_STAT:
      UART1_GetLinSTA();  // 处理线路错误
      break;

    case UART_II_RECV_RDY:
    case UART_II_RECV_TOUT:
      if (is_sending) {
        while (R8_UART1_RFC) (void)R8_UART1_RBR;  // 丢弃发送期间的数据
        return;
      }

      // 高效接收数据到环形缓冲区
      while (R8_UART1_RFC) {
        uint16_t next_index = (uart_rx_rb.write_index + 1) & UART_RX_BUF_MASK;

        // 仅当缓冲区有空间时存储
        if (next_index != uart_rx_rb.read_index) {
          uart_rx_rb.buffer[uart_rx_rb.write_index] = R8_UART1_RBR;
          uart_rx_rb.write_index = next_index;

          // 触发帧处理（在中断中处理第一个字节）
          if (uart_rx_rb.write_index == 1) {
            uart_process_received_frames();
          }
        }
      }
      break;

    default:
      break;
  }
}

// ======================== 状态机重定义 ========================
typedef enum {
  FRAME_IDLE,        // 等待帧头
  FRAME_TYPE_CHECK,  // 验证帧类型和长度
  FRAME_RECEIVING,   // 接收数据部分
  FRAME_COMPLETE     // 完成接收
} frame_state_t;

// ======================== 帧类型定义 ========================
typedef struct {
  uint8_t frame_head;
  uint8_t frame_length;
  uint16_t full_frame_size;
} frame_profile_t;

// 已知帧类型配置表
static const frame_profile_t frame_profiles[] = {
    {0x76, 0x16, sizeof(mb_wind_recv_frame_t)},    // 风暖接收帧
    {0x89, 0x14, sizeof(mb_info_recv_frame_t)},    // 信息帧
    {0xFF, 0x1E, sizeof(pc_setting_recv_frame_t)}  // PC设置帧
};
#define FRAME_TYPE_COUNT (sizeof(frame_profiles) / sizeof(frame_profiles[0]))

// ======================== 帧解析状态机 ========================
void uart_process_received_frames(void) {
  static frame_state_t state = FRAME_IDLE;
  static uint8_t frame_type_idx = 0;
  static uint16_t bytes_received = 0;
  static uint16_t frame_length = 0;
  static uint8_t frame_buffer[32];  // 最大帧长度

  while (uart_rx_rb.read_index != uart_rx_rb.write_index) {
    uint8_t data = uart_rx_rb.buffer[uart_rx_rb.read_index];
    uart_rx_rb.read_index = (uart_rx_rb.read_index + 1) & UART_RX_BUF_MASK;
    switch (state) {
      case FRAME_IDLE:
        // 检查是否为有效帧头
        for (frame_type_idx = 0; frame_type_idx < FRAME_TYPE_COUNT;
             frame_type_idx++) {
          if (data == frame_profiles[frame_type_idx].frame_head) {
            frame_buffer[0] = data;
            bytes_received = 1;
            state = FRAME_TYPE_CHECK;
            break;
          }
        }
        // 无效帧头则丢弃
        if (state != FRAME_TYPE_CHECK) {
          // 可选：记录无效帧头计数
        }
        break;

      case FRAME_TYPE_CHECK:
        frame_buffer[bytes_received++] = data;

        // 验证长度字节是否符合预期
        if (data == frame_profiles[frame_type_idx].frame_length) {
          frame_length = frame_profiles[frame_type_idx].full_frame_size;
          state = FRAME_RECEIVING;

          // 特殊处理：如果帧长度只有2字节（头+长度）
          if (bytes_received >= frame_length) {
            state = FRAME_COMPLETE;
          }
        } else {
          // 长度不匹配，立即丢弃帧
          state = FRAME_IDLE;
          // 可选：记录错误类型
        }
        break;

      case FRAME_RECEIVING:
        frame_buffer[bytes_received++] = data;

        // 检查是否接收完整帧
        if (bytes_received >= frame_length) {
          state = FRAME_COMPLETE;
        }
        break;

      case FRAME_COMPLETE:
        // 处理完整帧
        process_complete_frame(frame_type_idx, frame_buffer, frame_length);

        // 重置状态机
        state = FRAME_IDLE;
        bytes_received = 0;
        break;
    }
  }
}

// ======================== 帧处理函数 ========================
void process_complete_frame(uint8_t type_idx, uint8_t* frame_data,
                            uint16_t length) {
  // 校验CRC
  // uint16_t calc_crc = crc16_modbus(frame_data, length - 2);
  // uint16_t recv_crc = (frame_data[length-1] << 8) | frame_data[length-2];

  // if (calc_crc != recv_crc) {
  //     // CRC校验失败
  //     return;
  // }

  // 根据帧类型分发处理
  switch (type_idx) {
    case 0:  // 0x76 风暖帧
      mb_wind_recv_frame_parse(&mbfr, frame_data);
      run_status_set_clr();
      uart_status_reset();  // 重置超时计数器
      break;

    case 1:  // 0x89 信息帧
      mb_info_recv_frame_parse(&mb_info, frame_data);
      uart_status_reset();  // 重置超时计数器
      break;

    case 2:  // 0xFF PC设置帧
      pc_setting_recv_frame_parse(&pcfr, frame_data);
      uart_status_reset();  // 重置超时计数器
      flash_save();
      break;
  }
}

// ======================== 主循环集成 ========================
void _mb_handle(void) {
  APPROACH_ZERO(uart_status.lost_time_out);

  // 超时处理
  // if (uart_rx_timeout_cnt && (--uart_rx_timeout_cnt == 0)) {
  //     // 超时后强制重置状态机
  //     uart_process_received_frames(); // 处理可能存在的半帧
  //     UART_DIR_IN;
  // }

  // 正常发送处理
  if (uart_status.send_gap-- == 0) {
    uart_status.send_gap = 3;
    mb_start_sending();
    mb_send();
  }

  // 主循环中处理帧
  uart_process_received_frames();
//  mb_on_complete_power_off();
  // mb_on_error_power_off();
}



u8 _auto_control_ex = 0;

u8 is_auto_control_ex() { return _auto_control_ex; }

void auto_control_ex_on(u8 force) {
  if (!is_power_off() || force == 1) _auto_control_ex = 1;
}
void auto_control_ex_off() {
  _auto_control_ex = 0;
  // comp_bl_sleep();
}

void comp_power_auto_on(void) {
  if (mbfr.run_status_get == TASK_IdleMode && fw.run_status_set != Old_PowerOn) {
    fw.run_status_set = Old_PowerOn;
    // WT588F_Play_Index(2);
  }
}

void comp_power_auto_off(void) {
  if (mbfr.run_status_get != TASK_IdleMode && mbfr.run_status_get != TASK_Turn_Off &&
      mbfr.run_status_get != TASK_Wait_Off && mbfr.run_status_get != TASK_Shutdown &&
      fw.run_status_set != Old_PowerOff) {
    fw.run_status_set = Old_PowerOff;
    // WT588F_Play_Index(5);
  }
}

#define AUTO_CONTROL_SENSETIVITY 2
void comp_auto_control_impl(void) {  // ON
  if (flash.temp_type == TEMP_TYPE_MAMUAL) {
    flash.auto_control = 0;
    _auto_control_ex = 0;
  }
  if(flash.auto_control == 0) _auto_control_ex = 0;

  // if(flash.auto_control != 0x00 && (mbfr.run_status_get >= TASK_IdleMode && mbfr.run_status_get <= TASK_Normal_Run))
  // {
  //   _auto_control_ex = 0x01;
  // }

  static uint8_t last_error = 0;
  if (last_error == 0 && get_error() != 0) _auto_control_ex = 0;
  last_error = get_error();
  if (_auto_control_ex == 0) return;

  if (HJ_Temperature >= flash.temp_set + 1) {
    comp_power_auto_off();
  }
  if (HJ_Temperature <= flash.temp_set - AUTO_CONTROL_SENSETIVITY) {
    comp_power_auto_on();
  }
}
