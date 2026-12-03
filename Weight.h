#pragma once
#include <stdexcept>

class Weight {
    double value; // в граммах
public:
    explicit Weight(double val = 0.0) : value(val) {
        if (val < 0) throw std::invalid_argument("Weight can't be negative");
    }
    double getValue() const { return value; }
    void setValue(double newVal) {
        if (newVal < 0) throw std::invalid_argument("Weight can't be negative");
        value = newVal;
    }
};