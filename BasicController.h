#pragma once
#include "CentralController.h"

class BasicController : public CentralController {
public:
    void addDevice(SmartDevice* device) override;
    void runAll() override;
    void handleGasLeak();
    void cookingScenario(SmartDevice* cooktop, SmartDevice* hood) override;
};
