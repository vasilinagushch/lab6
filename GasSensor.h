#pragma once
#include "BasicController.h"
#include <iostream>

class GasSensor {
private:
    BasicController* controller;

public:
    void setController(BasicController* c) {
        controller = c;
    }

    void detectEvent();
};