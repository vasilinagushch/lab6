#pragma once
#include "DeviceDecorator.h"
#include <iostream>

class EnergySavingDecorator : public DeviceDecorator {
private:
    bool energySavingMode;
    int powerLimit;  // ограничение мощности в процентах

public:
    EnergySavingDecorator(SmartDevice* dev, int limitPercent = 70)
        : DeviceDecorator(dev), energySavingMode(true), powerLimit(limitPercent)
    {
        std::cout << "[Режим энергосбережения, реализованный при помощи декоратора] Режим энергосбережения активирован (лимит "
            << powerLimit << "%)" << std::endl;
    }

    void turnOn() override {
        if (energySavingMode) {
            std::cout << "[Режим энергосбережения, реализованный при помощи декоратора] Включение в энергосберегающем режиме (мощность "
                << powerLimit << "%)" << std::endl;
        }
        device->turnOn();
    }

    void turnOff() override {
        std::cout << "[Режим энергосбережения, реализованный при помощи декоратора] Выключение" << std::endl;
        device->turnOff();
    }

    std::string getStatus() override {
        std::string baseStatus = device->getStatus();
        if (energySavingMode) {
            return baseStatus + " + Энергосбережение (лимит " + std::to_string(powerLimit) + "%)";
        }
        return baseStatus;
    }

    void setEnergySavingMode(bool enabled) {
        energySavingMode = enabled;
        std::cout << "[Режим энергосбережения, реализованный при помощи декоратора] Режим энергосбережения "
            << (enabled ? "включён" : "выключен") << std::endl;
    }
};
