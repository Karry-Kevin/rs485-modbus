#include "main.h"

enum {
  OTA_CODE = 1,
  OTA_IMG,
  OTA_VOICE,
};

int get_ota_type(void);
void set_ota_type(u8 type);
// void set_img_ota_flag(u8 is_img);
void set_flash_erased_flag(u8 is_flash_erased);
// int is_img_ota_now(void);
int should_display_render(void);

void on_img_ota_erase(void);
void on_img_ota_prom(u32 addr, u8* data);
int on_img_ota_verify(u32 addr, u8* data, u32 len);
