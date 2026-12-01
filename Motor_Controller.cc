#include "Motor_Controller.h"


void Motors::motorSetup() {

  lMotor = AFMS.getMotor(1);
  rMotor = AFMS.getMotor(4);

  AFMS.begin();
  time = millis();
  timeSinceDelay = millis();
}

void Motors::motorLoop() {
  bool shouldChange = changeState();
  if(shouldChange==true){
    stop();
    if(state<2){
      state++;
    }else{
      state=0;
    }
  }
  Serial.print("current state: ");
  Serial.println(state);
  if(state==STOP){
    stop();
  }if(state==ADVANCE){
    forward();
  }if(state==REVERSE){
    reverse();
  }
}

bool Motors::changeState() {
  // Serial.println("checking state change");
  time = millis();
  if (time - timeSinceDelay <= waitTime) return false;
  Serial.println("state is changing");
  timeSinceDelay = millis();
  return true;
}

void Motors::forward() {
  lMotor->setSpeed(motorSpeed);
  rMotor->setSpeed(motorSpeed);
  lMotor->run(FORWARD);
  rMotor->run(FORWARD);
}

void Motors::reverse() {
  lMotor->setSpeed(motorSpeed);
  rMotor->setSpeed(motorSpeed);
  lMotor->run(BACKWARD);
  rMotor->run(BACKWARD);
}

void Motors::pivotLeft() {
  lMotor->setSpeed(motorSpeed);
  rMotor->setSpeed(motorSpeed);
  lMotor->run(BACKWARD);
  rMotor->run(FORWARD);
}

void Motors::pivotRight() {
  lMotor->setSpeed(motorSpeed);
  rMotor->setSpeed(motorSpeed);
  lMotor->run(FORWARD);
  rMotor->run(BACKWARD);
}

void Motors::turnLeft() {
  lMotor->setSpeed(0);
  rMotor->setSpeed(motorSpeed);
  rMotor->run(FORWARD);
}

void Motors::turnRight() {
  lMotor->setSpeed(motorSpeed);
  lMotor->run(FORWARD);
  rMotor->setSpeed(0);
}

void Motors::stop() {
  lMotor->setSpeed(0);
  rMotor->setSpeed(0);
}