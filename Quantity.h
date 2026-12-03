#pragma once
#include <stdexcept>

class Quantity {
    int value;
public:
    explicit Quantity(int val = 0) : value(val) {
        if (val < 0) throw std::invalid_argument("Quantity can't be negative");
    }
    int getValue() const { return value; }
    void setValue(int newVal) {
        if (newVal < 0) throw std::invalid_argument("Quantity can't be negative");
        value = newVal;
    }
    void add(int delta) { setValue(value + delta); }
};