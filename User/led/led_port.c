// board_leds.c
#include "led_engine.h"
#include "led_port.h"
#include "main.h"

led_profile_t g_led_profiles[] = {
    [LED_ID_ERROR] = { 0, 0, 0, 1200, 2000 },
    [LED_ID_RUN] = { 1, 0, 400, 0, 0 },
};
const uint8_t g_led_num = sizeof(g_led_profiles) / sizeof(g_led_profiles[0]);

#define LED_ERROR_PIN GPIO_Pin_12
#define LED_STATE_PIN GPIO_Pin_13

void led_port_on(uint8_t idx)
{
    switch (idx) {
    case LED_ID_ERROR:  GPIOA_ResetBits(LED_ERROR_PIN); break;
    case LED_ID_RUN:  GPIOA_ResetBits(LED_STATE_PIN); break;
    }
}

void led_port_off(uint8_t idx)
{
    switch (idx) {
    case LED_ID_ERROR:  GPIOA_SetBits(LED_ERROR_PIN); break;
    case LED_ID_RUN:  GPIOA_SetBits(LED_STATE_PIN); break;
    }
}

void leds_init(void)
{
    GPIOA_ModeCfg(LED_ERROR_PIN, GPIO_ModeOut_PP_20mA);
    GPIOA_ModeCfg(LED_STATE_PIN, GPIO_ModeOut_PP_20mA);
}

