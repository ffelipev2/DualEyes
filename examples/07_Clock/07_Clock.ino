#include <lvgl.h>
#include "ui.h"
#include "Arduino.h"
#include "../gc9d01_direct.h"

static const uint16_t screenWidth  = 160;
static const uint16_t screenHeight = 160;

static lv_disp_draw_buf_t draw_buf;
// Use full buffer to prevent ghosting artifacts with rotated images
static lv_color_t buf[screenWidth * screenHeight];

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

  lv_disp_draw_buf_init(&draw_buf, buf, NULL, screenWidth * screenHeight);

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = screenWidth;
  disp_drv.ver_res = screenHeight;
  disp_drv.flush_cb = lv_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  disp_drv.full_refresh = 1;  // Force full screen refresh to prevent ghosting
  disp_drv.direct_mode = 0;   // Disable direct mode for safer drawing
  lv_disp_drv_register(&disp_drv);

  ui_init();
  Serial.println("Setup done");
}

void loop()
{
  lv_timer_handler();
  
  // Force screen invalidation every few frames to prevent ghosting
  static uint32_t counter = 0;
  counter++;
  if (counter % 2 == 0) {  // Invalidate every 2 frames
    lv_obj_invalidate(lv_scr_act());
  }
  
  delay(5);
}
