#include <lvgl.h>
#include "Arduino.h"
#include "../gc9d01_direct.h"

static const uint16_t screenWidth  = 160;
static const uint16_t screenHeight = 160;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[screenWidth * screenHeight / 10];

#if LV_USE_LOG != 0
void my_print(const char *buf)
{
  Serial.printf(buf);
  Serial.flush();
}
#endif

static void lv_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;

  directSelectBothDisplays();
  directSetAddrWindow(area->x1, area->y1, area->x2, area->y2);
  directPushPixels((uint16_t *)color_p, w * h);
  directDeselectDisplays();

  lv_disp_flush_ready(disp);
}

void setup()
{
  Serial.begin(115200);
  directBeginDisplays();

  directSelectBothDisplays();
  directFillScreenSelected(0x0000);
  directDeselectDisplays();

  lv_init();

#if LV_USE_LOG != 0
  lv_log_register_print_cb(my_print);
#endif

  lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * screenHeight / 10);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = screenWidth;
  disp_drv.ver_res = screenHeight;
  disp_drv.flush_cb = lv_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  LV_IMG_DECLARE(img_A3);
  lv_obj_t *logo_img = lv_img_create(lv_scr_act());
  lv_img_set_src(logo_img, &img_A3);
  lv_obj_center(logo_img);
  lv_obj_align(logo_img, LV_ALIGN_LEFT_MID, 0, 0);
}

void loop()
{
  lv_timer_handler();
  delay(5);
}
