#include "PremiumOven.h"
#include <iostream>

void PremiumOven::turnOn() {
    isOn = true;
    std::cout << "[Премиум духовка] Включена\n";
}

void PremiumOven::turnOff() {
    isOn = false;
    std::cout << "[Премиум духовка] Выключена\n";
}

std::string PremiumOven::getStatus() {
    if (isOn) {
        return "Премиум духовка: Включена";
    }
    else {
        return "Премиум духовка: Выключена";
    }
}

void PremiumOven::setTemperature(int temp) {
    std::cout << "[Премиум духовка] Умная температура: " << temp << "\n";
}

void PremiumOven::autoCookRecipe() {
    std::cout << "[Премиум духовка] Автоматическое приготовление\n";
}

void PremiumOven::selfCleaning() {
    std::cout << "[Премиум духовка] Включена самоотчистка\n";
}

void PremiumOven::startCooking() {
    std::cout << "[Премиум духовка] Начало готовки\n";
}