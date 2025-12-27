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
