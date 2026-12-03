#pragma once
#include <stdexcept>
#include <cmath>

class Price {
    double value;
public:
    explicit Price(double val = 0.0) : value(val) {
        if (val < 0) throw std::invalid_argument("Price can't be negative");
    }
    double getValue() const { return value; }
    void setValue(double newVal) {
        if (newVal < 0) throw std::invalid_argument("Price can't be negative");
        value = newVal;
    }

    
static double roundToKopecks(double v) {
    return std::round(v * 100.0) / 100.0;
}
};