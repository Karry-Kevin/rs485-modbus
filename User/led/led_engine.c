// led_engine.c
#include "led_engine.h"
#include "led_port.h"
#include "string.h"

extern void led_port_on(uint8_t idx);
extern void led_port_off(uint8_t idx);
extern led_profile_t g_led_profiles[];
extern const uint8_t       g_led_num;

typedef enum {
    ST_IDLE = 0,
    ST_SHORT_ON, ST_SHORT_OFF,
    ST_LONG_ON,  ST_LONG_OFF
} led_state_t;

typedef struct {
    led_state_t state;
    uint32_t    tick_start;
    uint8_t     cnt;
} led_run_t;

static led_run_t g_leds[16];

__attribute__((weak)) uint32_t get_tick(void)
{
    extern volatile uint32_t sys_1ms;
    return sys_1ms;
}

void led_engine_init(void)
{
    leds_init();
    for (uint8_t i = 0; i < g_led_num; i++) {
        g_leds[i].state      = ST_IDLE;
        g_leds[i].tick_start = get_tick();
        g_leds[i].cnt        = 0;
        led_port_off(i);
    }
}

void led_engine_set_profile(uint8_t idx, const led_profile_t *p)
{
    memcpy(&g_led_profiles[idx], p, sizeof(led_profile_t));
}

void led_engine_set_count(uint8_t idx, uint16_t short_count,uint16_t long_count)
{
    g_led_profiles[idx].short_cnt = short_count;
    g_led_profiles[idx].long_cnt = long_count;
}

#include "main.h"
static uint8_t last_errorindex = 0x00;
static uint32_t temp_tick = 0x00;
static uint8_t flag = 0x00;

static uint32_t temp_tick2 = 0x00;
static uint8_t flag2 = 0x00;
void led_engine_poll(void)
{
    uint32_t now = get_tick();
    if(mbfr.run_status_get == TASK_IdleMode && mbfr.oilrate > 0x00) //手动泵油--交替闪烁
    {
        if(is_timeout(now, temp_tick, 500)) //每500ms切换一次
        {
            temp_tick = now;
            flag = !flag;
            if(flag)
            {
                led_port_on(LED_ID_RUN);
                led_port_off(LED_ID_ERROR);

            }
            else
            {
                led_port_off(LED_ID_RUN);
                led_port_on(LED_ID_ERROR);
            }
        }
        return ;
    }
    

    for (uint8_t i = 0; i < g_led_num; i++) {
        led_profile_t *p = &g_led_profiles[i];
        led_run_t           *r = &g_leds[i];
        uint32_t elapsed = now - r->tick_start;

        if(i == LED_ID_ERROR)
        {
            uint8_t error_code = get_error();
            
            if(last_errorindex != error_code && r[i].state == ST_IDLE)
            {
                last_errorindex = error_code;
                // if(error_code == 0x00 || error_code == 0x01)
                if(error_code == 0x00)
                {
                    led_engine_set_count(i,0, 0);
                }
                else
                {
                    // led_set_flash_count(0, (error_code-1));
                    led_engine_set_count(i,0, (error_code));
                }
                r[i].state = ST_IDLE;
            }

            if(error_code == 0x00)
            {
                led_port_off(i);
                continue;
            }
        }
        else if(i == LED_ID_RUN)
        {
            if(mbfr.run_status_get > TASK_IdleMode && mbfr.run_status_get <= TASK_Normal_Run)
            {
                led_port_on(i);
                continue ;
            }
            else if(mbfr.run_status_get == TASK_OnlyFanRun || mbfr.run_status_get == TASK_Cleaning)
            {
                led_port_on(i);
                continue ;
            }
            else if(mbfr.run_status_get == 0 && is_auto_control_ex() == 1)  //自动启停模式下的关机 
            {
                led_profile_t led_profile_temp = {   
                    .short_cnt = 1, 
                    .long_cnt = 0,
                    .short_cycle_ms = 1000, 
                    .long_cycle_ms = 0,
                    .idle_ms = 0};
                led_engine_set_profile(i,&led_profile_temp);
                led_engine_set_count(i,1, 0);
            }
            // else if(mbfr.run_status_get == TASK_IdleMode && mbfr.oilrate > 0x00)
            // {


            // }
            else if(get_error() == 0x00)
            {
                if(flag2)       //100：900
                {
                    if(is_timeout(now, temp_tick2, 100))
                    {
                        temp_tick2 = now;
                        flag2 = !flag2;
                        led_port_off(LED_ID_RUN);
                    }
                }
                else
                {
                    if(is_timeout(now, temp_tick2, 900))
                    {
                        temp_tick2 = now;
                        flag2 = !flag2;
                        led_port_on(LED_ID_RUN);
                    }
                }
                continue;
            }
            else
            {
                led_port_off(i);
                continue ;
            }
        }

        switch (r->state) {
        case ST_IDLE:
            if (elapsed >= p->idle_ms) {
                r->cnt = 0;
                r->state = (p->short_cnt ? ST_SHORT_ON : ST_LONG_ON);
                r->tick_start = now;
                led_port_on(i);
            }
            break;

        case ST_SHORT_ON:
            if (elapsed >= p->short_cycle_ms / 2) {
                led_port_off(i);
                r->state = ST_SHORT_OFF;
                r->tick_start = now;
            }
            break;

        case ST_SHORT_OFF:
            if (elapsed >= p->short_cycle_ms / 2) {
                if (++r->cnt < p->short_cnt) {
                    led_port_on(i);
                    r->state = ST_SHORT_ON;
                    r->tick_start = now;
                } else {
                    r->cnt = 0;
                    r->state = (p->long_cnt ? ST_LONG_ON : ST_IDLE);
                    r->tick_start = now;
                    if (r->state == ST_LONG_ON) led_port_on(i);
                }
            }
            break;

        case ST_LONG_ON:
            if (elapsed >= p->long_cycle_ms / 2) {
                led_port_off(i);
                r->state = ST_LONG_OFF;
                r->tick_start = now;
            }
            break;

        case ST_LONG_OFF:
            if (elapsed >= p->long_cycle_ms / 2) {
                if (++r->cnt < p->long_cnt) {
                    led_port_on(i);
                    r->state = ST_LONG_ON;
                    r->tick_start = now;
                } else {
                    r->state = ST_IDLE;
                    r->tick_start = now;
                }
            }
            break;
        }
    }
}
