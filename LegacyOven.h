#pragma once
#include <iostream>

class LegacyOven {
private:
    bool isPowered = false;
    int temperature = 0;
public:
    void powerOn() {
        isPowered = true;
        temperature = 180;
        std::cout << "[Старая духовка] Включена (старый интерфейс: powerOn)" << std::endl;
    }

    void powerOff() {
        isPowered = false;
        temperature = 0;
        std::cout << "[Старая духовка] Выключена (powerOff)" << std::endl;
    }

    int getCurrentTemp() const {
        return temperature;
    }

    bool isOn() const {
        return isPowered;
    }
};