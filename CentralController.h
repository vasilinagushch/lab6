#pragma once
#include <vector>
#include <iostream>
#include <string>
#include "SmartDevice.h"
#include "SmartCooktop.h"
#include "SmartHood.h"

class CentralController {
protected:
    std::vector<SmartDevice*> devices;
public:
    virtual void addDevice(SmartDevice* device) = 0;
    virtual void runAll() = 0;
   // virtual void handleGasLeak() = 0;
    virtual void cookingScenario(SmartDevice* cooktop, SmartDevice* hood) = 0;
    virtual ~CentralController() {}
};
