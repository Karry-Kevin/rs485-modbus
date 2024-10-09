u8 get_timing_on_en(void);
u8 get_timing_on_h(void);
u8 get_timing_on_m(void);
u8 get_timing_off_en(void);
u8 get_timing_off_h(void);
u8 get_timing_off_m(void);

void set_timing_on_en(u8 en);
void set_timing_off_en(u8 en);
void set_timing_on_hm(u8 h, u8 m);
void set_timing_off_hm(u8 h, u8 m);

void timing_init(void);
void timing_handle(void);