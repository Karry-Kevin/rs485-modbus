//#include "ota.h"
//#include "ota_img.h"
//#include "spi_flash.h"
//#include "CONFIG.h"

#include "main.h"
#include "ota.h"
u8 ota_type = OTA_CODE;

int is_img_ota_flag = 0;
int is_flash_erased = 0;


void set_ota_type(u8 type) {
  ota_type = type;
}

// void set_img_ota_flag(u8 is_img) { is_img_ota_flag = is_img; }
void set_flash_erased_flag(u8 is_erased) { is_flash_erased = is_erased; }

int get_ota_type(void) { return ota_type; }
int should_display_render(void) { return ota_type == OTA_IMG && is_flash_erased; }

void on_img_ota_erase(void) { SPI_Flash_Erase_Chip(); }
void on_img_ota_prom(u32 addr, u8* data) {
  //   u8 buff_read[256]; 
  //   u8 res;
  //   do {
  SPI_Flash_Write_Page(data, addr - IMAGE_B_START_ADD, 256);

  //     spi_read_buf(addr, buff_read, 256);
  //     res = tmos_memcmp(data, buff_read, 256);
  //   } while (!res);
}
int on_img_ota_verify(u32 addr, u8* data, u32 len) { return 1; }
