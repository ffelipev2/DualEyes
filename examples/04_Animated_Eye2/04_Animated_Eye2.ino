   #include "../gc9d01_direct.h"
   // Enabling B frames needs a larger app partition on ESP32-C3.
   #define USE_EYE_B_FRAMES 0
   #include "EYEA.h"
   #if USE_EYE_B_FRAMES
   #include "EYEB.h"
   #endif
   #define device_A_CS  6
   #define device_B_CS  2

   #define BL1 1
   #define BL2 3
   #define RST1 8
   #define RST2 5

// some extra colors
   #define BLACK        0x0000
   #define BLUE         0x001F
   #define RED          0xF800
   #define GREEN        0x07E0
   #define CYAN         0x07FF
   #define MAGENTA      0xF81F
   #define YELLOW       0xFFE0
   #define WHITE        0xFFFF
   #define ORANGE       0xFBE0
   #define GREY         0x84B5
   #define BORDEAUX     0xA000
   #define DINOGREEN    0x2C86
   #define WHITE        0xFFFF

   int frameTime = 70;
   int j;

extern void user_setup(void); // Functions in the user*.cpp files
extern void user_loop(void);

#define SCREEN_X_START 0
#define SCREEN_X_END   SCREEN_WIDTH   // Badly named, actually the "eye" width!
#define SCREEN_Y_START 0
#define SCREEN_Y_END   SCREEN_HEIGHT  // Actually "eye" height

// A simple state machine is used to control eye blinks/winks:
#define NOBLINK 0       // Not currently engaged in a blink
#define ENBLINK 1       // Eyelid is currently closing
#define DEBLINK 2       // Eyelid is currently opening


#define BUFFER_SIZE 1024 // 128 to 1024 seems optimum

#ifdef USE_DMA
  #define BUFFERS 2      // 2 toggle buffers with DMA
#else
  #define BUFFERS 1      // 1 buffer for no DMA
#endif

uint16_t pbuffer[BUFFERS][BUFFER_SIZE]; // Pixel rendering buffer
                 // DMA buffer selection

// This struct is populated in config.h
typedef struct {        // Struct is defined before including config.h --
  int8_t  select;       // pin numbers for each eye's screen select line
  int8_t  wink;         // and wink button (or -1 if none) specified there,
  uint8_t rotation;     // also display rotation and the x offset
  int16_t xposition;    // position of eye on the screen
} eyeInfo_t;
 #include "config.h"
typedef struct {
  uint8_t  state;       // NOBLINK/ENBLINK/DEBLINK
  uint32_t duration;    // Duration of blink state (micros)
  uint32_t startTime;   // Time (micros) of last state change
} eyeBlink;

struct {                // One-per-eye structure
  int16_t   tft_cs;     // Chip select pin for each display
  eyeBlink  blink;      // Current blink/wink state
  int16_t   xposition;  // x position of eye image
} eye[NUM_EYES];

bool     dmaBuf = 0;
uint32_t startTime; 

static const uint16_t *const eyeAFrames[] = {
  gImage_A1, gImage_A2, gImage_A3, gImage_A4,
  gImage_A5, gImage_A6, gImage_A7, gImage_A8,
  gImage_A9, gImage_A10, gImage_A11, gImage_A12
};

#if USE_EYE_B_FRAMES
static const uint16_t *const eyeBFrames[] = {
  gImage_B1, gImage_B2, gImage_B3, gImage_B4,
  gImage_B5, gImage_B6, gImage_B7, gImage_B8,
  gImage_B9, gImage_B10, gImage_B11, gImage_B12
};
#endif

static const uint8_t FRAME_COUNT = sizeof(eyeAFrames) / sizeof(eyeAFrames[0]);
static const int16_t EYE_IMAGE_WIDTH = 160;
static const int16_t EYE_IMAGE_HEIGHT = 160;

void deselectEyes()
{
  directDeselectDisplays();
}

void drawFrameToEye(uint8_t eyeIndex, const uint16_t *frame)
{
  directPushImage(eye[eyeIndex].tft_cs, eyeInfo[eyeIndex].rotation,
                  frame, EYE_IMAGE_WIDTH, EYE_IMAGE_HEIGHT);
}

void Demo_1()
{
  for (uint8_t frame = 0; frame < FRAME_COUNT; frame++) {
#if USE_EYE_B_FRAMES
    drawFrameToEye(0, eyeAFrames[frame]);
    if (NUM_EYES > 1) {
      drawFrameToEye(1, eyeBFrames[frame]);
    }
#else
    if (NUM_EYES > 1) {
      directPushImageBoth(eyeAFrames[frame], EYE_IMAGE_WIDTH, EYE_IMAGE_HEIGHT);
    } else {
      drawFrameToEye(0, eyeAFrames[frame]);
    }
#endif
    delay(frameTime);
  }
}

void setup() {
 
   Serial.begin (9600); 
   for (j=0; j<10; j++)
      {
       Serial.println (""); 
       delay (20);
      }
    
   directBeginDisplays();
  
  initEyes();
  for (uint8_t e = 0; e < NUM_EYES; e++) {
    directFillScreen(eye[e].tft_cs, eyeInfo[e].rotation, BLACK);
  }
  deselectEyes();
  user_setup();
}

void loop (){

   for(uint8_t i=0;i<7;i++){
      Demo_1();
   }

} 
