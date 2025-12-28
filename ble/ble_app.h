#ifndef BLE_APP_H_
#define BLE_APP_H_

typedef struct {
  u8 head;           /* 起始字符 0xA5 */
  u8 len;            /* 不含本字节数据长度 */
  u8 product_id;     /* 产品类型 ID */
  u8 run_status_set; /* 机器运行状态 */
  u8 temp_type;      /* 控温类型 */
  u8 temp_set;       /* 设定温度 */
  u16 altitude;      /* 海拔高度 */
  u8 cnt;            /* 发送次数计数值 */
  u16 check;         /* 校验码 */
} __attribute__((packed)) frame_A5_t;

typedef struct {
  u8 head;       /* 起始字符 0x29 */
  u8 len;        /* 不含本字节数据长度 */
  u8 query_cmd;  /* 查询功能码 */
  u8 reserve;    /* 保留 */
  u32 timestamp; /* 时间戳 */
  u32 password;  /* 登录密码 */
  u8 cnt;        /* 发送次数计数值 */
  u16 check;     /* 校验码 */
} __attribute__((packed)) frame_29_t;

typedef struct {
  u8 head;           /* 起始字符 0x26 */
  u8 len;            /* 不含本字节数据长度 */
  u8 product_id;     /* 产品类型 ID */
  u8 fuel_type;      /* 燃油类型 */
  u8 temp_l;         /* 加热温度下限 */
  u8 temp_h;         /* 加热温度上限 */
  u8 oil_l;          /* 最小泵油量 */
  u8 oil_h;          /* 最大泵油量 */
  u16 fanspd_l;      /* 最小风速 */
  u16 fanspd_h;      /* 最大风速 */
  u8 ignition_power; /* 点火塞功率 */
  u8 hot_mode;       /* 强热模式 */
  u8 auto_control;   /* 自动启停 */
  u8 oil_capacity;   /* 油箱容量选择 */
  u8 oil_flow;       /* 油箱流量选择 */
  u8 cnt;            /* 发送次数计数值 */
  u16 check;         /* 校验码 */
} __attribute__((packed)) frame_26_t;

typedef struct {
  u8 head;   /* 起始字符 0x25 */
  u8 len;    /* 不含本字节数据长度 */
  u8 cnt;    /* 发送次数计数值 */
  u16 check; /* 校验码 */
} __attribute__((packed)) frame_25_t;

typedef struct {
  u8 head;           /* 起始字符 0x5C */
  u8 len;            /* 不含本字节数据长度 */
  u8 product_id;     /* 产品类型 ID */
  u8 fuel_type;      /* 燃油类型 */
  u8 temp_l;         /* 加热温度下限 */
  u8 temp_h;         /* 加热温度上限 */
  u8 oil_l;          /* 最小泵油量 */
  u8 oil_h;          /* 最大泵油量 */
  u16 fanspd_l;      /* 最小风速 */
  u16 fanspd_h;      /* 最大风速 */
  u8 ignition_power; /* 点火塞功率 */
  u8 hot_mode;       /* 强热模式 */
  u8 auto_control;   /* 自动启停 */
  u8 oil_capacity;   /* 油箱容量选择 */
  u8 oil_flow;       /* 油箱容量选择 */
  u32 password;      /* 登录密码 */
  u8 cnt;            /* 发送次数计数值 */
  u16 check;         /* 校验码 */
} __attribute__((packed)) frame_5C_t;
void frame_5C_init(frame_5C_t *f);
typedef struct {
  u8 head;            /* 起始字符 0x5A */
  u8 len;             /* 不含本字节数据长度 */
  u8 product_id;      /* 产品类型 ID */
  u8 state_run;       /* 运行状态 */
  u8 error;           /* 故障码 */
  u16 vol_supply;     /* 供电电压 */
  u16 fanspd;         /* 电机转速 */
  u16 vol_fan;        /* 电机电压 */
  u16 vol_ignition;   /* 点火塞电压 */
  u16 cur_ignition;   /* 点火塞电流 */
  u8 temp_set;        /* 当前设定温度 */
  u8 oilpump_rate;    /* 当前泵油频率 */
  u8 oil_remaining;   /* 剩余油量 */
  i16 temp_shell;     /* 火焰传感器温度 */
  u16 temp_inside;    /* 水暖内腔温度 */
  u16 temp_water;     /* 水温 温度 */
  u16 cur_waterpump;  /* 水泵工作电流 */
  u8 time_remaining;  /* 剩余工作时间 */
  u8 state_waterpump; /* 开关量状态 */
  u32 time_running;   /* 累计运行时间 */
  u16 altitude;       /* 海拔高度 */
  u8 temp_type;       /* 控温类型 */
  u8 temp_env;        /* 环境温度 */
  u8 cnt;             /* 发送次数计数值 */
  u16 check;          /* 校验码 */
} __attribute__((packed)) frame_5A_t;
void frame_5A_init(frame_5A_t *f);
typedef struct {
  u8 head;             /* 起始字符 0x5A */
  u8 len;              /* 不含本字节数据长度 */
  u8 product_id;       /* 产品类型 ID */
  u8 uuid[8];          /* 主板序列号 */
  u8 runtime[4];       /* 累计运行时间 */
  u16 ignition_cnt;    /* 点火次数 */
  u8 temperature_unit; /* 温度单位 1:摄氏度 2:华氏度 */
  u8 altitude_unit;    /* 海拔单位 1:米 2:英尺 */
  u8 language;         /* 语言 */
  u8 reserved[4];      /* 保留 */
  u8 cnt;              /* 发送次数计数值 */
  u16 check;           /* 校验码 */
} __attribute__((packed)) frame_5D_t;
void frame_5D_init(frame_5D_t *f);
typedef struct {
  u8 head;             /* 起始字符 0x5A */
  u8 len;              /* 不含本字节数据长度 */
  u8 product_id;       /* 产品类型 ID */
  u8 temperature_unit; /* 温度单位 1:摄氏度 2:华氏度 */
  u8 altitude_unit;    /* 海拔单位 1:米 2:英尺 */
  u8 language;         /* 语言 */
  u8 sound_switch;     /* 声音开关 0:关闭 1:开启 */
  u8 reserved[4];      /* 保留 */
  u8 cnt;              /* 发送次数计数值 */
  u16 check;           /* 校验码 */
} __attribute__((packed)) frame_28_t;

void ble_frame_process(const u8 *data, size_t len);

#endif /* BLE_APP_H_ */
