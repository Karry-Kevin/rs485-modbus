#include "main.h"
#include "rf.h"

i8 RF_Count;  // timer counter
u8 RF_Index;  // receive buffer pointer
u8 BitCount;  // received bits counter
u8 rfBuffer_full;
u8 RF_State;        // receiver state
u8 RF_PortSampled;  // sampled RF signal

u8 RF_BUFFER[ReceiveBuffer];  // receive buffer

u16 rf_paring_flag;
u16 rf_duplication_flag;
#define RF_TIME_TICK 10
#define RF_PAIRING_TIME 15000 / RF_TIME_TICK
#define RF_DUPLICATION_TIME 150 / RF_TIME_TICK

typedef struct {
  u8 (*parse)(u8 *buffer);
  void (*process)(u8 *buffer);
  u8 bit_width;
} RfProtocol;

RfProtocol *current_protocol;

void rf_rx_sm(void) {
  if (RF_SampledPort != 0) {
    RF_PortSampled = 1;
    //    PRINT("T");
  } else {
    //    PRINT("F");
    RF_PortSampled = 0;
  }

  if (rfBuffer_full == 1) return;
  switch (RF_State)  // state machine main switch
  {
    case RF_0_TO_1:
      if (RF_PortSampled == 0)  // sampling RF pin
      {                         // falling edge detected  ____
                                //                            |
                                //                            |_____
        RF_State = RF_1_TO_0;
      } else  // while high
      {
        if (--RF_Count < HIGH_TO) {
          // PRINT("HIGH_TO\n");
          RF_State = RF_RESET;  // reset if too long
        }
      }
      break;
    case RF_1_TO_0:
      if (RF_PortSampled == 1)         // sampling RF pin
      {                                // rising edge detected   _____
                                       //                       |
                                       //                   ____|
        RF_BUFFER[RF_Index] <<= 0x01;  // Shift Bit
        if (RF_Count <= 0x00) {
          RF_BUFFER[RF_Index] |= 0x01;
        } else {
          RF_BUFFER[RF_Index] &= 0xFE;
        }
        RF_Count = 0x00;  // Reset counter
        RF_State = RF_0_TO_1;
        if ((++BitCount & 0x07) == 0x00) {
          RF_Index++;
        }
        if (BitCount >= current_protocol->bit_width) {
          rfBuffer_full = 1;
          RF_State = RF_RESET;
        }
      } else  // still low
      {
        if (++RF_Count >= LOW_TO)  // too long low
        {
          // PRINT("LOW_TO\n");
          RF_State = RF_SYNCHRO;  // fail back into RFSYNC state
          BitCount = 0x00;
          RF_Index = 0x00;  // reset pointers
        }
      }
      break;
    case RF_SYNCHRO:
      if (RF_PortSampled == 1)  // sampling RF pins
      {  // rising edge detected  ___                  ___
         //                          |   <-Header->   |
         //                          |________________|
        if (RF_Count < SHORT_HEAD)  // too short, no header
        {
          // PRINT("SHORT_HEAD\n");
          RF_State = RF_RESET;
        } else {
          RF_Count = 0x00;       // restart counter
          RF_State = RF_0_TO_1;  // Header
        }
      } else  // Still low
      {
        if (++RF_Count >= LONG_HEAD)  // too long, no header
        {
          // PRINT("LONG_HEAD\n");
          RF_State = RF_RESET;
        }
      }
      break;
    default:                  // State Initial
      RF_State = RF_SYNCHRO;  // reset state machine
      RF_Count = 0x00;
      BitCount = 0x00;
      RF_Index = 0x00;
      break;
  }  // switch
}

u8 parse_protocol1(u8 *buffer) {
  u8 check = crc16_modbus(buffer, 5) >> 8 & 0x0F;
  PRINT("check: %X\n", check);
  if ((buffer[5] & 0x0F) != check) return 0;
  if (rf_paring_flag != 0) {
    rf_paring_flag = 0;
    page_jump_to(PAGE_MAIN);
    WT588F_Play_Index(17);
    memcpy(&flash.rf_addr, &RF_BUFFER[0], 3);
    flash_save();
  }
  if (!memcmp(&flash.rf_addr, &RF_BUFFER[0], 3)) return 1;
  return 0;
}

enum {
  P1_TEMP_UP = 0x20,
  P1_TEMP_DOWN = 0x10,
  P1_POWER_ON = 0x80,
  P1_POWER_OFF = 0x40,
};

void process_protocol1(u8 *buffer) {
  static u8 last_cmd;
  static u8 last_data;
  u8 cmd = buffer[5] & 0xF0;
  u8 data = buffer[4];
  if (cmd == last_cmd && data == last_data && rf_duplication_flag != 0) {
    return;
  }
  last_cmd = cmd;
  last_data = data;
  rf_end_duplicate();
  switch (cmd) {
    case P1_TEMP_UP:
    case P1_TEMP_DOWN:;
      u8 fore_temp = flash.temp_set;
      set_temp_set(data & 0x7F);
      if (flash.temp_set > fore_temp)
        WT588F_Play_Index(3);
      else if (flash.temp_set < fore_temp)
        WT588F_Play_Index(4);
      break;
    case P1_POWER_ON:
      mb_power_on();
      break;
    case P1_POWER_OFF:
      mb_power_off();
      break;
  }
  temp_type_set(!((data & 0x80) == 0) ? TEMP_TYPE_AUTO : TEMP_TYPE_MAMUAL);
}
RfProtocol protocol1 = {
    .parse = parse_protocol1,
    .process = process_protocol1,
    .bit_width = 48,
};
#define P2_CHECK(a, b) RF_BUFFER[2] != a &&RF_BUFFER[3] != b
u8 parse_protocol2(u8 *buffer) {
  if (P2_CHECK(0x08, 0x78) && P2_CHECK(0x02, 0x44) && P2_CHECK(0x05, 0x04) &&
      P2_CHECK(0x11, 0x58))
    return 0;
  if (rf_paring_flag != 0) {
    rf_paring_flag = 0;
    page_jump_to(PAGE_MAIN);
    WT588F_Play_Index(17);
    memcpy(&flash.rf_addr, &RF_BUFFER[0], 2);
    flash_save();
  }
  if (!memcmp(&flash.rf_addr, &RF_BUFFER[0], 2)) return 1;
  return 0;
}

enum {
  P2_TEMP_UP = 0x08,
  P2_TEMP_DOWN = 0x02,
  P2_POWER_ON = 0x11,
  P2_POWER_OFF = 0x05,
};

void process_protocol2(u8 *buffer) {
  static u8 last_cmd;
  static u8 last_data;
  u8 cmd = buffer[2];
  u8 data = buffer[3];
  if (cmd == last_cmd && data == last_data && rf_duplication_flag != 0) {
    return;
  }
  last_cmd = cmd;
  last_data = data;
  rf_end_duplicate();

  switch (cmd) {
    case P2_TEMP_UP:
      temp_set_change(1);
      break;
    case P2_TEMP_DOWN:
      temp_set_change(-1);
      break;
    case P2_POWER_ON:
      mb_power_on();
      break;
    case P2_POWER_OFF:
      mb_power_off();
      break;
  }
}
RfProtocol protocol2 = {
    .parse = parse_protocol2,
    .process = process_protocol2,
    .bit_width = 31,
};

void rf_handle(void) {
  APPROACH_ZERO(rf_duplication_flag);
  APPROACH_ZERO(rf_paring_flag);
  if (rfBuffer_full) {
    print_hex(RF_BUFFER, 6);
    if (current_protocol->parse(RF_BUFFER)) {
      print_hex_ex("pass", RF_BUFFER, 6);
      // slpsm_awake();
      current_protocol->process(RF_BUFFER);
    }
    rfBuffer_full = 0;
  }
}

u8 is_rf_paring(void) { return rf_paring_flag != 0; }

void rf_end_duplicate(void *parameter) {
  rf_duplication_flag = RF_DUPLICATION_TIME;
}

void rf_start_paring(void) {
  rf_paring_flag = RF_PAIRING_TIME;
  WT588F_Play_Index(16);
}

void rf_protocal_set(u8 n) {
  if (n == 1) {
    current_protocol = &protocol1;
    flash.rf_protocal = 1;
  } else if (n == 2) {
    current_protocol = &protocol2;
    flash.rf_protocal = 2;
  }
  flash_save();
}
void rf_init(void) {
  GPIOB_ModeCfg(GPIO_Pin_7, GPIO_ModeIN_Floating);
  rf_protocal_set(flash.rf_protocal);
  memset(RF_BUFFER, 0, 6);
  RF_State = RF_RESET;
  // t_end_paring =
  //     rt_timer_create("end_paring", rf_end_paring, RT_NULL,
  //                     5 * RT_TICK_PER_SECOND, RT_TIMER_FLAG_ONE_SHOT);
  // t_end_duplicate = rt_timer_create("end_duplicate", rf_end_duplicate,
  // RT_NULL,
  //                                   300, RT_TIMER_FLAG_ONE_SHOT);
}
