#pragma once 

const char* getColor(void);
void updateAngle(void);
void waitTracking(unsigned long ms);
void setupMPU(void);
void straightBot(void);
void turn(float degrees);
void driveFor(unsigned long ms_time);
int driveUntilColor(const char* targetColor);
void Setup_Deplacement(void);