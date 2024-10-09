#ifndef TM1721_DRV_H
#define TM1721_DRV_H

#define BIT_EMPTY 0
#define BIT1 1 << 0
#define BIT2 1 << 1
#define BIT3 1 << 2
#define BIT4 1 << 3
#define BIT5 1 << 4
#define BIT6 1 << 5
#define BIT7 1 << 6
#define BIT8 1 << 7
#define BITFULL 0xFF
#define BIT(x) 1 << (x - 1)

void tm1721_init(void);
void tm1721_read_key(u8* data);
void tm1721_write_pwm(u8 duty);
void tm1721_clear(void);
void tm1721_write_reg(u8 addr, u8 data);
#endif