#ifndef __MB_PORT_H
#define __MB_PORT_H

#include <stdint.h>
#include <stdbool.h>

#define RESUME_TIME 20
/* -------------- 实现的函数 -------------- */
void MB_Port_Init(uint32_t baud);      // 初始化 UART+GPIO+Timer
void MB_Port_TxByte(uint8_t ch);       // 发送 1 字节（阻塞即可）
bool MB_Port_RxByte(uint8_t *ch);      // 非阻塞取 1 字节，无数据返回 false
void MB_Port_SetRxMode(void);          // 485 接收态（EN=0）
void MB_Port_SetTxMode(void);          // 485 发送态（EN=1）
void MB_Port_TxComplete(void);         // 等待发完最后一位，再释放总线
uint32_t MB_Port_GetTick_ms(void);     // 系统 tick（1 ms 分辨率）
void MB_Port_StartRxTimeout(uint32_t timeout_ms); // 启动接收窗口超时
bool MB_Port_IsRxTimeout(void);        // 查询超时事件（查询后自动清）


//----------------------------------------------------------
typedef struct {
    uint16_t addr;
    uint16_t value;
    int8_t (*func)(uint16_t val);
}modbus_reg_t;

typedef struct {
    uint16_t addr;
    void (*func)(void);
}modbus_w_reg_t;


int16_t get_index(uint16_t addr);
int8_t mb_reg_func(int16_t index,uint16_t val);
void get_mb_value_by_index(int16_t index,uint16_t* value);
void set_mb_value_by_index(int16_t index,uint16_t value);
uint8_t get_mb_value(uint16_t addr,uint16_t* value);
uint8_t set_mb_value(uint16_t addr,uint16_t value);
void set_mb_reg_all(void);
uint8_t modbus_get_addr(void);
int8_t mb_reg_func_is_null(uint16_t addr);
//-----------------------------------------------------------


#endif