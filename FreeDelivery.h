#pragma once
#include "DiscountStrategy.h"

class FreeDelivery : public DiscountStrategy {
public:
    DiscountResult apply(const Order& order) const override {
        DiscountResult r;
        
        r.deliveryDiscount = Price(order.getDeliveryCost().getValue());
        r.description = "Free delivery";
        return r;
    }
    std::string getName() const override { return "free_delivery"; }
};