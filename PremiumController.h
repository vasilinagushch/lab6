#pragma once
#include "CentralController.h"

class PremiumController : public CentralController {
public:
    void addDevice(SmartDevice* device) override;
    void runAll() override;
    void cookingScenario(SmartDevice* cooktop, SmartDevice* hood) override;
};
