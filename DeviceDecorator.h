#pragma once
#include "SmartDevice.h"

class DeviceDecorator : public SmartDevice {
protected:
    SmartDevice* device;  // Обёрнутое устройство

public:
    DeviceDecorator(SmartDevice* dev) : device(dev) {}

    void turnOn() override {
        device->turnOn();  // Делегируем базовому устройству
    }

    void turnOff() override {
        device->turnOff(); // Делегируем базовому устройству
    }

    std::string getStatus() override {
        return device->getStatus(); // Делегируем базовому устройству
    }

    virtual ~DeviceDecorator() {
        delete device;  
    }
};
