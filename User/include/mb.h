#ifndef __MB_H__
#define __MB_H__
void uart_init(void);
void mb_handle(void);
void mb_send_immediately(void);
void mb_turn_in_handle(void);
// void _mb_handle(void);

typedef struct {
  u8 head;            /* 起始字符 0x76 */
  u8 len;             /* 不含本字节数据长度 */
  u8 run_status_get;  /* 机器运行状态 */
  u8 error;           /* 故障码 */
  u16 vol;            /* 实时电压 */
  u16 fanspd;         /* 实时风速 */
  u16 fanvol;         /* 实时风扇电压 */
  u16 temp_shell;     /* 实时壳体温度 */
  u16 ignition_power; /* 实时点火塞功率 */
  u16 ignition_curr;  /* 实时点火塞电流 */
  u8 oilrate;         /* 实时油泵速率 */
  u8 reserve1[3];     /* 保留 */
  u8 oilpercent;      /* 实时油量百分比 */
  u8 reserve2;        /* 保留 */
  u16 check;          /* 校验码 */
} __attribute__((packed)) mb_wind_recv_frame_t;

extern mb_wind_recv_frame_t mbfr;

typedef struct {
  u8 uuid[8];
  u8 runtime[4];
  u16 ignition_cnt;
//   u8 reserved[4];
}MbInfo;

extern MbInfo mb_info;

void comp_auto_control_impl(void);

u8 is_auto_control_ex();

void auto_control_ex_on(u8 force);

void auto_control_ex_off();

#endif
