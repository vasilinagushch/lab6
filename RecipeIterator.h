// RecipeIterator.h
#pragma once
#include "Iterator.h"
#include <string>
#include <vector>

struct Recipe {
    std::string name;
    int temperature;
    int timeMinutes;
    std::string requiredDevice;  // например, "oven", "cooktop"
};

class RecipeIterator : public Iterator<Recipe> {
private:
    std::vector<Recipe> recipes;
    size_t currentIndex;

public:
    RecipeIterator(const std::vector<Recipe>& rec) : recipes(rec), currentIndex(0) {}

    bool hasNext() override {
        return currentIndex < recipes.size();
    }

    Recipe* next() override {
        if (hasNext()) {
            return &recipes[currentIndex++];
        }
        return nullptr;
    }

    void reset() override {
        currentIndex = 0;
    }

    // Фильтрующий итератор (находит рецепты по условию)
    RecipeIterator filterByDevice(const std::string& deviceType) {
        std::vector<Recipe> filtered;
        for (const auto& recipe : recipes) {
            if (recipe.requiredDevice == deviceType) {
                filtered.push_back(recipe);
            }
        }
        return RecipeIterator(filtered);
    }
};
