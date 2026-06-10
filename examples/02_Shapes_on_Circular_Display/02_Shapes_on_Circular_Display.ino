/**
 ****************************************************************************** 
 * @file     Shapes_on_Circular_Display.ino
 * @brief    Draws color blocks and optional shapes on both GC9D01 eyes.
 ****************************************************************************** 
 */

#include "../gc9d01_direct.h"

#define WHITE 0xFFFF

int centerX = 80;
int centerY = 80;
int radius = 80;

static uint16_t randomColor()
{
  return directColor565(random(0, 255), random(0, 255), random(0, 255));
}

void drawSquare()
{
  uint16_t squareColor = randomColor();
  int squareSize = radius * sqrt(2);
  int squareTopLeftX = centerX - squareSize / 2;
  int squareTopLeftY = centerY - squareSize / 2;

  directSelectBothDisplays();
  directFillRect(squareTopLeftX, squareTopLeftY, squareSize, squareSize, squareColor);
  directDeselectDisplays();
}

void drawTriangle()
{
  uint16_t triangleColor = randomColor();
  int triangleHeight = radius * sqrt(3) / 2;
  int triangleSide = 2 * radius * sin(PI / 3);

  directSelectBothDisplays();
  directFillTriangle(centerX, centerY - radius,
                     centerX - triangleSide / 2, centerY + triangleHeight / 2,
                     centerX + triangleSide / 2, centerY + triangleHeight / 2,
                     triangleColor);
  directDeselectDisplays();
}

void drawCircleInCenter()
{
  directSelectBothDisplays();
  directFillCircle(centerX, centerY, 30, randomColor());
  directDeselectDisplays();
}

void drawColorBlocks()
{
  int blockWidth = 40;
  int blockHeight = 40;

  directSelectBothDisplays();
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) {
      directFillRect(col * blockWidth, row * blockHeight,
                     blockWidth + 1, blockHeight + 1, randomColor());
    }
  }
  directDeselectDisplays();
}

void setup()
{
  Serial.begin(115200);
  randomSeed(analogRead(0));
  directBeginDisplays();

  directSelectBothDisplays();
  directFillScreenSelected(WHITE);
  directDeselectDisplays();
}

void loop()
{
  drawColorBlocks();
  delay(2000);

  drawSquare();
  delay(1500);

  drawTriangle();
  delay(1500);

  drawCircleInCenter();
  delay(1500);
}
