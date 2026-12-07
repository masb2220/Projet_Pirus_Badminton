#include "Adafruit_TCS34725.h"
#include "Arduino.h"
#include "LibRobus.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <math.h>
#include "variables.h"


// Mémoire de position discrète et d'orientation
const int NB_COULOIRS = 10;   // Couloirs numérotés de 0 (gauche) à 9 (droite)
int posX = 0;                 // Position horizontale actuelle (en nombre de couloirs)
bool estEnHaut = false;       // false = côté y=0 (bas/bacs), true = côté haut (+y)
int sensBalayageX = 1;        // +1 = progresse vers la droite (+x), -1 = vers la gauche (-x)

// Normalise un angle en degrés dans l'intervalle ]-180, 180]
float normalizeAngle(float angle) {
    while (angle > 180.0f)  angle -= 360.0f;
    while (angle <= -180.0f) angle += 360.0f;
    return angle;
}

// Tourne vers un cap absolu (0 = +y, 90 = +x, 180 = -y, -90 = -x) par le chemin le plus court
void turnToHeading(float desiredHeading) {
    float diff = normalizeAngle(desiredHeading - targetHeading);
    turn(diff);
}

// À appeler au départ ou après recalibrage complet
void resetPositionDepart() {
    angleX = 0;
    targetHeading = 0;
    posX = 0;
    estEnHaut = false;
    sensBalayageX = 1;
}

// function declarations here:
const char* getColor(void);
void updateAngle(void);
void waitTracking(unsigned long ms);
void setupMPU(void);
void straightBot(void);
void turn(float degrees);
void driveFor(unsigned long ms_time);
int driveUntilColor(const char* targetColor);
void Setup_Deplacement(void);

// Declaration and global variables for the TCS34725 color sensor
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_24MS, TCS34725_GAIN_16X);
const char* currentColor = "Other";
unsigned long lastColorTime = 0;

// Declaration and global variables for the MPU6050
Adafruit_MPU6050 mpu;
float angleX = 0;         // measured heading in degrees since startup (NOT wrapped)
float targetHeading = 0;  // ideal heading in degrees; every turn adds to this
float currentRate = 0;    // latest angular rate in deg/s
float gyroXOffset = 0;    // measured at startup
unsigned long lastTime;

// Gyro scale correction = (real angle) / (angle the robot thought it turned).
// See the calibration procedure: command turn(3600), measure the real rotation.
const float GYRO_SCALE = 1.0f;

// Printing is throttled to every 100 ms, but keep it off unless debugging
const bool DEBUG_ANGLE = false;

// Variables for the movement
float vitesse = 0.20f;
const float KP_STRAIGHT = 0.01f;
int back_and_forth_count = 0;



/* void loop()
{
    // Sequence 1
    driveUntilColor("Black");
    waitTracking(200);
    turn(90);
    waitTracking(200);
    driveFor(1200);
    waitTracking(200);
    turn(90);
    waitTracking(200);
    driveUntilColor("Black");
    waitTracking(200);
    back_and_forth_count++;

    // Sequence 2
    turn(-90);
    waitTracking(200);
    driveFor(1200);
    waitTracking(200);
    turn(-90);
    waitTracking(200);
    driveUntilColor("Black");
    waitTracking(200);
    back_and_forth_count++;

    if (back_and_forth_count >= 5) {
        // Stop the robot after two back-and-forth sequences
        MOTOR_SetSpeed(LEFT, 0);
        MOTOR_SetSpeed(RIGHT, 0);
        while (1); // halt
    }



}
 */
const char* getColor(void){

    uint16_t r, g, b, c, colorTemp, lux;

    tcs.getRawData(&r, &g, &b, &c);
    colorTemp = tcs.calculateColorTemperature_dn40(r, g, b, c);

    /* lux = tcs.calculateLux(r, g, b);
    Serial.print("C: "); Serial.print(c);
    Serial.print(" R: "); Serial.print(r);
    Serial.print(" G: "); Serial.print(g);
    Serial.print(" B: "); Serial.print(b);
    Serial.print(" Color Temp: "); Serial.print(colorTemp);
    Serial.print(" Lux: "); Serial.println(lux); */

    if (r < 150 && g < 150 && b < 150) {
        //Serial.println("Black");
        return "Black";
    }
    else {
        //Serial.println("White");
        return "White";
    }
}

void setupMPU() {
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);

    // Calibration of the gyro (keep the robot still, and let the board warm up first)
    Serial.println("Calibrating gyro...");
    float sum = 0;
    for (int i = 0; i < 500; i++)
    {
        sensors_event_t a, g, temp;
        mpu.getEvent(&a, &g, &temp);
        sum += g.gyro.x;
        delay(5);
    }
    gyroXOffset = sum / 500.0f;

    lastTime = micros();
}

void updateAngle() // must run continuously, including while the robot is stopped
{
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    unsigned long now = micros();
    float dt = (now - lastTime) / 1000000.0f;  // seconds
    lastTime = now;

    // convert rad/s to deg/s
    float rate = (g.gyro.x - gyroXOffset) * 180.0f / PI;

    if (fabsf(rate) < 0.3f) rate = 0;  // ignore noise
    rate *= GYRO_SCALE;

    currentRate = rate;
    angleX += rate * dt;   // no wrapping: angleX is a plain running angle

    if (DEBUG_ANGLE) {
        static unsigned long lastPrint = 0;
        if (millis() - lastPrint >= 100) {
            lastPrint = millis();
            Serial.print("Angle: ");
            Serial.println(angleX);
        }
    }
}

// Replacement for delay(): keeps integrating so coasting/settling rotation is counted
void waitTracking(unsigned long ms)
{
    unsigned long start = millis();
    while (millis() - start < ms) {
        updateAngle();
    }
}

void straightBot() {
    // Hold the current target heading
    updateAngle();
    float error = targetHeading - angleX;
    float correction = error * KP_STRAIGHT;
    // If the robot veers further off instead of correcting, swap the + and -
    MOTOR_SetSpeed(RIGHT, vitesse + correction);
    MOTOR_SetSpeed(LEFT,  vitesse - correction);
}

void turn(float degrees)
{
    // The target is absolute: errors from previous turns do not accumulate
    targetHeading += degrees;

    const float tolerance         = 1.0f;    // deg, 0.2 is below what the drivetrain can resolve
    const float stoppedRate       = 5.0f;    // deg/s, below this the robot counts as stopped
    const unsigned long settleMs  = 200;     // must stay in tolerance and stopped this long
    const unsigned long timeoutMs = 5000;    // safety so the robot never spins forever
    const float minSpeed          = 0.08f;   // tune: lowest speed that reliably moves the robot
    const float maxSpeed          = 0.20f;
    const float slowDownRange     = 40.0f;

    unsigned long startTime = millis();
    unsigned long settledSince = 0;

    while (millis() - startTime < timeoutMs)
    {
        updateAngle();
        float error = targetHeading - angleX;

        if (fabsf(error) < tolerance)
        {
            // In the window: stop, and keep tracking until the robot has really stopped.
            // If it coasts out of the window, the else branch corrects it.
            MOTOR_SetSpeed(LEFT, 0);
            MOTOR_SetSpeed(RIGHT, 0);

            if (fabsf(currentRate) < stoppedRate) {
                if (settledSince == 0) settledSince = millis();
                if (millis() - settledSince >= settleMs) break;
            } else {
                settledSince = 0;
            }
            continue;
        }

        settledSince = 0;

        float t = fminf(fabsf(error) / slowDownRange, 1.0f);
        float speed = minSpeed + (maxSpeed - minSpeed) * t;
        float direction = (error > 0.0f) ? 1.0f : -1.0f;

        MOTOR_SetSpeed(LEFT,  -direction * speed);
        MOTOR_SetSpeed(RIGHT,  direction * speed);
    }

    MOTOR_SetSpeed(LEFT, 0);
    MOTOR_SetSpeed(RIGHT, 0);

    // Compare this with the real angle on the floor to see if the gyro or the control is off
    Serial.print("Turn done. target=");
    Serial.print(targetHeading);
    Serial.print(" measured=");
    Serial.println(angleX);
}

void driveFor(unsigned long ms_time)
{
    unsigned long start = millis();

    while (millis() - start < ms_time)
    {
        straightBot();
    }

    MOTOR_SetSpeed(LEFT, 0);
    MOTOR_SetSpeed(RIGHT, 0);
}

int driveUntilColor(const char* targetColor)
{
    currentColor = "Other";
    while (strcmp(currentColor, targetColor) != 0)
    {
        straightBot();

        if (millis() - lastColorTime > 100) { // check color every 100ms
            currentColor = getColor();
            lastColorTime = millis();
        }
        if(digitalRead(15)) { //read IR sensor for birdie
             MOTOR_SetSpeed(LEFT, 0);
             MOTOR_SetSpeed(RIGHT, 0);
        return 2; //birdie detected
    }
    
    }

    MOTOR_SetSpeed(LEFT, 0);
    MOTOR_SetSpeed(RIGHT, 0);
    return 1; // color detected
}

void Setup_Deplacement() {
    pinMode(26, INPUT);
    if (tcs.begin()) {
        Serial.println("Found TCS34725");
    } else {
        Serial.println("No TCS34725 found ... check your connections");
        while (1);
    }

    if (mpu.begin()) {
        Serial.println("Found MPU6050");
    }
    else {
        Serial.println("No MPU6050 found ... check your connections");
        while (1);
    }

    setupMPU();

    // Starting orientation is the reference for everything else
    angleX = 0;
    targetHeading = 0;
}