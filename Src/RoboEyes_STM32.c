/*
 * RoboEyes_STM32.c
 *
 *  Created on: Nov 2, 2025
 *      Author: Admin
 */


#include "RoboEyes_STM32.h"
#include "ssd1306.h"
#include "stdlib.h"

// Internal drawing functions
static void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint8_t color) {
    // Nếu radius = 0, vẽ hình chữ nhật bình thường
    if (r <= 0) {
        SSD1306_DrawFilledRectangle(x, y, w, h, (SSD1306_COLOR_t)color);
        return;
    }

    // Đảm bảo radius không quá lớn
    if (r > w/2) r = w/2;
    if (r > h/2) r = h/2;

    // Vẽ phần trung tâm
    SSD1306_DrawFilledRectangle(x + r, y, w - 2*r, h, (SSD1306_COLOR_t)color);
    SSD1306_DrawFilledRectangle(x, y + r, w, h - 2*r, (SSD1306_COLOR_t)color);

    // Vẽ 4 góc tròn bằng các hình bán nguyệt
    for (int16_t i = 0; i < r; i++) {
        // Tính chiều rộng cho mỗi hàng của góc tròn
        int16_t dx = r - (int16_t)sqrt(r*r - (r - i)*(r - i));

        // Góc trên trái
        SSD1306_DrawFilledRectangle(x + dx, y + i, r - dx, 1, (SSD1306_COLOR_t)color);

        // Góc trên phải
        SSD1306_DrawFilledRectangle(x + w - r, y + i, r - dx, 1, (SSD1306_COLOR_t)color);

        // Góc dưới trái
        SSD1306_DrawFilledRectangle(x + dx, y + h - 1 - i, r - dx, 1, (SSD1306_COLOR_t)color);

        // Góc dưới phải
        SSD1306_DrawFilledRectangle(x + w - r, y + h - 1 - i, r - dx, 1, (SSD1306_COLOR_t)color);
    }
}
static void fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color) {
    SSD1306_DrawTriangle(x0, y0, x1, y1, x2, y2, (SSD1306_COLOR_t)color);
}

void RoboEyes_Init(RoboEyes_t* eyes, int width, int height, uint8_t frameRate) {
    // Initialize all parameters
    eyes->screenWidth = width;
    eyes->screenHeight = height;

    // Default eye sizes
    eyes->eyeLwidthDefault = 36;
    eyes->eyeLheightDefault = 36;
    eyes->eyeRwidthDefault = 36;
    eyes->eyeRheightDefault = 36;

    // Current sizes
    eyes->eyeLwidthCurrent = eyes->eyeLwidthDefault;
    eyes->eyeLheightCurrent = 1;
    eyes->eyeRwidthCurrent = eyes->eyeRwidthDefault;
    eyes->eyeRheightCurrent = 1;

    // Next sizes
    eyes->eyeLwidthNext = eyes->eyeLwidthDefault;
    eyes->eyeLheightNext = eyes->eyeLheightDefault;
    eyes->eyeRwidthNext = eyes->eyeRwidthDefault;
    eyes->eyeRheightNext = eyes->eyeRheightDefault;

    // Border radius
    eyes->eyeLborderRadiusDefault = 8;
    eyes->eyeLborderRadiusCurrent = 8;
    eyes->eyeLborderRadiusNext = 8;
    eyes->eyeRborderRadiusDefault = 8;
    eyes->eyeRborderRadiusCurrent = 8;
    eyes->eyeRborderRadiusNext = 8;

    // Space between eyes
    eyes->spaceBetweenDefault = 10;
    eyes->spaceBetweenCurrent = 10;
    eyes->spaceBetweenNext = 10;

    // Calculate default positions
    eyes->eyeLxDefault = ((width) - (eyes->eyeLwidthDefault + eyes->spaceBetweenDefault + eyes->eyeRwidthDefault)) / 2;
    eyes->eyeLyDefault = ((height - eyes->eyeLheightDefault) / 2);
    eyes->eyeRxDefault = eyes->eyeLxDefault + eyes->eyeLwidthDefault + eyes->spaceBetweenDefault;
    eyes->eyeRyDefault = eyes->eyeLyDefault;

    // Current positions
    eyes->eyeLx = eyes->eyeLxDefault;
    eyes->eyeLy = eyes->eyeLyDefault;
    eyes->eyeRx = eyes->eyeRxDefault;
    eyes->eyeRy = eyes->eyeRyDefault;

    // Next positions
    eyes->eyeLxNext = eyes->eyeLx;
    eyes->eyeLyNext = eyes->eyeLy;
    eyes->eyeRxNext = eyes->eyeRx;
    eyes->eyeRyNext = eyes->eyeRy;

    // Eyelid parameters
    eyes->eyelidsHeightMax = 18;
    eyes->eyelidsTiredHeight = 0;
    eyes->eyelidsTiredHeightNext = 0;
    eyes->eyelidsAngryHeight = 0;
    eyes->eyelidsAngryHeightNext = 0;
    eyes->eyelidsHappyBottomOffsetMax = 21;
    eyes->eyelidsHappyBottomOffset = 0;
    eyes->eyelidsHappyBottomOffsetNext = 0;

    // Animation defaults
    eyes->autoblinker = false;
    eyes->blinkInterval = 1;
    eyes->blinkIntervalVariation = 4;
    eyes->blinktimer = 0;

    eyes->idle = false;
    eyes->idleInterval = 1;
    eyes->idleIntervalVariation = 3;
    eyes->idleAnimationTimer = 0;

    eyes->confused = false;
    eyes->confusedAnimationDuration = 500;
    eyes->confusedToggle = true;

    eyes->laugh = false;
    eyes->laughAnimationDuration = 500;
    eyes->laughToggle = true;

    eyes->sweat = false;
    eyes->sweatBorderradius = 3;

    // Sweat drops
    eyes->sweat1XPosInitial = 2;
    eyes->sweat1YPos = 2;
    eyes->sweat1YPosMax = 20;

    eyes->sweat2XPosInitial = width / 2;
    eyes->sweat2YPos = 2;
    eyes->sweat2YPosMax = 20;

    eyes->sweat3XPosInitial = width - 2;
    eyes->sweat3YPos = 2;
    eyes->sweat3YPosMax = 20;

    // Set framerate
    RoboEyes_SetFramerate(eyes, frameRate);

    // Clear display
    SSD1306_Clear();
    SSD1306_UpdateScreen();
}

void RoboEyes_Update(RoboEyes_t* eyes) {
    if(HAL_GetTick() - eyes->fpsTimer >= eyes->frameInterval) {
        RoboEyes_DrawEyes(eyes);
        eyes->fpsTimer = HAL_GetTick();
    }
}

void RoboEyes_SetFramerate(RoboEyes_t* eyes, uint8_t fps) {
    eyes->frameInterval = 1000 / fps;
}

// Add other setter functions here (similar structure)
void RoboEyes_SetMood(RoboEyes_t* eyes, uint8_t mood) {
    switch (mood) {
        case TIRED:
            eyes->tired = true;
            eyes->angry = false;
            eyes->happy = false;
            break;
        case ANGRY:
            eyes->tired = false;
            eyes->angry = true;
            eyes->happy = false;
            break;
        case HAPPY:
            eyes->tired = false;
            eyes->angry = false;
            eyes->happy = true;
            break;
        default:
            eyes->tired = false;
            eyes->angry = false;
            eyes->happy = false;
            break;
    }
}

void RoboEyes_SetAutoblinker(RoboEyes_t* eyes, bool active, int interval, int variation) {
    eyes->autoblinker = active;
    eyes->blinkInterval = interval;
    eyes->blinkIntervalVariation = variation;
}

void RoboEyes_SetIdleMode(RoboEyes_t* eyes, bool active, int interval, int variation) {
    eyes->idle = active;
    eyes->idleInterval = interval;
    eyes->idleIntervalVariation = variation;
}

void RoboEyes_Blink(RoboEyes_t* eyes) {
    RoboEyes_Close(eyes);
    RoboEyes_Open(eyes);
}

void RoboEyes_Close(RoboEyes_t* eyes) {
    eyes->eyeLheightNext = 1;
    eyes->eyeRheightNext = 1;
    eyes->eyeL_open = false;
    eyes->eyeR_open = false;
}

void RoboEyes_Open(RoboEyes_t* eyes) {
    eyes->eyeL_open = true;
    eyes->eyeR_open = true;
}

int RoboEyes_GetScreenConstraint_X(RoboEyes_t* eyes) {
    return eyes->screenWidth - eyes->eyeLwidthCurrent - eyes->spaceBetweenCurrent - eyes->eyeRwidthCurrent;
}

int RoboEyes_GetScreenConstraint_Y(RoboEyes_t* eyes) {
    return eyes->screenHeight - eyes->eyeLheightDefault;
}

void RoboEyes_DrawEyes(RoboEyes_t* eyes) {
    // PRE-CALCULATIONS
    if(eyes->curious) {
        if(eyes->eyeLxNext <= 10) {
            eyes->eyeLheightOffset = 8;
        } else if (eyes->eyeLxNext >= (RoboEyes_GetScreenConstraint_X(eyes) - 10) && eyes->cyclops) {
            eyes->eyeLheightOffset = 8;
        } else {
            eyes->eyeLheightOffset = 0;
        }
        if(eyes->eyeRxNext >= eyes->screenWidth - eyes->eyeRwidthCurrent - 10) {
            eyes->eyeRheightOffset = 8;
        } else {
            eyes->eyeRheightOffset = 0;
        }
    } else {
        eyes->eyeLheightOffset = 0;
        eyes->eyeRheightOffset = 0;
    }

    // Left eye height
    eyes->eyeLheightCurrent = (eyes->eyeLheightCurrent + eyes->eyeLheightNext + eyes->eyeLheightOffset) / 2;
    eyes->eyeLy += ((eyes->eyeLheightDefault - eyes->eyeLheightCurrent) / 2);
    eyes->eyeLy -= eyes->eyeLheightOffset / 2;

    // Right eye height
    eyes->eyeRheightCurrent = (eyes->eyeRheightCurrent + eyes->eyeRheightNext + eyes->eyeRheightOffset) / 2;
    eyes->eyeRy += (eyes->eyeRheightDefault - eyes->eyeRheightCurrent) / 2;
    eyes->eyeRy -= eyes->eyeRheightOffset / 2;

    // Open eyes again after closing them
    if(eyes->eyeL_open) {
        if(eyes->eyeLheightCurrent <= 1 + eyes->eyeLheightOffset) {
            eyes->eyeLheightNext = eyes->eyeLheightDefault;
        }
    }
    if(eyes->eyeR_open) {
        if(eyes->eyeRheightCurrent <= 1 + eyes->eyeRheightOffset) {
            eyes->eyeRheightNext = eyes->eyeRheightDefault;
        }
    }

    // Width calculations
    eyes->eyeLwidthCurrent = (eyes->eyeLwidthCurrent + eyes->eyeLwidthNext) / 2;
    eyes->eyeRwidthCurrent = (eyes->eyeRwidthCurrent + eyes->eyeRwidthNext) / 2;

    // Space between
    eyes->spaceBetweenCurrent = (eyes->spaceBetweenCurrent + eyes->spaceBetweenNext) / 2;

    // Position calculations
    eyes->eyeLx = (eyes->eyeLx + eyes->eyeLxNext) / 2;
    eyes->eyeLy = (eyes->eyeLy + eyes->eyeLyNext) / 2;

    eyes->eyeRxNext = eyes->eyeLxNext + eyes->eyeLwidthCurrent + eyes->spaceBetweenCurrent;
    eyes->eyeRyNext = eyes->eyeLyNext;
    eyes->eyeRx = (eyes->eyeRx + eyes->eyeRxNext) / 2;
    eyes->eyeRy = (eyes->eyeRy + eyes->eyeRyNext) / 2;

    // Border radius
    eyes->eyeLborderRadiusCurrent = (eyes->eyeLborderRadiusCurrent + eyes->eyeLborderRadiusNext) / 2;
    eyes->eyeRborderRadiusCurrent = (eyes->eyeRborderRadiusCurrent + eyes->eyeRborderRadiusNext) / 2;

    // APPLYING MACRO ANIMATIONS
    if(eyes->autoblinker) {
        if(HAL_GetTick() >= eyes->blinktimer) {
            RoboEyes_Blink(eyes);
            eyes->blinktimer = HAL_GetTick() + (eyes->blinkInterval * 1000) + (rand() % (eyes->blinkIntervalVariation * 1000));
        }
    }

    // Idle animation
    if(eyes->idle) {
        if(HAL_GetTick() >= eyes->idleAnimationTimer) {
            eyes->eyeLxNext = rand() % RoboEyes_GetScreenConstraint_X(eyes);
            eyes->eyeLyNext = rand() % RoboEyes_GetScreenConstraint_Y(eyes);
            eyes->idleAnimationTimer = HAL_GetTick() + (eyes->idleInterval * 1000) + (rand() % (eyes->idleIntervalVariation * 1000));
        }
    }

    // Cyclops mode
    if(eyes->cyclops) {
        eyes->eyeRwidthCurrent = 0;
        eyes->eyeRheightCurrent = 0;
        eyes->spaceBetweenCurrent = 0;
    }

    // ACTUAL DRAWINGS
    SSD1306_Clear();

    // Draw basic eye rectangles
    fillRoundRect(eyes->eyeLx, eyes->eyeLy, eyes->eyeLwidthCurrent, eyes->eyeLheightCurrent,
                  eyes->eyeLborderRadiusCurrent, MAINCOLOR);

    if (!eyes->cyclops) {
        fillRoundRect(eyes->eyeRx, eyes->eyeRy, eyes->eyeRwidthCurrent, eyes->eyeRheightCurrent,
                      eyes->eyeRborderRadiusCurrent, MAINCOLOR);
    }

    // Mood eyelids would go here (similar to original logic)

    SSD1306_UpdateScreen();
}

// Add other function implementations following the same pattern...
