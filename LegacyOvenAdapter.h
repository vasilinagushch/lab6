#pragma once
#include "SmartDevice.h"
#include "LegacyOven.h"

class LegacyOvenAdapter : public SmartDevice {
private:
    LegacyOven* oven;
public:
    LegacyOvenAdapter(LegacyOven* o) : oven(o) {}

    void turnOn() override {
        std::cout << "[Адаптер старой духовки] Преобразую turnOn() => powerOn()" << std::endl;
        oven->powerOn();
    }

    void turnOff() override {
        std::cout << "[Адаптер старой духовки] Преобразую turnOff() => powerOff()" << std::endl;
        oven->powerOff();
    }

    std::string getStatus() override {
        if (oven->isOn()) {
            return "[Старая духовка] Включена, температура " + std::to_string(oven->getCurrentTemp()) + "°C";
        }
        else {
            return "[Старая духовка] Выключена";
        }
    }
};