#pragma once 

const char* getColor(void);
void updateAngle(void);
void waitTracking(unsigned long ms);
void setupMPU(void);
void straightBot(void);
void turn(float degrees);
int driveUntilColor(const char* color);
void Setup_Deplacement(void);

void driveFor(unsigned long ms_time);
int driveUntilColor(const char* targetColor);