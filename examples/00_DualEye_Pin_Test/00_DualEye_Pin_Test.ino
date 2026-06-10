#include "../gc9d01_direct.h"

void setup()
{
  Serial.begin(115200);
  directBeginDisplays();
}

void loop()
{
  directFillScreen(DIRECT_TFT_A_CS, DIRECT_ROT_A, 0xF800);
  directFillScreen(DIRECT_TFT_B_CS, DIRECT_ROT_B, 0x001F);
  delay(1500);

  directFillScreen(DIRECT_TFT_A_CS, DIRECT_ROT_A, 0x07E0);
  directFillScreen(DIRECT_TFT_B_CS, DIRECT_ROT_B, 0xF81F);
  delay(1500);
}
