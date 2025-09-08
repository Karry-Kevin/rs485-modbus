#include "drv_wt588e.h"
#include "CH59x_sys.h"
// #include "ch32v20x_conf.h"

#define SWITCH_ON 1
#define SWITCH_OFF 0
#define WT588E_TICK_TIME 1500
#define SYS_TICK_TIME 10

void wt588e_init(dev_wt588e_t * wt588e_t);
void wt588e_set_play_index(dev_wt588e_t * wt588e_t,uint8_t index);
void wt588e_play(dev_wt588e_t * wt588e_t);
void wt588e_stop_play(dev_wt588e_t * wt588e_t);
void wt588e_ticks(dev_wt588e_t * wt588e_t);
void wt588e_handle(dev_wt588e_t * wt588e_t);

void wt588e_data_change_all_start(dev_wt588e_t * wt588e_t);
void wt588e_data_change_single_start(dev_wt588e_t * wt588e_t,uint8_t addr);
void wt588e_data_change_end(dev_wt588e_t * wt588e_t);
uint8_t wt588e_data_change_pack_start(dev_wt588e_t * wt588e_t);
void wt588e_data_change_pack_sned(dev_wt588e_t * wt588e_t,uint8_t* data,uint16_t len);
uint8_t wt588e_data_change_all(dev_wt588e_t * wt588e_t );
uint8_t wt588e_data_change_single(dev_wt588e_t * wt588e_t,uint8_t addr);


uint8_t wt588e_spi_swap_mode1(dev_wt588e_t * wt588e_t,uint8_t data,uint16_t us_delay);
uint8_t wt588e_spi_swap_mode0(dev_wt588e_t * wt588e_t,uint8_t data,uint16_t us_delay);

dev_wt588e_t wt588e = {
    .delay_ms = mDelaymS,
    .delay_us = mDelayuS,

    .sum_rec = 0x00,
    .sum_send = 0x00,


    .init = wt588e_init,
    .set_play_index = wt588e_set_play_index,
    .play = wt588e_play,
    .stop = wt588e_stop_play,

    .handle = wt588e_handle,
    .ticks = wt588e_ticks,

    .change_all_data_start = wt588e_data_change_all_start,
    .change_data_end = wt588e_data_change_end,
    .change_single_data_start = wt588e_data_change_single_start,
    .change_single_data = wt588e_data_change_single,
    .change_all_data = wt588e_data_change_all,
    .change_pack_start = wt588e_data_change_pack_start,
    .change_pack_send = wt588e_data_change_pack_sned,


    .write_cmd = wt588e_spi_swap_mode0,
    .write_byte = wt588e_spi_swap_mode1,
};


#define CS_PORT GPIOA
#define CS_PIN GPIO_Pin_14

#define SCLK_PORT GPIOA
#define SCLK_PIN GPIO_Pin_13

#define MOSI_PORT GPIOA
#define MOSI_PIN GPIO_Pin_12

#define MISO_PORT GPIOA
#define MISO_PIN GPIO_Pin_12

static inline void set_mode_read(void) {	
    // GPIO_InitTypeDef GPIO_InitStructure =   { 0 };
    // GPIO_InitStructure.GPIO_Pin = MOSI_PIN | MISO_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// GPIO_Init( MOSI_PORT, &GPIO_InitStructure);

    GPIOA_ModeCfg(MISO_PIN, GPIO_ModeIN_Floating); // 设置MISO为浮空输入模式
}

static inline void set_mode_write(void) {	
    // GPIO_InitTypeDef GPIO_InitStructure =   { 0 };
    // GPIO_InitStructure.GPIO_Pin = MOSI_PIN | MISO_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// GPIO_Init( MOSI_PORT, &GPIO_InitStructure);

    GPIOA_ModeCfg(MISO_PIN, GPIO_ModeOut_PP_5mA); // 设置MISO为推挽输出模式
}


void wt588e_io_init(void)
{
//	GPIO_InitTypeDef GPIO_InitStructure =   { 0 };

	// GPIO_InitStructure.GPIO_Pin = CS_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// GPIO_Init( CS_PORT, &GPIO_InitStructure);
	
	// GPIO_InitStructure.GPIO_Pin = SCLK_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// GPIO_Init( SCLK_PORT, &GPIO_InitStructure);

	// GPIO_InitStructure.GPIO_Pin = MOSI_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// GPIO_Init( MOSI_PORT, &GPIO_InitStructure);

    GPIOA_ModeCfg(MOSI_PIN, GPIO_ModeOut_PP_20mA);
    GPIOA_ModeCfg(SCLK_PIN, GPIO_ModeOut_PP_20mA);
    GPIOA_ModeCfg(CS_PIN, GPIO_ModeOut_PP_20mA); 



	// GPIO_InitStructure.GPIO_Pin = MISO_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// GPIO_Init( MISO_PORT, &GPIO_InitStructure);

}

uint8_t wt588e_spi_swap_mode1(dev_wt588e_t * wt588e_t,uint8_t data,uint16_t us_delay)
{
    uint8_t receive_byte = 0x00;
    for(uint8_t i=0;i<8;i++)
    {
        PIN_HIGH(SCLK_PORT,SCLK_PIN);       //SCKL high
        if(data & (0x80>>i))
        {    PIN_HIGH(MOSI_PORT,MOSI_PIN);  }    //MOSI high
        else    
        {   PIN_LOW(MOSI_PORT,MOSI_PIN);   }     //MOSI low

        set_mode_read();
        wt588e_t->delay_us(us_delay*10);

        PIN_LOW(SCLK_PORT,SCLK_PIN);       //SCKL low
        if(PIN_READ(MISO_PORT,MISO_PIN))    //read MISO
            receive_byte |= (0x80>>i);
        set_mode_write();
        wt588e_t->delay_us(us_delay*10);

    }
    return receive_byte;
}


uint8_t wt588e_spi_swap_mode0(dev_wt588e_t * wt588e_t,uint8_t data,uint16_t us_delay)
{
    uint8_t receive_byte = 0x00;
    for(uint8_t i=0;i<8;i++)
    {
        if(data & (0x80>>i))
        {    PIN_HIGH(MOSI_PORT,MOSI_PIN);  }    //MOSI high
        else
        {   PIN_LOW(MOSI_PORT,MOSI_PIN);   }     //MOSI low

        wt588e_t->delay_us(us_delay * 2);
        // set_mode_read();

        PIN_HIGH(SCLK_PORT,SCLK_PIN);       //SCKL high
        if(PIN_READ(MISO_PORT,MISO_PIN))    //read MISO
            receive_byte |= (0x80>>i);
        wt588e_t->delay_us(us_delay * 2);
        // set_mode_write();
        PIN_LOW(SCLK_PORT,SCLK_PIN);       //SCKL low
        // wt588e_t->delay_us(us_delay);
    }
    return receive_byte;
}




void wt588e_init(dev_wt588e_t * wt588e_t)
{
    wt588e_io_init();
	if(flash.sound_switch == SWITCH_ON)
	{
		wt588e_t->play_switch = SWITCH_ON; // 默认上电开启语音播放
	}
	else
	{
		wt588e_t->play_switch = SWITCH_OFF; // 默认上电关闭语音播放
	}
    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  
    wt588e_t->delay_ms(5);
    wt588e_t->write_cmd(wt588e_t,0xF1,250);
    wt588e_t->write_cmd(wt588e_t,0x3F,250);
    PIN_HIGH(CS_PORT,CS_PIN);
}

void wt588e_set_play_index(dev_wt588e_t * wt588e_t,uint8_t index)
{
    u16 audio_index = (flash.language * 23); // 获得当前语言的，语音首地址 1种语音占 23个播放段
    audio_index += index;						 // 加上播放地址
    // if (AudioData.AudioIndex!=Index || (AudioData.AudioIndex!=3 && AudioData.AudioIndex!=4) )
    if(wt588e_t->play_index != audio_index || 
    (index!=3 && index!=4 && index!=20 && index!=21))
    {
        wt588e_t->play_index = audio_index;
        wt588e_t->play_count = 1;
        wt588e_t->play_volume = 0x3F;
    }
}


void wt588e_stop_play(dev_wt588e_t * wt588e_t)
{
    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  
    wt588e_t->delay_ms(5);

    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  
    wt588e_t->delay_ms(5);
    wt588e_t->write_cmd(wt588e_t,0xF1,100);
    wt588e_t->write_cmd(wt588e_t,wt588e_t->play_volume,100);
    PIN_HIGH(CS_PORT,CS_PIN);  

}

void wt588e_play(dev_wt588e_t * wt588e_t)
{
    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  

    wt588e_t->delay_ms(5);
    wt588e_t->write_cmd(wt588e_t,0xFF,250);
    wt588e_t->write_cmd(wt588e_t,0xEF,250);
    PIN_HIGH(CS_PORT,CS_PIN);  

    wt588e_t->delay_ms(5);

    // PIN_LOW(SCLK_PORT,SCLK_PIN);  
    // PIN_LOW(CS_PORT,CS_PIN);  
    // wt588e_t->delay_ms(5);
    // wt588e_t->write_cmd(wt588e_t,0xF1,100);
    // wt588e_t->write_cmd(wt588e_t,wt588e_t->play_volume,100);
    // PIN_HIGH(CS_PORT,CS_PIN);  

    // wt588e_t->delay_ms(5);

    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  
    wt588e_t->delay_ms(5);
    wt588e_t->write_cmd(wt588e_t,0xF3,250);
    wt588e_t->write_cmd(wt588e_t,wt588e_t->play_index,250);
    PIN_HIGH(CS_PORT,CS_PIN);  

    PIN_LOW(MOSI_PORT,MOSI_PIN);
}   

void wt588e_ticks(dev_wt588e_t * wt588e_t)
{
    static uint16_t wt588e_tick = WT588E_TICK_TIME /SYS_TICK_TIME,tick_count = 0x00;
    if(++tick_count < wt588e_tick)
    {
        return ;
    }
    tick_count = 0x00;
	//---------------------------------------------
    wt588e_t->flag_play = ENABLE;

}


void wt588e_handle(dev_wt588e_t * wt588e_t)
{

	if(flash.sound_switch == SWITCH_ON)
	{
		wt588e_t->play_switch = SWITCH_ON; 
	}
	else
	{
		wt588e_t->play_switch = SWITCH_OFF; 
	}

    if(wt588e_t->play_switch == SWITCH_OFF)
    {
        wt588e_t->play_count = 0x00;
        wt588e_t->play_index = 0x00;
    }

    // if(wt588e_t->flag_play == ENABLE)
    // {
    //     wt588e_t->flag_play = DISABLE;
        if(wt588e_t->play_count > 0x00)
        {
            wt588e_play(wt588e_t);
            wt588e_t->play_count --;
        }
    // }

}


void wt588e_data_change_all_start(dev_wt588e_t * wt588e_t)
{
    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  

    wt588e_t->delay_ms(5);

    wt588e_t->write_cmd(wt588e_t,0xE1,100);
    wt588e_t->delay_us(20);
    wt588e_t->write_cmd(wt588e_t,0xFF,100);

    wt588e_t->sum_send = 0x01E0;
    PIN_HIGH(CS_PORT,CS_PIN);  
}

void wt588e_data_change_single_start(dev_wt588e_t * wt588e_t,uint8_t addr)
{
    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  

    wt588e_t->delay_ms(5);

    wt588e_t->write_cmd(wt588e_t,0xE0,100);

    wt588e_t->delay_us(20);

    wt588e_t->write_cmd(wt588e_t,addr,100);
    wt588e_t->sum_send = 0xE0 + addr;
    PIN_HIGH(CS_PORT,CS_PIN); 
}


void wt588e_data_change_end(dev_wt588e_t * wt588e_t)
{
    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  
    wt588e_t->delay_ms(5);
    wt588e_t->write_cmd(wt588e_t,0xEF,20);

    PIN_HIGH(CS_PORT,CS_PIN);  
}

uint8_t wt588e_data_change_pack_start(dev_wt588e_t * wt588e_t)
{
    uint16_t sum_temp = 0x00;
    wt588e_t->sum_rec = 0x00;

    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  
    wt588e_t->delay_ms(5);
    wt588e_t->write_cmd(wt588e_t,0xDF,20);    //查询是否准备OK
    wt588e_t->delay_us(20);
    sum_temp = wt588e_t->write_byte(wt588e_t,0x00,20);
    wt588e_t->sum_rec = sum_temp;
    wt588e_t->delay_us(20);
    sum_temp = wt588e_t->write_byte(wt588e_t,0x00,20);
    sum_temp <<= 8;
    wt588e_t->sum_rec += sum_temp;
    PIN_HIGH(CS_PORT,CS_PIN);

    if(wt588e_t->sum_send == wt588e_t->sum_rec)
    {
        return 1;
    }

    return 0;
}


void wt588e_data_change_pack_sned(dev_wt588e_t * wt588e_t,uint8_t* data,uint16_t len)
{
    uint16_t sum_temp = 0x00,i=0x00;
    wt588e_t->sum_send = 0x00;

    PIN_LOW(SCLK_PORT,SCLK_PIN);  
    PIN_LOW(CS_PORT,CS_PIN);  

    for(i = 0x00 ; i < len ; i++)
    {
        wt588e_t->delay_us(20);
        wt588e_t->write_cmd(wt588e_t,data[i],2);
        sum_temp = data[i];
        i++;

        wt588e_t->delay_us(20);
        wt588e_t->write_cmd(wt588e_t,data[i],2);
        sum_temp += (data[i]<<8);

        wt588e_t->sum_send += sum_temp;
    }

    PIN_HIGH(CS_PORT,CS_PIN);
}

#define PACK_LEN 0x0111


uint8_t voice_data[WT588E_DATA_UNIT] = {0x00};

void wt588e_get_512byte(void);

uint8_t wt588e_data_change_all(dev_wt588e_t * wt588e_t )
{
    uint16_t i =0x00;
    wt588e_data_change_all_start(wt588e_t);     //语音数据全部更换握手命令
    wt588e_t->delay_ms(30);
    for(i = 0x00 ; i < PACK_LEN ; i++)
    {
        wt588e_t->delay_ms(16);
        // wt588e_get_512byte();
        if(wt588e_data_change_pack_start(wt588e_t))     //语音数据更换一个包的开始命令
        {
            wt588e_t->delay_ms(1);
            wt588e_data_change_pack_sned(wt588e_t,voice_data,WT588E_DATA_UNIT);
        }
        else
        {
            return 0;
        }
    }
    wt588e_data_change_end(wt588e_t);   //语音数据更换的结束指令
    return 1;
}


uint8_t wt588e_data_change_single(dev_wt588e_t * wt588e_t,uint8_t addr)
{
    uint16_t i =0x00;
    wt588e_data_change_single_start(wt588e_t,addr);
    wt588e_t->delay_ms(30);
    for(i = 0x00 ; i < PACK_LEN ; i++)
    {
        wt588e_t->delay_ms(16);
        // wt588e_get_512byte();
        if(wt588e_data_change_pack_start(wt588e_t))
        {
            wt588e_t->delay_ms(1);
            wt588e_data_change_pack_sned(wt588e_t,voice_data,WT588E_DATA_UNIT);
        }
        else
        {
            return 0;
        }
    }
    wt588e_data_change_end(wt588e_t);
    return 1;
}




void WT588F_Play_Index(u8 index){
//    sleep_ext_trigger();
    extern void reset_standby_time(void);
    reset_standby_time();
    wt588e_set_play_index(&wt588e,index);
}
