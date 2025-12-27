#include "mb_rtu_slave.h"
#include "mb_port.h"
#include "string.h"

/* 私有缓冲 */
static uint8_t rxBuf[128];
static uint8_t txBuf[128];
static uint16_t rxLen = 0;

/* CRC16 */
static uint16_t crc16(uint8_t *p, uint16_t len)
{
    uint16_t crc = 0xFFFF;
    while (len--)
    {
        crc ^= *p++;
        for (uint8_t i = 0; i < 8; i++)
        {
            if (crc & 0x0001)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc >>= 1;
        }
    }
    return crc;
}

/* 构造应答并立即发送 */
static void SlaveReply(uint8_t *p, uint16_t len)
{
    MB_Port_SetTxMode();                // 485 发送态
    for (uint16_t i = 0; i < len; ++i) MB_Port_TxByte(p[i]);
    // MB_Port_TxComplete();               // 等待 TC
    // MB_Port_SetRxMode();                // 回接收态
}

/* 解析请求 */
static void MB_Slave_Parse(void)
{
    if (rxLen < 8) return;                           // 至少地址+功能+CRC
    // uint16_t crc = crc16(rxBuf, rxLen - 2);

    // if (((crc & 0xFF) != rxBuf[rxLen - 2]) || ((crc >> 8) != rxBuf[rxLen - 1]))
    //     return;                                      // CRC 错直接丢弃
    uint8_t crc_flag = 0x00;
    for( ; rxLen >= 8;)
    {
        uint16_t crc = crc16(rxBuf, 8-2);
        if (((crc & 0xFF) == rxBuf[8-2]) && ((crc >> 8) == rxBuf[8-1]))
        {
            crc_flag = 0x01;
            break;                                      
        }
        rxLen --;
        memcpy(rxBuf,rxBuf+1,rxLen);
    }
    
    if(crc_flag == 0x00)
    {
        return;
    }

    memset(txBuf,0x00,sizeof(txBuf));
    uint8_t addr_code = rxBuf[0];
    uint8_t  fn   = rxBuf[1];
    uint16_t addr = (rxBuf[2] << 8) | rxBuf[3];
    // uint16_t num  = (rxBuf[4] << 8) | rxBuf[5];

#if 0   //包含功能码
    if(fn == 0x03&& addr <= REG_MAX)
    {
        uint16_t num = 0x01;
        txBuf[0] = addr_code;
        txBuf[1] = fn;
        txBuf[3] = rxBuf[2];                          
        txBuf[4] = rxBuf[3]; 

        if(addr == 0x9D)
        {
            num = 0x05;
            txBuf[2] = 2+ num * 2;
            for (uint16_t i = 0; i < num; ++i)
            {
                txBuf[5 + i * 2]     = holdingReg[0x09 + i] >> 8;
                txBuf[5 + i * 2 + 1] = holdingReg[0x09 + i] & 0xFF;
            }

        }
        else
        {
            num = 0x01;
            txBuf[2] = 2+ num * 2;
            txBuf[5 + (num-1) * 2]     = holdingReg[addr] >> 8;
            txBuf[5 + (num-1) * 2 + 1] = holdingReg[addr] & 0xFF;
        }
        uint16_t crc = crc16(txBuf, 5 + num * 2);
        txBuf[5 + num * 2]     = crc & 0xFF;
        txBuf[5 + num * 2 + 1] = crc >> 8;
        SlaveReply(txBuf, 5 + num * 2 + 2);
        
    }
#else   //功能码被长度替代
    if(fn == 0x03)
    {
        uint16_t val;
        uint8_t flag;

        flag = get_mb_value(addr,&val);
        if(flag == false)
        {
            //返回错误帧
            return;
        }

        uint16_t num = 0x01;
        txBuf[0] = modbus_get_addr();
        txBuf[2] = rxBuf[2];                          
        txBuf[3] = rxBuf[3];

        num = 0x01;
        txBuf[1] = 2+ num * 2;
        // get_mb_value(addr,&val);
        txBuf[4 + (num-1) * 2]     = val >> 8;
        txBuf[4 + (num-1) * 2 + 1] = val & 0xFF;  
        uint16_t crc = crc16(txBuf, 4 + num * 2);
        txBuf[4 + num * 2]     = crc & 0xFF;
        txBuf[4 + num * 2 + 1] = crc >> 8;
        SlaveReply(txBuf, 4 + num * 2 + 2);
    }
    else if(fn == 0x06)
    {
        uint16_t val;
        uint8_t flag;
        if(addr >= 0x01 && addr <= 0x04 || addr == 0x08)    //判断地址是否有效
        {

        }
        else
        {
            //返回错误帧
            return;
        }
        
        val = rxBuf[4] << 8 | rxBuf[5];
        int16_t index = get_index(addr);
        flag = mb_reg_func(index,val);

        if(addr == 0x08 && flag == false)
        {
            uint16_t num = 0x01;
            txBuf[0] = modbus_get_addr();
            txBuf[2] = rxBuf[2];                          
            txBuf[3] = rxBuf[3];
            txBuf[1] = 2+ num * 2;
            val = 0x04;
            txBuf[4 + (num-1) * 2]     = val >> 8;
            txBuf[4 + (num-1) * 2 + 1] = val & 0xFF; 
            uint16_t crc = crc16(txBuf, 4 + num * 2);
            txBuf[4 + num * 2]     = crc & 0xFF;
            txBuf[4 + num * 2 + 1] = crc >> 8;
            SlaveReply(txBuf, 4 + num * 2 + 2);
        }
    }
    else if(fn == 0x23)
    {
        uint16_t val;
        uint8_t flag;
        uint16_t num = 0x01;
        txBuf[0] = modbus_get_addr();
        txBuf[2] = rxBuf[2];                          
        txBuf[3] = rxBuf[3];

        if(addr == 0x9D)
        {
            num = 0x05;
            txBuf[1] = 2+ num * 2;
            for (uint16_t i = 0; i < num; ++i)
            {
                get_mb_value(0x09+i,&val);
                txBuf[4 + i * 2]     = val >> 8;
                txBuf[4 + i * 2 + 1] = val & 0xFF;
            }
        }
        else
        {
            //错误功能码

        }
        uint16_t crc = crc16(txBuf, 4 + num * 2);
        txBuf[4 + num * 2]     = crc & 0xFF;
        txBuf[4 + num * 2 + 1] = crc >> 8;
        SlaveReply(txBuf, 4 + num * 2 + 2);
    }
#endif

    // /* 03 读保持寄存器 */
    // if (fn == 0x03 && addr + num <= REG_MAX && num >= 1 && num <= 125)
    // {
    //     txBuf[0] = addr_code;
    //     txBuf[1] = fn;
    //     txBuf[2] = 2+ num * 2;
    //     txBuf[3] = rxBuf[2];                          
    //     txBuf[4] = rxBuf[3];                          
    //     for (uint16_t i = 0; i < num; ++i)
    //     {
    //         txBuf[5 + i * 2]     = holdingReg[addr + i] >> 8;
    //         txBuf[5 + i * 2 + 1] = holdingReg[addr + i] & 0xFF;
    //     }
    //     uint16_t crc = crc16(txBuf, 5 + num * 2);
    //     txBuf[5 + num * 2]     = crc & 0xFF;
    //     txBuf[5 + num * 2 + 1] = crc >> 8;
    //     SlaveReply(txBuf, 3 + num * 2 + 2);
    // }
    // /* 06 写单寄存器 */
    // else if (fn == 0x06 && addr < REG_MAX)
    // {
    //     uint16_t val = (rxBuf[4] << 8) | rxBuf[5];
    //     holdingReg[addr] = val;                      // 立即写入
    //     /* 原帧回传 */
    //     rxBuf[rxLen - 2] = crc & 0xFF;               // 重填 CRC
    //     rxBuf[rxLen - 1] = crc >> 8;
    //     SlaveReply(rxBuf, rxLen);
    // }
    /* 其余功能码继续扩展 ... */
}

/* 接收状态机 */
static void MB_Slave_RxFSM(void)
{
    uint8_t ch;

    MB_Port_TxComplete();

    set_mb_reg_all();
    while (MB_Port_RxByte(&ch))                    // 非阻塞取字节
    {
        if (rxLen < sizeof(rxBuf)) rxBuf[rxLen++] = ch;
        MB_Port_StartRxTimeout(4);                 // 重载 t3.5（单位 ms)
    }
    if (MB_Port_IsRxTimeout())                     // t3.5 到
    {
        MB_Slave_Parse();
        rxLen = 0;                                 // 准备下一帧
    }

}

/* -------------- 对外接口 -------------- */
void MB_Slave_Init(uint32_t baud)
{
    MB_Port_Init(baud);          // 初始化 UART/GPIO/定时器
    MB_Port_SetRxMode();         // 默认接收态
    rxLen = 0;
}

void MB_Slave_Poll(void)
{
    MB_Slave_RxFSM();            // 非阻塞收 + 解析 + 应答
}
