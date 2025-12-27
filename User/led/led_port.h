// board_leds.h
#ifndef __LED_PORT_H__
#define __LED_PORT_H__

enum{
    LED_ID_ERROR = 0x00,
    LED_ID_RUN,
};

void leds_init(void);

#endif