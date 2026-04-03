#pragma once
#include "SmartDevice.h"
#include <vector>
#include <string>
#include <iostream>

// ПРЕДВАРИТЕЛЬНОЕ ОБЪЯВЛЕНИЕ (говорим компилятору, что такой класс существует)
class DeviceGroupIterator;

class DeviceGroup : public SmartDevice {
private:
    std::string groupName;
    std::vector<SmartDevice*> devices;

public:
    DeviceGroup(const std::string& name) : groupName(name) {}

    void addDevice(SmartDevice* device) {
        devices.push_back(device);
        std::cout << "[Группа \"" << groupName << "\"] Добавлено устройство" << std::endl;
    }

    const std::vector<SmartDevice*>& getDevices() const {
        return devices;
    }

    // Объявление метода (без реализации здесь)
    DeviceGroupIterator createIterator();

    void turnOn() override {
        std::cout << "\n[Группа \"" << groupName << "\"] Включение всех устройств..." << std::endl;
        for (auto device : devices) {
            device->turnOn();
        }
    }

    void turnOff() override {
        std::cout << "\n[Группа \"" << groupName << "\"] Выключение всех устройств..." << std::endl;
        for (auto device : devices) {
            device->turnOff();
        }
    }

    std::string getStatus() override {
        std::string result = "Группа \"" + groupName + "\":\n";
        for (auto device : devices) {
            result += "  - " + device->getStatus() + "\n";
        }
        return result;
    }
};