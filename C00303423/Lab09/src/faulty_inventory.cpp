// faulty_inventory.cpp
// Deliberate boundary bug: `qty >= 1000` weakened to `qty > 1000`.
// qty == 1000 is silently accepted as OK.

#include "inventory.hpp"
#include <algorithm>
#include <cctype>

static std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return s;
}

static std::string trim(std::string s) {
    auto notSpace = [](unsigned char c){ return !std::isspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
    s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
    return s;
}

AddResult Inventory::addItem(const std::string& name, int qty, int weightGrams) {
    if (trim(name).empty())     return AddResult::EMPTY_NAME;
    if (qty <= 0)               return AddResult::NEGATIVE_QTY;
    if (qty > 1000)             return AddResult::QTY_TOO_LARGE;   // MUTATED
    if (weightGrams > 100000)   return AddResult::TOO_HEAVY;

    const auto key = lower(trim(name));
    if (items_.count(key))      return AddResult::DUPLICATE;

    items_[key] = qty;
    return AddResult::OK;
}

void Inventory::clear() { items_.clear(); }
std::size_t Inventory::size() const { return items_.size(); }
