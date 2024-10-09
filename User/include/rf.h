#pragma once
#include "mydef.h"

enum {
  RF_RESET,
  RF_SYNCHRO,
  RF_0_TO_1,
  RF_1_TO_0,
  RF_RECCOMP,
};
#define RF_SampledPort GPIOB_ReadPortPin(GPIO_Pin_7)

// #define NBIT       flash.rf_bit_width

#define LONG_HEAD 125  // long  head 10mS
#define SHORT_HEAD 65  // short head  7mS
#define HIGH_TO -25    // high periods
#define LOW_TO 25      // low  periods

#define ReceiveBuffer 6

void rf_protocal_set(u8 n);

void rf_init(void);

u8 is_rf_paring(void);

void rf_start_paring(void);

void rf_rx_sm(void);

void rf_handle(void);
