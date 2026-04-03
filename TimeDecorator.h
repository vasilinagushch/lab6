#pragma once
#include "DeviceDecorator.h"
#include <iostream>
#include <chrono>
#include <thread>

class TimeDecorator : public DeviceDecorator {
private:
    int durationSeconds;  // время работы в секундах
    bool timerActive;

public:
    TimeDecorator(SmartDevice* dev, int seconds)
        : DeviceDecorator(dev), durationSeconds(seconds), timerActive(false) {}

    void turnOn() override {
        std::cout << "[Таймер, реализованный при помощи декоратора] Таймер установлен на " << durationSeconds << " секунд" << std::endl;
        device->turnOn();
        timerActive = true;

        // Запускаем таймер в отдельном потоке 
        startTimer();
    }

    void turnOff() override {
        timerActive = false;
        std::cout << "[Таймер, реализованный при помощи декоратора] Таймер отменён" << std::endl;
        device->turnOff();
    }

    std::string getStatus() override {
        std::string baseStatus = device->getStatus();
        if (timerActive) {
            return baseStatus + " + Таймер активен (" + std::to_string(durationSeconds) + "с)";
        }
        return baseStatus;
    }

private:
    void startTimer() {
        // Имитация работы таймера 
        std::cout << "[Таймер, реализованный при помощи декоратора] Таймер запущен, устройство выключится через "
            << durationSeconds << " секунд" << std::endl;
    }
};
