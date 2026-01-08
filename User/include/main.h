#ifndef USER_INCLUDE_MAIN_H_
#define USER_INCLUDE_MAIN_H_

#include "mydef.h"
#include "CONFIG.h"
#include "Component.h"
#include "CH59x_common.h"
#include "ble.h"
#include "tm1629b_drv.h"
#include "tm1629b_app.h"
// #include "tm1721_drv.h"
// #include "tm1721_app.h"
#include "disp.h"
#include "util.h"
#include "task.h"
#include "Flash_Eeprom.h"
#include "HP_03N_DRV.h"
#include "WT588Fxx.h"
#include "mb.h"
#include "multi_button.h"
#include "key.h"
#include "rf.h"
#include "timing.h"
#include "ble_app.h"
// #include "Mcro_Define.h"
#include "CRC_16_Check.h"
#include "I_WDG.h"
#include "e3mu_app.h"
#include "ISP592.h"
#include "eeprom_emulation.h"
#include "eeprom_emulation_port.h"
#include "Timer_2_Interrupt.h"
#include "api.h"
// #include "tm1650_cfg.h"
// #include "tm1650_drv.h"
// #include "tm1721_app.h"


#include "ec11_drv.h"
#include "drv_adc.h"
#include "drv_wt588e.h"
#include "ota_img.h"

#include "drv_wt588e.h"


static inline int is_timeout(uint32_t now, uint32_t last, uint32_t dt)
{
    return (uint32_t)(now - last) >= dt;
}

#endif /* USER_INCLUDE_MAIN_H_ */
