#include "CONFIG.h"
#include "CH59x_common.h"
#include "HAL.h"
#include "gattprofile.h"
#include "multiCentral.h"
#include "multiPeripheral.h"
/*********************************************************************
 * GLOBAL TYPEDEFS
 */
__attribute__((aligned(4))) uint32_t MEM_BUF[BLE_MEMHEAP_SIZE / 4];

#if (defined(BLE_MAC)) && (BLE_MAC == TRUE)
const uint8_t MacAddr[6] = {0x84, 0xC2, 0xE4, 0x03, 0x02, 0x02};
#endif

//__HIGH_CODE
//__attribute__((noinline))
// void Main_Circulation()
//{
//    while(1)
//    {
//        TMOS_SystemProcess();
//    }
//}

int ble_mode_centPeri_init(void) {
#if (defined(DCDC_ENABLE)) && (DCDC_ENABLE == TRUE)
  PWR_DCDCCfg(ENABLE);
#endif
//    SetSysClock(CLK_SOURCE_PLL_60MHz);
#if (defined(HAL_SLEEP)) && (HAL_SLEEP == TRUE)
  GPIOA_ModeCfg(GPIO_Pin_All, GPIO_ModeIN_PU);
  GPIOB_ModeCfg(GPIO_Pin_All, GPIO_ModeIN_PU);
#endif
  PRINT("%s\n", VER_LIB);
  CH59x_BLEInit();
  HAL_Init();
  GAPRole_PeripheralInit();
  // GAPRole_CentralInit();
  Peripheral_Init();
  // Central_Init();
  //    Main_Circulation();
  return 0;
}

/******************************** endfile @ main ******************************/
