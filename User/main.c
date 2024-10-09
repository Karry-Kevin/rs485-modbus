#include "main.h"

#if 1
#include "OTA.h"
#include "OTAprofile.h"

/* 记录当前的Image */
unsigned char CurrImageFlag = 0xff;
/* 用于APP判断文件有效性 */
const uint32_t Address = 0xFFFFFFFF;

__attribute__((aligned(4))) uint32_t Image_Flag __attribute__((section(".ImageFlag"))) = (uint32_t)&Address;

/* 注意：关于程序升级后flash的操作必须先执行，不开启任何中断，防止操作中断和失败 */
/*********************************************************************
 * @fn      ReadImageFlag
 *
 * @brief   读取当前的程序的Image标志，DataFlash如果为空，就默认是ImageA
 *
 * @return  none
 */
void ReadImageFlag(void)
{
    OTADataFlashInfo_t p_image_flash;

    EEPROM_READ(OTA_DATAFLASH_ADD, &p_image_flash, 4);
    CurrImageFlag = p_image_flash.ImageFlag;

    /* 程序第一次执行，或者没有更新过，以后更新后在擦除DataFlash */
    if((CurrImageFlag != IMAGE_A_FLAG) && (CurrImageFlag != IMAGE_B_FLAG))
    {
        CurrImageFlag = IMAGE_A_FLAG;
    }
}
#endif


void Main_Circulation();

int main() {
  SetSysClock(CLK_SOURCE_PLL_60MHz);
#ifdef DEBUG
  // GPIOA_SetBits(bTXD1);
  // GPIOA_ModeCfg(bTXD1, GPIO_ModeOut_PP_5mA);
  // UART1_DefInit();
  // GPIOA_ModeCfg(GPIO_Pin_10, GPIO_ModeOut_PP_5mA);
  // GPIOA_SetBits(GPIO_Pin_10);
#endif
  // ble_init();
  // tm1721_init();
  // disp_init();
  app_init();    
  Main_Circulation();
}

__HIGH_CODE
__attribute__((noinline)) void Main_Circulation() {
  while (1) {
    TMOS_SystemProcess();
    // disp_mq_handle();
    // tm1721_update();
  }
}
