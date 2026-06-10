#include "../gc9d01_direct.h"
#include "EYEA.h"

#define BLACK     0x0000
#define BLUE      0x001F
#define RED       0xF800
#define GREEN     0x07E0
#define CYAN      0x07FF
#define MAGENTA   0xF81F
#define YELLOW    0xFFE0
#define WHITE     0xFFFF
#define ORANGE    0xFBE0
#define GREY      0x84B5
#define BORDEAUX  0xA000
#define DINOGREEN 0x2C86

int frameTime = 70;

extern void user_setup(void);
extern void user_loop(void);

#define SCREEN_X_START 0
#define SCREEN_X_END   SCREEN_WIDTH
#define SCREEN_Y_START 0
#define SCREEN_Y_END   SCREEN_HEIGHT

#define NOBLINK 0
#define ENBLINK 1
#define DEBLINK 2

#define BUFFER_SIZE 1024

#ifdef USE_DMA
  #define BUFFERS 2
#else
  #define BUFFERS 1
#endif

uint16_t pbuffer[BUFFERS][BUFFER_SIZE];

typedef struct {
  int8_t  select;
  int8_t  wink;
  uint8_t rotation;
  int16_t xposition;
} eyeInfo_t;

#include "config.h"

typedef struct {
  uint8_t  state;
  uint32_t duration;
  uint32_t startTime;
} eyeBlink;

struct {
  int16_t   tft_cs;
  eyeBlink  blink;
  int16_t   xposition;
} eye[NUM_EYES];

bool dmaBuf = 0;
uint32_t startTime;

static const uint16_t *const eyeAFrames[] = {
  gImage_A1, gImage_A2, gImage_A3, gImage_A4,
  gImage_A5, gImage_A6, gImage_A7, gImage_A8,
  gImage_A9, gImage_A10, gImage_A11, gImage_A12
};

static const uint8_t FRAME_COUNT = sizeof(eyeAFrames) / sizeof(eyeAFrames[0]);
static const int16_t EYE_IMAGE_WIDTH = 160;
static const int16_t EYE_IMAGE_HEIGHT = 160;

void deselectEyes()
{
  directDeselectDisplays();
}

void Demo_1()
{
  updateEye();
}

void Demo_2()
{
  for (uint8_t frame = 0; frame < FRAME_COUNT; frame++) {
    directPushImageBoth(eyeAFrames[frame], EYE_IMAGE_WIDTH, EYE_IMAGE_HEIGHT);
    delay(frameTime);
  }
}

void setup()
{
  Serial.begin(115200);
  directBeginDisplays();

  initEyes();
  for (uint8_t e = 0; e < NUM_EYES; e++) {
    directFillScreen(eye[e].tft_cs, eyeInfo[e].rotation, BLACK);
  }
  directDeselectDisplays();

  startTime = millis();
  user_setup();
}

void loop()
{
  for (uint8_t mode = 1; mode <= 3; mode++) {
    if (mode == 1) {
      directSelectBothDisplays();
      directFillScreenSelected(BLACK);
      directDeselectDisplays();
      Demo_1();
      delay(2000);
    } else if (mode == 2) {
      for (uint8_t i = 0; i < 7; i++) {
        Demo_2();
      }
    }
  }
}
