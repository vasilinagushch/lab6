#include "BasicController.h"
#include <iostream>

void BasicController::addDevice(SmartDevice* device) {
    devices.push_back(device);
    std::cout << "[Базовый контроллер] Устройство добавлено\n";
}

void BasicController::runAll() {
    for (auto d : devices)
        d->turnOn();
}

void BasicController::handleGasLeak() {
    std::cout << "[Базовый контроллер] АВАРИЯ: утечка газа!\n";
    for (auto d : devices)
        d->turnOff();
}

void BasicController::cookingScenario(SmartDevice* cooktop, SmartDevice* hood) {
    std::cout << "[Базовый контроллер] Сценарий: Начало готовки\n";

    SmartCooktop* realCooktop = dynamic_cast<SmartCooktop*>(cooktop);
    SmartHood* realHood = dynamic_cast<SmartHood*>(hood);

    if (realCooktop && realHood) {
        std::cout << "[Базовый контроллер] Включение конфорки\n";
        realCooktop->turnOnBurner();
        std::cout << "[Базовый контроллер] Включение вытяжки\n";
        realHood->turnOn();
        std::cout << "[Базовый контроллер] Сценарий готовки завершен\n";
    }
    else {
        std::cout << "[Базовый контроллер] Ошибка: Неверные типы устройств!\n";
    }
}










