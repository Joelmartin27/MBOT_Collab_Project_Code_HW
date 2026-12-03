#include <Arduino.h>
#include <ArduinoBLE.h>
#include "CO2Sensor.cc"
#include "PH_Sensor.cc"

#include "Motor_Controller.h"

class CommunicationManager {

private:
  BLEService sensorService = BLEService("4bf6ccce-1ff5-4268-ba69-299822b58095");
  BLEByteCharacteristic phCharacteristic = BLEByteCharacteristic("8e5b1341-36a3-4cc3-be1a-94d84b0c7b30", BLERead);
  BLEByteCharacteristic coCharacteristic = BLEByteCharacteristic("6ccd8da6-f004-4bdf-af31-c8423474392f", BLERead);

  BLEService motorService = BLEService("a5146c89-64e6-4ae8-9935-8a40845de8f1");
  BLEByteCharacteristic motorForward = BLEByteCharacteristic("ec7948cf-817c-4dd3-a08e-effdb0c620fe", BLEWrite);
  BLEByteCharacteristic motorReverse = BLEByteCharacteristic("aa332064-7faa-47e3-8dab-1aaf15e6a1ba", BLEWrite);
  BLEByteCharacteristic motorTurnLeft = BLEByteCharacteristic("fc479610-2357-4776-ab93-4c31ecb9bb25", BLEWrite);
  BLEByteCharacteristic motorTurnRight = BLEByteCharacteristic("0b47b1d5-ff22-4ef8-a98a-dda0c56bbe74", BLEWrite);
  BLEByteCharacteristic motorPivotLeft = BLEByteCharacteristic("d0822a60-c7d5-4ae9-ad24-58153bdb851d", BLEWrite);
  BLEByteCharacteristic motorPivotRight = BLEByteCharacteristic("ca9d9222-20d2-42c9-9f3f-0ab255218819", BLEWrite);
  BLEByteCharacteristic motorStop = BLEByteCharacteristic("5a4ddd97-aa72-4d7e-b00a-4ece5d885267", BLEWrite);

  BLEDevice central;
public:

  CommunicationManager() {}

  void setup() {
    BLE.begin();
    BLE.setLocalName("DWALL-E");
    BLE.setAdvertisedService(sensorService);
    sensorService.addCharacteristic(phCharacteristic);
    sensorService.addCharacteristic(coCharacteristic);
    BLE.addService(sensorService);

    BLE.setAdvertisedService(motorService);
    motorService.addCharacteristic(motorForward);
    motorService.addCharacteristic(motorReverse);
    motorService.addCharacteristic(motorTurnLeft);
    motorService.addCharacteristic(motorTurnRight);
    motorService.addCharacteristic(motorPivotLeft);
    motorService.addCharacteristic(motorPivotRight);
    motorService.addCharacteristic(motorStop);
    BLE.addService(motorService);

    BLE.advertise();
  }

  bool hasCentral() {
    central = BLE.central();

    // if a central is connected to peripheral:
    if (central && central.connected()) {
      return true;
    }
    return false;
  }

  void updateCOCharacteristic(CO2Sensor co2Sensor) {
    coCharacteristic.writeValue(co2Sensor.read());
  }

  void updatePHCharacteristic(PHsensor phsensor) {
    phCharacteristic.writeValue(phsensor.read());
  }

  void getMotorInput(Motors motors) {
    bool shouldStop = false;
    if (motorForward.written()) {
      if (motorForward.value()) {
        motors.forward();
        return;
      }
      shouldStop = true;
    }
    if (motorReverse.written()) {
      if (motorReverse.value()) {
        motors.reverse();
        return;
      }
      shouldStop = true;
    }
    if (motorTurnLeft.written()) {
      if (motorTurnLeft.value()) {
        motors.turnLeft();
        return;
      }
      shouldStop = true;
    }
    if (motorTurnRight.written()) {
      if (motorTurnRight.value()) {
        motors.turnRight();
        return;
      }
      shouldStop = true;
    }
    if (motorPivotLeft.written()) {
      if (motorPivotLeft.value()) {
        motors.pivotLeft();
        return;
      }
      shouldStop = true;
    }
    if (motorPivotRight.written()) {
      if (motorPivotRight.value()) {
        motors.pivotRight();
        return;
      }
      shouldStop = true;
    }
    if (shouldStop) {
      motors.stop();
    }
  }
};