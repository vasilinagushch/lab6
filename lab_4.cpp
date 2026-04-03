#include "CentralController.h"
#include "DeviceProxy.h"
#include "SmartOven.h"
#include "BasicOven.h"
#include "PremiumOven.h"
#include "SmartRefrigerator.h"
#include "BasicRefrigerator.h"
#include "PremiumRefrigerator.h"
#include "SmartCooktop.h"
#include "GasCooktop.h"
#include "InductionCooktop.h"
#include "SmartHood.h"
#include "BasicHood.h"
#include "SilentHood.h"
#include "SmartDishwasher.h"
#include "CompactDishwasher.h"
#include "FullSizeDishwasher.h"
#include "GasSensor.h"
#include "RecipeManager.h"
#include "BasicController.h"
#include "PremiumController.h"
#include "LegacyOven.h"
#include "LegacyOvenAdapter.h"
#include "TimeDecorator.h"
#include "EnergySavingDecorator.h"
#include "LoggingDecorator.h"
#include "DeviceGroup.h"
#include "DeviceGroupIterator.h"
#include "RecipeIterator.h"


int main() {
    setlocale(LC_ALL, "rus");

    BasicController basiccontroller;

    // Создаём старую духовку
    LegacyOven* oldOven = new LegacyOven();

    // Создаём адаптер (приведёт старый интерфейс к SmartDevice)
    LegacyOvenAdapter* adaptedOven = new LegacyOvenAdapter(oldOven);

    // Оборачиваем в Proxy для контроля доступа
    DeviceProxy* proxyOldOven = new DeviceProxy(adaptedOven);

    // Добавляем в контроллер 
    basiccontroller.addDevice(proxyOldOven);



    // Использование адаптера
    std::cout << "\n\n==== ДЕМОНСТРАЦИЯ ИСПОЛЬЗОВАНИЯ АДАПТЕРА (приводим старый интерфейс к единому SmartDevice) ====\n" << std::endl;
    std::cout << "---- Вызываем turnOn() через адаптер: ----\n" << std::endl;
    adaptedOven->turnOn();   // адаптер сам преобразует в powerOn()

    std::cout << "\n---- Получаем статус через getStatus(): ----\n" << std::endl;
    std::cout << "Статус: " << adaptedOven->getStatus() << std::endl;

    std::cout << "\n---- Вызываем turnOff() через адаптер: ----\n" << std::endl;
    adaptedOven->turnOff();  // адаптер сам преобразует в powerOff()

    std::cout << "\nСтатус после выключения: " << adaptedOven->getStatus() << std::endl;
    
    
    



    std::cout << "\n\n========== ДЕМОНСТРАЦИЯ ПАТТЕРНА DECORATOR ==========\n" << std::endl;

    // Создание базовой духовки
    BasicOven* basicOven = new BasicOven();

    // Оборачиваем в декоратор с таймером
    TimeDecorator* ovenWithTimer = new TimeDecorator(basicOven, 30);

    // Оборачиваем в декоратор энергосбережения
    EnergySavingDecorator* ovenWithTimerAndSaving = new EnergySavingDecorator(ovenWithTimer, 60);


    // Используем декорированое устройство
    ovenWithTimerAndSaving->turnOn();

    std::cout << "\n[Декоратор] Статус: " << ovenWithTimerAndSaving->getStatus() << std::endl;

    std::cout << "\n[Декоратор] Выключение\n" << std::endl;
    ovenWithTimerAndSaving->turnOff();



    // Создание базового холодильника
    BasicRefrigerator* basicFridge = new BasicRefrigerator();


    // Proxy для духовки (опасное устройства)
    DeviceProxy* proxyBasicOven = new DeviceProxy(basicOven);

    // Создание газовой варочной панели
    GasCooktop* gasCooktop = new GasCooktop();

    // Proxy для газовой панели
    DeviceProxy* proxyGasCooktop = new DeviceProxy(gasCooktop);

    // Создание вытяжки
    BasicHood* basicHood = new BasicHood();

    // Создание компактной посудомоечной машины
    CompactDishwasher* compactDishwasher = new CompactDishwasher();

    std::cout << "\n\n========== ДОБАВЛЕНИЕ УСТРОЙСТВ В КОНТРОЛЛЕРЫ ==========\n" << std::endl;

    // Добавляем устройства в базовый контроллер
    basiccontroller.addDevice(basicFridge);
    basiccontroller.addDevice(basicOven);
    basiccontroller.addDevice(proxyBasicOven);
    basiccontroller.addDevice(proxyGasCooktop);
    basiccontroller.addDevice(basicHood);
    basiccontroller.addDevice(compactDishwasher);

    PremiumController premiumcontroller;

    // Создание премиум холодильника
    PremiumRefrigerator* premiumFridge = new PremiumRefrigerator();

    // Создание премиум духовки
    PremiumOven* premiumOven = new PremiumOven();

    // Proxy для духовки (опасное устройство)
    DeviceProxy* proxyPremiumOven = new DeviceProxy(premiumOven);

    // Создание индукционной варочной панели
    InductionCooktop* inductionCooktop = new InductionCooktop();

    // Создание вытяжки с шумоподавлением
    SilentHood* silentHood = new SilentHood();

    // Создание полноразмерной посудомойки
    FullSizeDishwasher* fullDishwasher = new FullSizeDishwasher();

    // Добавляем устройства в контроллер
    premiumcontroller.addDevice(premiumFridge);
    premiumcontroller.addDevice(proxyPremiumOven);
    premiumcontroller.addDevice(inductionCooktop);
    premiumcontroller.addDevice(silentHood);
    premiumcontroller.addDevice(fullDishwasher);

    // Управление рецептами (делегирование)
    RecipeManager recipeManager;
    recipeManager.cookRecipe(premiumOven); // Premium
    recipeManager.cookRecipe(basicOven);   // Basic

    // Проверка датчика газа у базовой кухни
    GasSensor BasicGasSensor;
    BasicGasSensor.setController(&basiccontroller);
    BasicGasSensor.detectEvent();

    // Вызовы функций Premium
    premiumFridge->analyzeFreshness();
    premiumFridge->suggestRecipes();

    premiumOven->autoCookRecipe();
    premiumOven->selfCleaning();

    silentHood->noiseReductionMode();
    fullDishwasher->intensiveWash();

    // Сценарии готовки 
    premiumcontroller.cookingScenario(inductionCooktop, silentHood);
    basiccontroller.cookingScenario(proxyGasCooktop, basicHood);

    // Проверка утечки газа
    basiccontroller.handleGasLeak();


    std::cout << "\n========== ПАТТЕРН COMPOSITE: УМНАЯ КУХНЯ ==========\n" << std::endl;
    // Создаём группы устройств

    // Премиум кухня
    DeviceGroup* premiumKitchen = new DeviceGroup("Премиум кухня");
    premiumKitchen->addDevice(proxyPremiumOven);
    premiumKitchen->addDevice(inductionCooktop);
    premiumKitchen->addDevice(silentHood);
    premiumKitchen->addDevice(premiumFridge);
    premiumKitchen->addDevice(fullDishwasher);

    // Базовая кухня
    DeviceGroup* basicKitchen = new DeviceGroup("Базовая кухня");
    basicKitchen->addDevice(basicOven);
    basicKitchen->addDevice(basicFridge); 
    basicKitchen->addDevice(proxyBasicOven);
    basicKitchen->addDevice(proxyGasCooktop);
    basicKitchen->addDevice(basicHood);
    basicKitchen->addDevice(compactDishwasher);

    // ДЕМОНСТРАЦИЯ: ГРУППА МОЖЕТ СОДЕРЖАТЬ ГРУППУ 
    // Создание общей группы
    DeviceGroup* wholeHouse = new DeviceGroup("Вся кухня");
    wholeHouse->addDevice(premiumKitchen);   // добавляем группу в общую группу
    wholeHouse->addDevice(basicKitchen);     // добавляем ещё одну группу

    // РАБОТА С ГРУППОЙ
    std::cout << "\n---- Управление группой \"Премиум кухня\" ----" << std::endl;
    premiumKitchen->turnOn();

    std::cout << "\n---- Статус премиум кухни ----\n" << std::endl;
    std::cout << premiumKitchen->getStatus() << std::endl;

    std::cout << "\n---- Выключение премиум кухни ----" << std::endl;
    premiumKitchen->turnOff();

    // РАБОТА С ГРУППОЙ, СОДЕРЖАЩЕЙ ГРУППЫ
    std::cout << "\n---- Управление общей группой (вся кухня) ----\n" << std::endl;
    std::cout << "---- Включение ВСЕХ устройств на кухне одной командой: ----" << std::endl;
    wholeHouse->turnOn();

    std::cout << "\n---- Статус всей кухни ----\n" << std::endl;
    std::cout << wholeHouse->getStatus() << std::endl;

    std::cout << "\n---- Выключение всей кухни одной командой ----\n" << std::endl;
    wholeHouse->turnOff();

    premiumFridge->turnOn();
    basicHood->turnOn();

    std::cout << "\n\n========== ПАТТЕРН ITERATOR: УМНАЯ КУХНЯ ==========\n" << std::endl;

    // ===== ОБХОД ВСЕХ УСТРОЙСТВ С ПОМОЩЬЮ ИТЕРАТОРА =====

    DeviceGroupIterator iterator = wholeHouse->createIterator();
      int counter = 1;
      while (iterator.hasNext()) {
            SmartDevice* device = iterator.next();
            std::cout << counter++ << ". " << device->getStatus() << std::endl;
     }

      // ===== СБОР СТАТИСТИКИ С ПОМОЩЬЮ ИТЕРАТОРА =====
      std::cout << "\n---- Сбор статистики ----\n" << std::endl;

      

      iterator.reset();
      int turnedOnCount = 0;
      int totalCount = 0;

      while (iterator.hasNext()) {
          SmartDevice* device = iterator.next();
          totalCount++;
          std::string status = device->getStatus();
          if (status.find("Включена") != std::string::npos ||
              status.find("Включен") != std::string::npos) {
              turnedOnCount++;
          }
      }

      std::cout << "Всего устройств: " << totalCount << std::endl;
      std::cout << "Включено устройств: " << turnedOnCount << std::endl;
      std::cout << "Выключено устройств: " << (totalCount - turnedOnCount) << std::endl;

      // ===== ИТЕРАТОР ДЛЯ РЕЦЕПТОВ =====
      std::cout << "\n---- Поиск рецептов через итератор ----\n" << std::endl;

      std::vector<Recipe> recipes = {
          {"Пицца Маргарита", 220, 15, "oven"},
          {"Запеканка", 180, 40, "oven"},
          {"Яичница", 150, 5, "cooktop"},
          {"Суп", 100, 30, "cooktop"},
          {"Курица гриль", 200, 60, "oven"}
      };

      RecipeIterator recipeIterator(recipes);

      std::cout << "Все рецепты:" << std::endl;
      while (recipeIterator.hasNext()) {
          Recipe* r = recipeIterator.next();
          std::cout << "  - " << r->name << " (темп:" << r->temperature
              << "°C, время:" << r->timeMinutes << "мин)" << std::endl;
      }

      // Поиск рецептов для духовки
      recipeIterator.reset();
      RecipeIterator ovenRecipes = recipeIterator.filterByDevice("oven");

      std::cout << "\nРецепты для духовки:" << std::endl;
      while (ovenRecipes.hasNext()) {
          Recipe* r = ovenRecipes.next();
          std::cout << "  - " << r->name << std::endl;
      }


    // Освобождение памяти
    delete wholeHouse;
    delete ovenWithTimerAndSaving;
    delete oldOven;
    delete proxyOldOven;
    delete adaptedOven;
    delete basicFridge;
    delete premiumFridge;
    delete proxyBasicOven;
    delete basicOven;
    delete premiumOven;
    delete proxyPremiumOven;
    delete inductionCooktop;
    delete gasCooktop;
    delete proxyGasCooktop;
    delete basicHood;
    delete silentHood;
    delete compactDishwasher;
    delete fullDishwasher; 


    return 0;
}