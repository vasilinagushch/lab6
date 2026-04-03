#pragma once
#include "SmartDevice.h"

template<typename T>
class Iterator {
public:
    virtual bool hasNext() = 0;      // есть ли следующий элемент?
    virtual T* next() = 0;           // получить следующий элемент
    virtual void reset() = 0;        // сбросить итератор в начало
    virtual ~Iterator() {}
};
