/*
  Standalone actuator test for the six-channel walker.
  Initializes the PCA9685 at I2C address 0x40 and repeatedly runs
  the turnRight() servo sequence when the driver is detected.
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>


#define SERVOMIN  100  // pulse for 0°
#define SERVOMAX  500  // pulse for 180°
#define LF 15
#define LM 14
#define LB 13
#define RF 0
#define RM 1
#define RB 2

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

bool pcaConnected = false;
int center = 90;
int movement = 20;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.begin(115200);

  Wire.begin();
  Wire.beginTransmission(0x40);

  delay(1500);

  if (Wire.endTransmission() == 0) {
    pcaConnected = true;
    pca.begin();
    pca.setOscillatorFrequency(27000000);
    pca.setPWMFreq(50);
    Serial.println("PCA9685 found");
  } else {
    Serial.println("PCA9685 NOT found");
  }

}

void loop() {
  if (pcaConnected) {
    turnRight();
  } else {
    delay(1000);
  }
}

void updateServo(int channel, int angle) {
  int pulse = SERVOMIN + ((SERVOMAX - SERVOMIN) * angle / 180);

  pca.setPWM(channel, 0, pulse);
}

/* Centers
    LF: center+2
    LM: center+1
    LB: center-6
    RF: center+4
    RM: center+5
    RB: center+4
*/

void walkForward() {
  updateServo(LF, center+2);
  updateServo(LM, center+14);
  updateServo(LB, center-6);
  updateServo(RF, center+4);
  updateServo(RM, center-10);
  updateServo(RB, center+4);
  delay(1000);

  // Left moves forward
  updateServo(LF, center-8);
  updateServo(LB, center-22);

  delay(1000);

  // Return Left
  updateServo(LF, center+2);
  updateServo(LB, center-6);

  delay(1000);

  // Right moves forward
  updateServo(RF, center+20);
  updateServo(RB, center+20);

  delay(1000);

  // Return Right
  updateServo(RF, center+4);
  updateServo(RB, center+4);

  delay(1000);
}

void walkBackward() {
  updateServo(LF, center+2);
  updateServo(LM, center-12);
  updateServo(LB, center-6);
  updateServo(RF, center+4);
  updateServo(RM, center+20);
  updateServo(RB, center+4);
  delay(1000);

  // Left moves backward
  updateServo(LF, center + 12);
  updateServo(LB, center + 10);

  delay(1000);

  // Return Left
  updateServo(LF, center+2);
  updateServo(LB, center-6);

  delay(1000);

  // Right moves backward
  updateServo(RF, center - 10);
  updateServo(RB, center - movement);

  delay(1000);

  // Return Right
  updateServo(RF, center+4);
  updateServo(RB, center+4);

  delay(1000);
}

void turnLeft() {
  updateServo(LF, center+2);
  updateServo(LM, center-12);
  updateServo(LB, center-6);
  updateServo(RF, center+4);
  updateServo(RM, center-10);
  updateServo(RB, center+4);
  delay(1000);

  // Left moves backward
  updateServo(LF, center + 12);
  updateServo(LB, center + 10);

  delay(1000);

  // Return Left
  updateServo(LF, center+2);
  updateServo(LB, center-6);

  delay(1000);

  // Right moves forward
  updateServo(RF, center+20);
  updateServo(RB, center+20);

  delay(1000);

  // Return Right
  updateServo(RF, center+4);
  updateServo(RB, center+4);

  delay(1000);
}

void turnRight() {
  updateServo(LF, center+2);
  updateServo(LM, center+14);
  updateServo(LB, center-6);
  updateServo(RF, center+4);
  updateServo(RM, center+20);
  updateServo(RB, center+4);
  delay(1000);

  // Left moves forward
  updateServo(LF, center-8);
  updateServo(LB, center-22);

  delay(1000);

  // Return Left
  updateServo(LF, center+2);
  updateServo(LB, center-6);

  delay(1000);

  // Right moves backward
  updateServo(RF, center - 10);
  updateServo(RB, center - movement);

  delay(1000);

  // Return Right
  updateServo(RF, center+4);
  updateServo(RB, center+4);

  delay(1000);
}
