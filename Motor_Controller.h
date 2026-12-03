#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MotorShield.h>

#ifndef motorFile
#define motorFile

const int STOP = 0;
const int ADVANCE = 1;
const int REVERSE = 2;


class Motors {
public:
  void motorSetup();
  void motorLoop();
  bool changeState();
  void turnLeft();
  void turnRight();
  void pivotLeft();
  void pivotRight();
  void forward();
  void reverse();
  void stop();


private:
  int state = STOP;
  int motorSpeed = 255;
  int time = 0;
  const int waitTime = 1000;
  int timeSinceDelay;
  Adafruit_MotorShield AFMS = Adafruit_MotorShield();
  Adafruit_DCMotor *lMotor;
  Adafruit_DCMotor *rMotor;
};

#endif
