#ifndef __LED_FLASH_H__
#define __LED_FLASH_H__
#include "main.h"

void led_set_flash_count(uint8_t short_count, uint8_t long_count);
void led_fsm_init(void);
void led_fsm_poll(void);

#endif
