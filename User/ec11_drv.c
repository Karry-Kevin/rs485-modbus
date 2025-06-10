#include <stdint.h>
#include "main.h"

#define PIN_A ((GPIOB_ReadPortPin(GPIO_Pin_7)) ? 1 : 0)
#define PIN_B ((GPIOB_ReadPortPin(GPIO_Pin_4)) ? 1 : 0)
#define DEBOUNCE_THRESHOLD 3
#define COUNT_THRESHOLD 5  // 触发阈值（连续有效事件数）

u16 CW_CNT = 0, CCW_CNT = 0;
u8 PIN_A_O = 0, PIN_B_O = 0;
// 初始化函数
void EC11_Init(void) {
  GPIOB_ModeCfg(GPIO_Pin_7, GPIO_ModeIN_PU);
  GPIOB_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_PU);
}

void EC11_Update(void) {
  EC11_Init();
  static uint8_t debounce_counter = 0;
  static uint8_t last_raw_A;         // = PIN_A;
  static uint8_t last_raw_B;         // = PIN_B;
  static int8_t step_counter = 0;    // 步进计数器（带方向）
  static uint8_t speed_counter = 0;  // 加速计数器

  // 去抖动检查
  if (last_raw_A != PIN_A || last_raw_B != PIN_B) {
    debounce_counter = 0;
    last_raw_A = PIN_A;
    last_raw_B = PIN_B;
    return;
  } else if (debounce_counter < DEBOUNCE_THRESHOLD) {
    debounce_counter++;
    return;
  }

  // 确认状态稳定后处理
  if (PIN_A != PIN_A_O) {
    int8_t direction = 0;
    // 判断方向（同之前逻辑）
    if (PIN_A == 1) {  // 上升沿
      direction = (PIN_B == 0) ? 1 : -1;
    } else {  // 下降沿
      direction = (PIN_B == 1) ? 1 : -1;
    }

    // 方向变化时重置计数器
    if (step_counter != 0 && (direction != (step_counter > 0 ? 1 : -1))) {
      step_counter = 0;
      speed_counter = 0;
    }

    // 更新步进计数
    step_counter += direction;
    speed_counter++;

    // 达到触发条件时输出
    if (speed_counter >= COUNT_THRESHOLD) {
      int8_t steps = step_counter / COUNT_THRESHOLD;  // 计算加速步数
      if (direction == 1) {
        disp_mq_send((evt_t){I_BTN_INPUT, BTN_DOWN, PRESS_DOWN});  // 反转
      } else if(direction == -1) {
        disp_mq_send((evt_t){I_BTN_INPUT, BTN_UP, PRESS_DOWN});  // 正转
      }
      step_counter %= COUNT_THRESHOLD;  // 保留余数
      speed_counter = 0;
    }

    // sendEvt(Page, (evt_t){I_BTN_INPUT, ENC_CCW, PRESS_DOWN});  // 反转
    // sendEvt(Page, (evt_t){I_BTN_INPUT, ENC_CW, PRESS_DOWN});  // 正转

    // 更新状态
    PIN_A_O = PIN_A;
    PIN_B_O = PIN_B;
  }
  debounce_counter = 0;  // 重置去抖动计数器
}