#pragma once 

extern float angleX;
extern float targetHeading;
extern int posX;
extern bool estEnHaut;
extern int sensBalayageX;
extern const int NB_COULOIRS;

void turnToHeading(float desiredHeading);
void resetPositionDepart(void);


const char* getColor(void);
void updateAngle(void);
void waitTracking(unsigned long ms);
void setupMPU(void);
void straightBot(void);
void turn(float degrees);
int driveUntilColor(const char* color, bool detecterVolant = true);
void Setup_Deplacement(void);

void driveFor(unsigned long ms_time);
void driveBackwardFor(unsigned long ms_time);
void waitTracking(unsigned long ms);
void updateAngle();