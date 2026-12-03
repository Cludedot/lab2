#pragma once
#include "DiscountStrategy.h"

class Gift : public DiscountStrategy {
    std::string giftName;
public:
    explicit Gift(std::string name) : giftName(std::move(name)) {}
    DiscountResult apply(const Order&) const override {
        DiscountResult r;
        r.gifts.push_back(giftName);
        r.description = "Gift: " + giftName;
        return r;
    }
    std::string getName() const override { return "gift"; }
};