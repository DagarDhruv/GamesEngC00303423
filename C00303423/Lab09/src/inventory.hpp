#pragma once

#include <string>
#include <unordered_map>

enum class AddResult { OK, EMPTY_NAME, NEGATIVE_QTY, QTY_TOO_LARGE, TOO_HEAVY, DUPLICATE };

class Inventory {
public:
    AddResult addItem(const std::string& name, int qty, int weightGrams);
    void      clear();
    std::size_t size() const;
private:
    std::unordered_map<std::string, int> items_;
};
