// led_engine.h
#ifndef LED_ENGINE_H_
#define LED_ENGINE_H_

#include <stdint.h>

typedef struct {
    uint8_t  short_cnt;
    uint8_t  long_cnt;
    uint16_t short_cycle_ms;
    uint16_t long_cycle_ms;
    uint16_t idle_ms;
} led_profile_t;

void led_engine_init(void);
void led_engine_poll(void);

#endif