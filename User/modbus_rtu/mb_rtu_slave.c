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

static void _03_resp_simple(uint16_t addr,uint16_t val)
{
    uint16_t num = 0x01;
    txBuf[0] = modbus_get_addr();
    txBuf[2] = (addr>>8) & 0xFF;                          
    txBuf[3] = addr & 0xFF;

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

#if 0
static int8_t _03_resp(uint16_t addr,uint8_t num)
{
    if((2+num*2) > (254>sizeof(txBuf)?sizeof(txBuf):254))
    {
        return false;
    }
    uint16_t val = 0x00;
    txBuf[0] = modbus_get_addr();
    txBuf[2] = (addr>>8) & 0xFF;                          
    txBuf[3] = addr & 0xFF;

    txBuf[1] = num * 2;  //num * 2
    for (uint16_t i = 0; i < num; ++i)
    {
        if(get_mb_value(addr+i,&val) == false)
        {
            return false;
        }
        txBuf[4 + i * 2]     = val >> 8;
        txBuf[4 + i * 2 + 1] = val & 0xFF;
    }
    uint16_t crc = crc16(txBuf, 4 + num * 2);
    txBuf[4 + num * 2]     = crc & 0xFF;
    txBuf[4 + num * 2 + 1] = crc >> 8;
    SlaveReply(txBuf, 4 + num * 2 + 2);

    return true;
}
#else
static int8_t _03_resp(uint8_t fun,uint16_t addr,uint8_t num)   //标准的modbus
{
    if((num*2) > (254>sizeof(txBuf)?sizeof(txBuf):254))
    {
        return false;
    }
    uint16_t val = 0x00;
    txBuf[0] = modbus_get_addr();
    txBuf[1] = fun;  
    txBuf[2] = num * 2;  
    for (uint16_t i = 0; i < num; ++i)
    {
        if(get_mb_value(addr+i,&val) == false)
        {
            return false;
        }
        txBuf[3 + i * 2]     = val >> 8;
        txBuf[3 + i * 2 + 1] = val & 0xFF;
    }
    uint16_t crc = crc16(txBuf, 3 + num * 2);
    txBuf[3 + num * 2]     = crc & 0xFF;
    txBuf[3 + num * 2 + 1] = crc >> 8;
    SlaveReply(txBuf, 3 + num * 2 + 2);

    return true;
}
#endif

static int8_t _06_resp_simple(uint8_t fun,uint16_t addr,uint16_t val)
{
    txBuf[0] = modbus_get_addr();
    txBuf[1] = fun;
    txBuf[2] = (addr>>8) & 0xFF;                          
    txBuf[3] = addr & 0xFF;
    txBuf[4] = (val>>8) & 0xFF;                          
    txBuf[5] = val & 0xFF;
    uint16_t crc = crc16(txBuf, 6);
    txBuf[6] = crc & 0xFF;
    txBuf[7] = crc >> 8;
    SlaveReply(txBuf, 8);
}


enum
{
    MB_ERROR_NONE = 0x00,
    MB_ERROR_ILLEGAL_FUNCTION = 0x01,
    MB_ERROR_ILLEGAL_DATA_ADDRESS = 0x02,
    MB_ERROR_ILLEGAL_DATA_VALUE = 0x03,
    MB_ERROR_SLAVE_DEVICE_FAILURE = 0x04,
    MB_ERROR_ACKNOWLEDGE = 0x05,
};
static void error_resp(uint8_t func,uint8_t err_code)
{
    func |= 0x80;
    txBuf[0] = modbus_get_addr();
    txBuf[1] = func;                          
    txBuf[2] = err_code;                          
    uint16_t crc = crc16(txBuf, 3);
    txBuf[3] = crc & 0xFF;
    txBuf[4] = crc >> 8;
    SlaveReply(txBuf, 3+2);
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

    if(rxBuf[0] != modbus_get_addr())
    {
        return ;
    }

    memset(txBuf,0x00,sizeof(txBuf));
    uint8_t  fn   = rxBuf[1];
    uint16_t addr = (rxBuf[2] << 8) | rxBuf[3];
    uint16_t reg_num  = (rxBuf[4] << 8) | rxBuf[5];

#if 0   //黄总协议上的
    if(fn == 0x03)
    {
        uint16_t val;
        int8_t flag;

        flag = get_mb_value(addr,&val);
        if(flag != true)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return;
        }

        _03_resp_simple(addr,val);
    }
    else if(fn == 0x06)
    {
        uint16_t val;
        int8_t flag;
        int16_t index = get_index(addr);

        if(index < 0x00)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return;
        }

        // if(index >= 0x09)   //协议特殊点
        // {
        //     error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
        //     return;
        // }

        val = rxBuf[4] << 8 | rxBuf[5];
        flag = mb_reg_func(index,val);

        if(flag == -2)  //表中非写的命令--读的命令
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return;
        }

        // if(addr == 0x08 && flag != true)    //这个是否要保留
        // {
        //     _03_resp_simple(addr,0x04);
        // }
        // else 
        if(flag == false)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_VALUE); 
            return;          
        }
        // else
        // {
        //     _06_resp_simple(fn,addr,val);
        //     return;
        // }
    }
    else if(fn == 23)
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
            uint16_t crc = crc16(txBuf, 4 + num * 2);
            txBuf[4 + num * 2]     = crc & 0xFF;
            txBuf[4 + num * 2 + 1] = crc >> 8;
            SlaveReply(txBuf, 4 + num * 2 + 2);
        }
        else
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return ;
        }

    }
#else   //标准的modbus
    if(fn == 0x03)
    {
        if(reg_num < 0x01 || reg_num > 125)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_VALUE);           
            return;
        }

        if(_03_resp(fn,addr,reg_num) == false)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return;
        }
    }
    else if(fn == 0x06)
    {
        uint16_t val;
        int8_t flag;
        int16_t index = get_index(addr);

        if(index < 0x00)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return;
        }

        val = rxBuf[4] << 8 | rxBuf[5];
        flag = mb_reg_func(index,val);

        if(flag == -2)  //表中非写的命令--读的命令
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_ADDRESS);           
            return;
        }

        if(flag == false)
        {
            error_resp(fn,MB_ERROR_ILLEGAL_DATA_VALUE); 
            return;          
        }
        else
        {
            // _06_resp_simple(fn,addr,val);
            SlaveReply(rxBuf, 8);   //整帧回显
            return;
        }
    }
#endif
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
