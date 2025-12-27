#include "mb_rtu_slave.h"
#include "mb_port.h"

/* 寄存器镜像（用户可直接读写） */
uint16_t holdingReg[REG_MAX] = {0};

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
    if (rxLen < 4) return;                           // 至少地址+功能+CRC
    uint16_t crc = crc16(rxBuf, rxLen - 2);
    if (((crc & 0xFF) != rxBuf[rxLen - 2]) || ((crc >> 8) != rxBuf[rxLen - 1]))
        return;                                      // CRC 错直接丢弃

    // SlaveReply(rxBuf, rxLen);
    uint8_t addr_code = rxBuf[0];
    uint8_t  fn   = rxBuf[1];
    uint16_t addr = (rxBuf[2] << 8) | rxBuf[3];
    // uint16_t num  = (rxBuf[4] << 8) | rxBuf[5];
    uint16_t num = 0x01;
    /* 03 读保持寄存器 */
    if (fn == 0x03 && addr + num <= REG_MAX && num >= 1 && num <= 125)
    {
        txBuf[0] = addr_code;
        txBuf[1] = 0x03;
        txBuf[2] = num * 2;                          // 字节数
        for (uint16_t i = 0; i < num; ++i)
        {
            txBuf[3 + i * 2]     = holdingReg[addr + i] >> 8;
            txBuf[3 + i * 2 + 1] = holdingReg[addr + i] & 0xFF;
        }
        uint16_t crc = crc16(txBuf, 3 + num * 2);
        txBuf[3 + num * 2]     = crc & 0xFF;
        txBuf[3 + num * 2 + 1] = crc >> 8;
        SlaveReply(txBuf, 3 + num * 2 + 2);
    }
    /* 06 写单寄存器 */
    else if (fn == 0x06 && addr < REG_MAX)
    {
        uint16_t val = (rxBuf[4] << 8) | rxBuf[5];
        holdingReg[addr] = val;                      // 立即写入
        /* 原帧回传 */
        rxBuf[rxLen - 2] = crc & 0xFF;               // 重填 CRC
        rxBuf[rxLen - 1] = crc >> 8;
        SlaveReply(rxBuf, rxLen);
    }
    /* 其余功能码继续扩展 ... */
}

/* 接收状态机 */
static void MB_Slave_RxFSM(void)
{
    uint8_t ch;

    MB_Port_TxComplete();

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