#ifndef __DRV_WT588E_H__
#define __DRV_WT588E_H__


#include "main.h"


#define WT588E_DATA_UNIT 512

typedef struct dev_wt588e
{
    uint8_t play_switch;
    uint8_t play_index;
    uint8_t play_count;
    uint8_t play_volume;
    uint8_t flag_play;

    uint16_t sum_send;
    uint16_t sum_rec;

    void (*delay_us)(uint16_t us);
    void (*delay_ms)(uint16_t ms);

    uint8_t (*write_cmd)(struct dev_wt588e * wt588e_t,uint8_t data,uint16_t us_delay);   //实现SPI控制指令，SPI模式0
    uint8_t (*write_byte)(struct dev_wt588e * wt588e_t,uint8_t data,uint16_t us_delay);  //实现SPI接收数据校验，SPI模式1

    void (*init)(struct dev_wt588e * wt588e_t);
    void (*set_play_index)(struct dev_wt588e * wt588e_t,uint8_t index);

    void (*stop)(struct dev_wt588e * wt588e_t);
    void (*play)(struct dev_wt588e * wt588e_t);

    void (*handle)(struct dev_wt588e * wt588e_t);
    void (*ticks)(struct dev_wt588e * wt588e_t);

    void (*change_all_data_start)(struct dev_wt588e * wt588e_t);
    void (*change_data_end)(struct dev_wt588e * wt588e_t);
    uint8_t (*change_pack_start)(struct dev_wt588e * wt588e_t);
    void (*change_pack_send)(struct dev_wt588e * wt588e_t,uint8_t* data,uint16_t len);

    void (*change_single_data_start)(struct dev_wt588e * wt588e_t,uint8_t addr);

    uint8_t (*change_all_data)(struct dev_wt588e * wt588e_t);
    uint8_t (*change_single_data)(struct dev_wt588e * wt588e_t,uint8_t addr);


}dev_wt588e_t;

#define PIN_HIGH(port_t,pin_t) R32_PA_OUT |= pin_t
#define PIN_LOW(port_t,pin_t) R32_PA_CLR |= pin_t
#define PIN_READ(port_t,pin_t) (R32_PA_PIN & (pin_t))

extern dev_wt588e_t wt588e;

void WT588F_Play_Index(u8 index);


#endif

