#pragma once
#include "Iterator.h"
#include "SmartDevice.h"
#include "DeviceGroup.h"
#include <vector>

class DeviceGroupIterator : public Iterator<SmartDevice> {
private:
    std::vector<SmartDevice*> flatList;
    size_t currentIndex;

    void flattenGroup(DeviceGroup* group) {
        for (auto device : group->getDevices()) {
            DeviceGroup* subGroup = dynamic_cast<DeviceGroup*>(device);
            if (subGroup) {
                flattenGroup(subGroup);
            }
            else {
                flatList.push_back(device);
            }
        }
    }

public:
    DeviceGroupIterator(DeviceGroup* group) : currentIndex(0) {
        if (group) {
            flattenGroup(group);
        }
    }

    bool hasNext() override {
        return currentIndex < flatList.size();
    }

    SmartDevice* next() override {
        if (hasNext()) {
            return flatList[currentIndex++];
        }
        return nullptr;
    }

    void reset() override {
        currentIndex = 0;
    }

    size_t getSize() const {
        return flatList.size();
    }
};

// ÐÅÀËÈÇÀÖÈß createIterator ÏÎÑËÅ ÎÏÐÅÄÅËÅÍÈß DeviceGroupIterator
inline DeviceGroupIterator DeviceGroup::createIterator() {
    return DeviceGroupIterator(this);
}