#ifndef _ROBOEYES_STM32_H
#define _ROBOEYES_STM32_H

#include "ssd1306.h"
#include "stdlib.h"
#include "stdbool.h"
#include <math.h>
// Display colors
#define BGCOLOR SSD1306_COLOR_BLACK
#define MAINCOLOR SSD1306_COLOR_WHITE

// For mood type switch
#define DEFAULT 0
#define TIRED 1
#define ANGRY 2
#define HAPPY 3

// For turning things on or off
#define ON 1
#define OFF 0

// For switch "predefined positions"
#define N 1
#define NE 2
#define E 3
#define SE 4
#define S 5
#define SW 6
#define W 7
#define NW 8

typedef struct {
    // Screen parameters
    int screenWidth;
    int screenHeight;
    int frameInterval;
    uint32_t fpsTimer;

    // Mood and expressions
    bool tired;
    bool angry;
    bool happy;
    bool curious;
    bool cyclops;
    bool eyeL_open;
    bool eyeR_open;

    // EYE LEFT - size and border radius
    int eyeLwidthDefault;
    int eyeLheightDefault;
    int eyeLwidthCurrent;
    int eyeLheightCurrent;
    int eyeLwidthNext;
    int eyeLheightNext;
    int eyeLheightOffset;
    uint8_t eyeLborderRadiusDefault;
    uint8_t eyeLborderRadiusCurrent;
    uint8_t eyeLborderRadiusNext;

    // EYE RIGHT - size and border radius
    int eyeRwidthDefault;
    int eyeRheightDefault;
    int eyeRwidthCurrent;
    int eyeRheightCurrent;
    int eyeRwidthNext;
    int eyeRheightNext;
    int eyeRheightOffset;
    uint8_t eyeRborderRadiusDefault;
    uint8_t eyeRborderRadiusCurrent;
    uint8_t eyeRborderRadiusNext;

    // EYE LEFT - Coordinates
    int eyeLxDefault;
    int eyeLyDefault;
    int eyeLx;
    int eyeLy;
    int eyeLxNext;
    int eyeLyNext;

    // EYE RIGHT - Coordinates
    int eyeRxDefault;
    int eyeRyDefault;
    int eyeRx;
    int eyeRy;
    int eyeRxNext;
    int eyeRyNext;

    // BOTH EYES
    uint8_t eyelidsHeightMax;
    uint8_t eyelidsTiredHeight;
    uint8_t eyelidsTiredHeightNext;
    uint8_t eyelidsAngryHeight;
    uint8_t eyelidsAngryHeightNext;
    uint8_t eyelidsHappyBottomOffsetMax;
    uint8_t eyelidsHappyBottomOffset;
    uint8_t eyelidsHappyBottomOffsetNext;
    int spaceBetweenDefault;
    int spaceBetweenCurrent;
    int spaceBetweenNext;

    // Animation parameters
    bool hFlicker;
    bool hFlickerAlternate;
    uint8_t hFlickerAmplitude;

    bool vFlicker;
    bool vFlickerAlternate;
    uint8_t vFlickerAmplitude;

    bool autoblinker;
    int blinkInterval;
    int blinkIntervalVariation;
    uint32_t blinktimer;

    bool idle;
    int idleInterval;
    int idleIntervalVariation;
    uint32_t idleAnimationTimer;

    bool confused;
    uint32_t confusedAnimationTimer;
    int confusedAnimationDuration;
    bool confusedToggle;

    bool laugh;
    uint32_t laughAnimationTimer;
    int laughAnimationDuration;
    bool laughToggle;

    bool sweat;
    uint8_t sweatBorderradius;

    // Sweat drops
    int sweat1XPosInitial;
    int sweat1XPos;
    float sweat1YPos;
    int sweat1YPosMax;
    float sweat1Height;
    float sweat1Width;

    int sweat2XPosInitial;
    int sweat2XPos;
    float sweat2YPos;
    int sweat2YPosMax;
    float sweat2Height;
    float sweat2Width;

    int sweat3XPosInitial;
    int sweat3XPos;
    float sweat3YPos;
    int sweat3YPosMax;
    float sweat3Height;
    float sweat3Width;
} RoboEyes_t;

// Function prototypes
void RoboEyes_Init(RoboEyes_t* eyes, int width, int height, uint8_t frameRate);
void RoboEyes_Update(RoboEyes_t* eyes);
void RoboEyes_SetFramerate(RoboEyes_t* eyes, uint8_t fps);
void RoboEyes_SetWidth(RoboEyes_t* eyes, uint8_t leftEye, uint8_t rightEye);
void RoboEyes_SetHeight(RoboEyes_t* eyes, uint8_t leftEye, uint8_t rightEye);
void RoboEyes_SetBorderradius(RoboEyes_t* eyes, uint8_t leftEye, uint8_t rightEye);
void RoboEyes_SetSpacebetween(RoboEyes_t* eyes, int space);
void RoboEyes_SetMood(RoboEyes_t* eyes, uint8_t mood);
void RoboEyes_SetPosition(RoboEyes_t* eyes, uint8_t position);
void RoboEyes_SetAutoblinker(RoboEyes_t* eyes, bool active, int interval, int variation);
void RoboEyes_SetAutoblinkerSimple(RoboEyes_t* eyes, bool active);
void RoboEyes_SetIdleMode(RoboEyes_t* eyes, bool active, int interval, int variation);
void RoboEyes_SetIdleModeSimple(RoboEyes_t* eyes, bool active);
void RoboEyes_SetCuriosity(RoboEyes_t* eyes, bool curiousBit);
void RoboEyes_SetCyclops(RoboEyes_t* eyes, bool cyclopsBit);
void RoboEyes_SetHFlicker(RoboEyes_t* eyes, bool flickerBit, uint8_t Amplitude);
void RoboEyes_SetHFlickerSimple(RoboEyes_t* eyes, bool flickerBit);
void RoboEyes_SetVFlicker(RoboEyes_t* eyes, bool flickerBit, uint8_t Amplitude);
void RoboEyes_SetVFlickerSimple(RoboEyes_t* eyes, bool flickerBit);
void RoboEyes_SetSweat(RoboEyes_t* eyes, bool sweatBit);
void RoboEyes_Close(RoboEyes_t* eyes);
void RoboEyes_Open(RoboEyes_t* eyes);
void RoboEyes_Blink(RoboEyes_t* eyes);
void RoboEyes_CloseSelective(RoboEyes_t* eyes, bool left, bool right);
void RoboEyes_OpenSelective(RoboEyes_t* eyes, bool left, bool right);
void RoboEyes_BlinkSelective(RoboEyes_t* eyes, bool left, bool right);
void RoboEyes_AnimConfused(RoboEyes_t* eyes);
void RoboEyes_AnimLaugh(RoboEyes_t* eyes);

// Internal functions
void RoboEyes_DrawEyes(RoboEyes_t* eyes);
int RoboEyes_GetScreenConstraint_X(RoboEyes_t* eyes);
int RoboEyes_GetScreenConstraint_Y(RoboEyes_t* eyes);

#endif
