
#include "led_flash.h"
#include "main.h"

#include <stdint.h>
#include <stdbool.h>

#define LED_ERROR_PIN GPIO_Pin_13
#define LED_STATE_PIN GPIO_Pin_12


// ==================  用户配置  ==================
#define FLASH_SHORT_COUNT   0   // 快闪次数
#define FLASH_LONG_COUNT    0   // 长闪次数
#define FLASH_SHORT_MS      200 // 快闪周期（亮100ms，灭100ms）
#define FLASH_LONG_MS       600 // 长闪周期（亮500ms，灭500ms）
#define IDLE_WAIT_MS        2000// 循环间隔


extern volatile uint32_t sys_1ms;
// ==================  硬件抽象  ==================
void led_on(void)  {     
    GPIOA_ResetBits(LED_ERROR_PIN);

}
void led_off(void) {     
    GPIOA_SetBits(LED_ERROR_PIN);
}

void led2_on(void)
{
    GPIOA_ResetBits(LED_STATE_PIN);
}

void led2_off(void)
{
    GPIOA_SetBits(LED_STATE_PIN);
}


// ==================  状态机实现  ==================
typedef enum {
    STATE_IDLE,
    STATE_FLASH_ON,
    STATE_FLASH_OFF
} led_state_t;

typedef struct {
    led_state_t state;
    uint32_t    tick_start;
    uint8_t     flash_short_cnt;
    uint8_t     flash_long_cnt;
    uint8_t     flash_short_total;
    uint8_t     flash_long_total;
    uint16_t    flash_duration_ms;
    uint16_t    idle_wait_ms;
    bool        is_short_flash; // 当前是快闪阶段还是长闪阶段
} led_fsm_t;

static led_fsm_t g_led;

void led_io_init(void)
{
  GPIOA_ModeCfg(LED_ERROR_PIN, GPIO_ModeOut_PP_20mA);
  GPIOA_ModeCfg(LED_STATE_PIN, GPIO_ModeOut_PP_20mA);
}

void led_fsm_init(void) {
    led_io_init();
    g_led.state = STATE_IDLE;
    g_led.tick_start = sys_1ms;
    g_led.flash_short_total = FLASH_SHORT_COUNT;
    g_led.flash_long_total  = FLASH_LONG_COUNT;
    g_led.idle_wait_ms = IDLE_WAIT_MS;
    g_led.flash_short_cnt = 0;
    g_led.flash_long_cnt  = 0;
    g_led.is_short_flash = true;
    led_off();
}


void led_set_flash_count(uint8_t short_count, uint8_t long_count) { 
    g_led.flash_short_total = short_count;
    g_led.flash_long_total  = long_count;
}

void led_fsm_poll(void) {
    uint32_t now = sys_1ms;
    uint32_t elapsed = now - g_led.tick_start;
    //--------------------------------------------
    static uint8_t last_errorindex = 0x00;
    uint8_t error_code = get_error();
    
    if(last_errorindex != error_code && g_led.state == STATE_IDLE)
    {
        last_errorindex = error_code;
        // if(error_code == 0x00 || error_code == 0x01)
        if(error_code == 0x00)
        {
            led_set_flash_count(0, 0);
        }
        else
        {
            // led_set_flash_count(0, (error_code-1));
            led_set_flash_count(0, (error_code));
        }
        g_led.state = STATE_IDLE;
        g_led.is_short_flash = true;
    }

    // if(error_code == 0x00 || error_code == 0x01)
    if(error_code == 0x00)
    {
        if(mbfr.run_status_get != TASK_IdleMode)
        {
            led_on();
        }
        else
        {
            led_off();
        }
        return;
    }

    //--------------------------------------------

    switch (g_led.state) {
        case STATE_IDLE:
            if (elapsed >= g_led.idle_wait_ms) {
                g_led.flash_short_cnt = 0;
                g_led.flash_long_cnt  = 0;
                g_led.is_short_flash = g_led.flash_short_total > 0x00 ? true : false;
                g_led.state = STATE_FLASH_ON;
                g_led.tick_start = now;

                if(g_led.is_short_flash != 0)
                {
                    g_led.flash_duration_ms = FLASH_SHORT_MS;
                }
                else
                {
                    g_led.flash_duration_ms = FLASH_LONG_MS;
                }
                led_on();
            }
            break;

        case STATE_FLASH_ON:
            if (elapsed >= g_led.flash_duration_ms) {
                led_off();
                g_led.tick_start = now;
                g_led.state = STATE_FLASH_OFF;
            }
            break;

        case STATE_FLASH_OFF:
            if (elapsed >= g_led.flash_duration_ms) {
                // 判断当前阶段
                if (g_led.is_short_flash) {
                    g_led.flash_short_cnt++;
                    if (g_led.flash_short_cnt < g_led.flash_short_total) {
                        // 继续快闪
                        g_led.state = STATE_FLASH_ON;
                        g_led.tick_start = now;
                        led_on();
                    } else {
                        // 快闪完成，切长闪
                        g_led.is_short_flash = false;
                        g_led.state = STATE_FLASH_ON;
                        g_led.tick_start = now;
                        g_led.flash_duration_ms = FLASH_LONG_MS;
                        led_on();
                    }
                } else {
                    // 长闪阶段
                    g_led.flash_long_cnt++;
                    if (g_led.flash_long_cnt < g_led.flash_long_total) {
                        // 继续长闪
                        g_led.state = STATE_FLASH_ON;
                        g_led.tick_start = now;
                        led_on();
                    } else {
                        // 全部完成，进入 IDLE
                        g_led.state = STATE_IDLE;
                        g_led.tick_start = now;
                    }
                }
            }
            break;
    }
}
