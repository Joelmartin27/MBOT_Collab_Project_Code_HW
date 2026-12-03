#include <Arduino.h>

#ifndef PHSENSOR_FILE
#define PHSENSOR_FILE

class PHsensor {
private:
  int pin;

public:
  PHsensor(int pin) {
    this->pin = pin;
  }

  int read() {
    float measure = analogRead(pin);       //Read pin A0
    double voltage = measure * 5 / 1024;  //Analog-to-Digital Conversion
    float pH = 7 + ((2.5 - voltage) / 0.1841);
    return pH;
  }
};

#endif
