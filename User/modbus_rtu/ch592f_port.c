#include "mb_port.h"
#include "main.h"
#include "queue.h"

#define EN_PIN   GPIO_Pin_5

/* ---------------- 内部 helper ---------------- */
static void rs485_en(bool tx)
{
    if (tx) GPIOA_SetBits(EN_PIN);
    else    GPIOA_ResetBits(EN_PIN);
}

/* ---------------- 接口实现 ---------------- */
static uint8_t rx_buffer[256];
QUEUE_HandleTypeDef  rx_queue;
void uart0_init(uint32_t baud)
{
    GPIOB_SetBits(bTXD0);
    GPIOB_ModeCfg(bRXD0, GPIO_ModeIN_PU);  // RXD-配置上拉输入
    GPIOB_ModeCfg(bTXD0, GPIO_ModeOut_PP_5mA);
    UART0_DefInit();
    // GPIOPinRemap(ENABLE, RB_PIN_UART0);  // 使能串口0引脚重映射
    UART0_BaudRateCfg(baud);
    UART0_ByteTrigCfg(UART_7BYTE_TRIG);
    UART0_INTCfg(ENABLE, RB_IER_RECV_RDY | RB_IER_LINE_STAT);
    PFIC_EnableIRQ(UART0_IRQn);
}

__INTERRUPT
__HIGH_CODE
void UART0_IRQHandler(void) {
  switch (UART0_GetITFlag()) {
    case UART_II_LINE_STAT:
      UART0_GetLinSTA();  // 处理线路错误
      break;

    case UART_II_RECV_RDY:
    case UART_II_RECV_TOUT:
      // if (is_sending) {
      //   while (R8_UART0_RFC) (void)R8_UART0_RBR;  // 丢弃发送期间的数据
      //   return;
      // }

      // 高效接收数据到环形缓冲区
      while (R8_UART0_RFC) {
        uint8_t data;
        data = R8_UART0_RBR;
        Queue_Push(&rx_queue, data);   
      }
      break;

    default:
      break;
  }
}

void MB_Port_Init(uint32_t baud)
{
    Queue_Init(&rx_queue,rx_buffer,sizeof(rx_buffer));
    uart0_init(baud);
    GPIOA_ModeCfg(EN_PIN, GPIO_ModeOut_PP_20mA);
    Queue_Clear(&rx_queue);

}

uint32_t MB_Port_GetTick_ms(void);
static uint32_t resume_cur_time;
static uint8_t resume_flag = 0x00;
void MB_Port_TxByte(uint8_t ch)
{
    UART0_SendString(&ch,1);
    resume_cur_time = MB_Port_GetTick_ms();
    resume_flag = true;
}

void MB_Port_TxMultiByte(uint8_t* ch,uint16_t len)
{
    UART0_SendString(ch,len);
}


bool MB_Port_RxByte(uint8_t *ch)
{
    if (Queue_Pop(&rx_queue, ch) == QUEUE_OK){
        return true;
    }
    return false;
}

void MB_Port_SetRxMode(void) { rs485_en(0); }
void MB_Port_SetTxMode(void) { rs485_en(1); }



/* ------------- tick & timeout ------------- */
uint32_t MB_Port_GetTick_ms(void) { 
    extern volatile uint32_t sys_1ms;
    return sys_1ms; }

static volatile bool g_rx_timeout_flag = false;

static uint32_t cur_time = 0x00;
static uint32_t delay_time = 0x00;
static uint8_t rx_flag;
void MB_Port_StartRxTimeout(uint32_t timeout_ms)
{
    cur_time = MB_Port_GetTick_ms();
    delay_time = timeout_ms;
    rx_flag = true;
}
bool MB_Port_IsRxTimeout(void)
{
    if((MB_Port_GetTick_ms() - cur_time >= delay_time) && rx_flag)
    {
        g_rx_timeout_flag = true;
        rx_flag = false;
    }

    if (g_rx_timeout_flag){
        g_rx_timeout_flag = false;
        return true;
    }
    return false;
}

void MB_Port_TxComplete(void)
{
    if((MB_Port_GetTick_ms() - resume_cur_time >= RESUME_TIME) && resume_flag)
    {
        MB_Port_SetRxMode();
        resume_flag = false;
    }
    
}
//-----------------------------------
#include "api.h"

int8_t mb_reg_power_onoff(uint16_t val)
{
    if(val != 0x00 && val != 0x01)     
    {
        return false;
    }

    if(val)
    {
        mb_power_on();
    }
    else
    {
        mb_power_off();
    }

    return true;
}

int8_t mb_reg_mode(uint16_t val)
{
    if(val != 0x01 && val != 0x02)     
    {
        return false;
    }

    if(val == 0x01)
    {
        temp_type_set(TEMP_TYPE_AUTO);
    }
    else if(val == 0x02)
    {
        temp_type_set(TEMP_TYPE_MAMUAL);
    }
    flash_save();
    return true;
}

int8_t mb_reg_temp_set(uint16_t val)
{
    if(val < 8 || val >35)
    {
        return false;
    }

    set_temp_set(val);
    flash_save();
    return true;
}

int8_t mb_reg_manual_oil(uint16_t val)
{
    if(val != 0x00 && val != 0x01) 
    {
        return false;
    }

    if(val)
    {
        mb_oilpump_set(1);
    }
    else
    {
        mb_oilpump_set(0);
    }
    return true;
}

int8_t mb_reg_modify_addr(uint16_t val)
{
    if(val < 0x01 || val > 127)
    {
        return false;
    }

    flash.modebus_addr = val;
    flash_save();
    return true;

}


static modbus_reg_t mb_reg_table[] =
{
    {.addr = 0x01,.value = 0x00,.func = mb_reg_power_onoff},
    {.addr = 0x02,.value = 0x00,.func = mb_reg_mode},
    {.addr = 0x03,.value = 0x00,.func = mb_reg_temp_set},
    {.addr = 0x04,.value = 0x00,.func = mb_reg_manual_oil},

    {.addr = 0x08,.value = 0x05,.func = mb_reg_modify_addr},

    {.addr = 0x09,.value = 0x00,.func = NULL},
    {.addr = 0x0A,.value = 0x00,.func = NULL},
    {.addr = 0x0B,.value = 0x00,.func = NULL},
    {.addr = 0x0C,.value = 0x00,.func = NULL},
    {.addr = 0x0D,.value = 0x00,.func = NULL},
    {.addr = 0x0E,.value = 0x00,.func = NULL},
    {.addr = 0x0F,.value = 0x00,.func = NULL},
    {.addr = 0x10,.value = 0x00,.func = NULL},
};

#define MB_REG_TABLE_SIZE (sizeof(mb_reg_table)/sizeof(mb_reg_table[0]))

int16_t get_index(uint16_t addr)
{
    uint16_t i = 0x00;
    for(i = 0x00; i < MB_REG_TABLE_SIZE; i++)
    {
        if(mb_reg_table[i].addr == addr)
        {
            return i;
        }
    }
    return -1;
}


int8_t mb_reg_func(int16_t index,uint16_t val)
{
    if(index < 0x00)
    {
        return -1;
    }

    if(mb_reg_table[index].func == NULL)
    {
        return -2;
    }

    return mb_reg_table[index].func(val);
}

void get_mb_value_by_index(int16_t index,uint16_t* value)
{
    *value = mb_reg_table[index].value;
}

void set_mb_value_by_index(int16_t index,uint16_t value)
{
    mb_reg_table[index].value = value;
}

void set_mb_value_by_index_1byte(int16_t index,uint8_t value)
{
    mb_reg_table[index].value = 0x00;   //清除最高位
    mb_reg_table[index].value |= value;
}
int8_t mb_reg_func_is_null(uint16_t addr)
{
    int16_t index = get_index(addr);
    if(index < 0x00)
    {
        return false;
    }

    if(mb_reg_table[index].func == NULL)
    {
        return true;
    }

    return false;
}
uint8_t get_mb_value(uint16_t addr,uint16_t* value)
{
    if (value == NULL) return false;
    int16_t index = get_index(addr);
    if(index >= 0x00)
    {
        get_mb_value_by_index(index,value);
        return true;
    }
    return false;
}

uint8_t set_mb_value(uint16_t addr,uint16_t value)
{
    int16_t index = get_index(addr);
    if(index >= 0x00)
    {
        set_mb_value_by_index(index,value);
        return true;
    }
    return false;
}

uint8_t set_mb_value_1byte(uint16_t addr,uint8_t value)
{
    int16_t index = get_index(addr);
    if(index >= 0x00)
    {
        set_mb_value_by_index_1byte(index,value);
        return true;
    }
    return false;
}



#include "mb.h"
void set_mb_reg_all(void)
{
    set_mb_value(0x01,(mbfr.run_status_get > TASK_IdleMode && mbfr.run_status_get<TASK_Turn_Off)? 0x01 : 0x00);
    set_mb_value(0x02,flash.temp_type == TEMP_TYPE_AUTO ? 0x01:0x02);
    set_mb_value(0x03,flash.temp_set);
    set_mb_value(0x04,(mbfr.oilrate > 0x00)? 0x01 : 0x00);
    set_mb_value(0x08,flash.modebus_addr);

    set_mb_value(0x09,mbfr.run_status_get);
    set_mb_value(0x0A,get_error());
    set_mb_value(0x0B,mbfr.vol);
    set_mb_value(0x0C,mbfr.temp_shell);
    // set_mb_value_1byte(0x0D,get_temp_env());
    set_mb_value(0x0D,get_temp_env());
    set_mb_value(0x0E,flash.temp_type == TEMP_TYPE_AUTO ? 0x01:0x02);
    set_mb_value(0x0F,flash.temp_set);
    set_mb_value(0x10,mbfr.oilrate);
}


uint8_t modbus_get_addr(void)
{
    return flash.modebus_addr;
}
