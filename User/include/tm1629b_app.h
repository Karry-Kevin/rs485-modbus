#ifndef USER_INCLUDE_TM1629B_APP_H_
#define USER_INCLUDE_TM1629B_APP_H_

void tm1629b_update(void);
void tm1629b_ram_clear(void);
void tm1629b_clear_point_beween_num(void);
void W_DEFAULT_BG_disp(void);

void W_FAN_disp(void);
void W_FAN_rotate_disp(void);
void W_NUM_disp(void);
void w_num_disp(void);
void w_num_set(u8 i, u8 n);
void w_num_clr(u8 i);
void W_HF_disp(void);
void W_L_disp(void);
void W_oC_disp(void);
void W_OC_disp(void);
void W_V_disp(void);
void W_RPM_disp(void);
void W_PERCENT_disp(void);
void W_M_disp(void);
void W_H_disp(void);
void W_on_disp(void);
void W_of_disp(void);
void W_off_disp(void);



void W_START_LIGHT_disp(void);
void W_ENHANSE_HEATING_MODE_disp(void);
void W_AUTO_SS_disp(void);
void W_VOICE_disp(void);
void W_BLE_PAIR_disp(void);
void W_BLE_disp(void);
void W_MODE_disp(void);
void W_ONLY_FAN_MODE_disp(void);

void W_NAGA_disp(void);
void W_dot_2_disp(void);
void W_dot_2_clear(void);
void W_MOUNTAIN_disp(void);
void W_CLOCK_disp(void);
void W_COLON_disp(void);
void W_TEMP_SHELL_disp(void);

void W_HZ_disp(void);
void W_RPM_disp(void);
void W_V_disp(void);

void W_OILPUMP_disp(void);
void W_OPTION_disp(void);


void W_decorate_bar(void);
void W_decorate_bar_on(void);
void W_decorate_bar_off(void);

void W_standby_disp(void);

#endif /* USER_INCLUDE_TM1721_APP_H_ */
