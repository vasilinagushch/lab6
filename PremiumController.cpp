#include "PremiumController.h"
#include <iostream>

void PremiumController::addDevice(SmartDevice* device) {
    devices.push_back(device);
    std::cout << "[Премиум контроллер] Устройство добавлено\n";
}

void PremiumController::runAll() {
    for (auto d : devices)
        d->turnOn();
}

void PremiumController::cookingScenario(SmartDevice* cooktop, SmartDevice* hood) {
    std::cout << "[Премиум контроллер] Сценарий: Начало готовки\n";

    SmartCooktop* realCooktop = dynamic_cast<SmartCooktop*>(cooktop);
    SmartHood* realHood = dynamic_cast<SmartHood*>(hood);

    if (realCooktop && realHood) {
        std::cout << "[Премиум контроллер] Включение конфорки\n";
        realCooktop->turnOnBurner();
        std::cout << "[Премиум контроллер] Включение вытяжки\n";
        realHood->turnOn();
        std::cout << "[Премиум контроллер] Сценарий готовки завершен\n";
    }
    else {
        std::cout << "[Премиум контроллер] Ошибка: Неверные типы устройств!\n";
    }
}