#include "main.h"

typedef struct {
  union {
    u8 data[3];
    struct {
      u8 k1 : 1;
      u8 k2 : 1;
      u8 k3 : 1;
      u8 k4 : 1;
      u8 none : 4;
    };
  };
} tm1721_key_t;
tm1721_key_t key_value;

#define KEY_VALUE_UP key_value.k4       // right high
#define KEY_VALUE_DOWN key_value.k2     // right low
#define KEY_VALUE_ENTER key_value.k3    // right mid
#define KEY_VALUE_POWERON key_value.k1  // left low

void key_value_update(void) {
  // memset(key_value.data, 0, 3);
  tm1721_read_key(key_value.data);
  // PRINT("K:%d,%d,%d\n", key_value.data[0], key_value.data[1],
  //       key_value.data[2]);
  // PRINT("K1:%d,K2:%d,K3:%d,K4:%d\n", key_value.k1, key_value.k2,
  // key_value.k3,
  //       key_value.k4);
}

struct Button btn[4];

u8 read_button_gpio(u8 button_id);

void key_init(void) {
  button_init(&btn[0], read_button_gpio, 1, BTN_UP);
  button_init(&btn[1], read_button_gpio, 1, BTN_DOWN);
  button_init(&btn[2], read_button_gpio, 1, BTN_ENTER);
  button_init(&btn[3], read_button_gpio, 1, BTN_POWERON);
  button_start(&btn[0]);
  button_start(&btn[1]);
  button_start(&btn[2]);
  button_start(&btn[3]);
}

u8 read_button_gpio(u8 button_id) {
  switch (button_id) {
    case BTN_UP:
      return KEY_VALUE_UP;
      break;
    case BTN_DOWN:
      return KEY_VALUE_DOWN;
      break;
    case BTN_ENTER:
      return KEY_VALUE_ENTER;
      break;
    case BTN_POWERON:
      return KEY_VALUE_POWERON;
      break;
    default:
      return 0;
  }
}
void button_app_ticks(void) {
  key_value_update();
  button_ticks(); /* need 5ms */
}

void button_handle(void) {
  static PressEvent last_pevt[4];
  PressEvent pevt;
  for (u8 i = 0; i < 4; i++) {
    pevt = get_button_event(&btn[i]);
    if (pevt == NONE_PRESS || last_pevt[i] == pevt) continue;
    last_pevt[i] = pevt;
    if (pevt == PRESS_REPEAT)
      disp_mq_send((evt_t){I_BTN_INPUT, i, pevt, btn[i].repeat});
    else
      disp_mq_send((evt_t){I_BTN_INPUT, i, pevt});
  }
}