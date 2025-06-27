#ifndef USER_INCLUDE_KEY_H_
#define USER_INCLUDE_KEY_H_

#define MULTIBTN_TICK 100
#define MULTIBTN_DEBOUNCE_TICK 1
#define MULTIBTN_SHORT_TICKS (250 + 200)
#define MULTIBTN_LONG_TICKS (500 + 200)


enum Button_IDs {
  BTN_ENTER,
  BTN_UP,
  BTN_DOWN,
  BTN_POWERON,
};

void key_value_update(void);

void button_app_ticks(void);

void button_handle(void);

#endif /* USER_INCLUDE_KEY_H_ */
