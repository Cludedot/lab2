#pragma once
#include "DiscountStrategy.h"

class Cashback : public DiscountStrategy {
    double percent;
public:
    explicit Cashback(double pct) : percent(pct) {
        if (pct < 0 || pct > 100)
            throw std::invalid_argument("cashback percent must be in [0,100]");
    }
    DiscountResult apply(const Order& order) const override {
        DiscountResult r;
        
        double base = order.getGoodsAfterDiscounts().getValue();
        r.cashback = Price(Price::roundToKopecks(base * percent / 100.0));
        r.description = "Cashback " + std::to_string(percent) + "%";
        return r;
    }
    std::string getName() const override { return "cashback"; }
};