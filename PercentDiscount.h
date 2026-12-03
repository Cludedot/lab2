#pragma once
#include "DiscountStrategy.h"

class PercentDiscount : public DiscountStrategy {
    double percent;
public:
    explicit PercentDiscount(double pct) : percent(pct) {
        if (pct < 0 || pct > 100)
            throw std::invalid_argument("percent must be in [0,100]");
    }
    DiscountResult apply(const Order& order) const override {
        DiscountResult r;
        r.goodsDiscount = Price(Price::roundToKopecks(
            order.getGoodsSubtotal().getValue() * percent / 100.0));
        r.description = "Percent " + std::to_string(percent) + "%";
        return r;
    }
    std::string getName() const override { return "percent"; }
};