#pragma once

#include <Arduino.h>

class SwitchButton{
  public:
    SwitchButton(uint8_t BtnPin, uint8_t mode){
      this->BTN_PIN = BtnPin;
      this->MODE = mode;
    }

    void begin(){
      pinMode(this->BTN_PIN, this->MODE);
    }

    bool isButtonPressing(){
      return (bool)digitalRead(BTN_PIN);
    }

    bool isButtonReleasing(){
      return !(bool)digitalRead(BTN_PIN);
    }
  private:
    uint8_t BTN_PIN;
    uint8_t MODE;
};