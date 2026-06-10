/**
 ****************************************************************************** 
 * @file     Text_and_Number_Display.ino
 * @brief    Shows text and a cycling two-digit number on both GC9D01 eyes.
 ****************************************************************************** 
 */

#include "../gc9d01_direct.h"

#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define WHITE   0xFFFF
#define CYAN_BG 0x04FF

int number = 0;

static void drawNumberScreen()
{
  char displayNumber[3];
  snprintf(displayNumber, sizeof(displayNumber), "%02d", number);

  directSelectBothDisplays();
  directFillScreenSelected(CYAN_BG);
  directDrawString("Hello", 52, 22, WHITE, CYAN_BG, 2);
  directDrawString("Waveshare", 26, 44, WHITE, CYAN_BG, 2);
  directDrawString(displayNumber, 38, 88, WHITE, CYAN_BG, 7);
  directDeselectDisplays();
}

void setup()
{
  Serial.begin(115200);
  directBeginDisplays();

  directSelectBothDisplays();
  directFillScreenSelected(BLUE);
  directDeselectDisplays();
  delay(500);

  directSelectBothDisplays();
  directFillScreenSelected(RED);
  directDeselectDisplays();
  delay(500);

  directSelectBothDisplays();
  directFillScreenSelected(GREEN);
  directDeselectDisplays();
  delay(500);
}

void loop()
{
  drawNumberScreen();

  number++;
  if (number > 99) number = 0;

  delay(1000);
}
