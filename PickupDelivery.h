#pragma once
#include "Delivery.h"
#include "Order.h"

class PickupDelivery : public Delivery {
public:
    Price getCost(const Order& order) const override {
        if (!isAvailable(order))
            throw DeliveryUnavailable("Pickup: недоступно");
        return Price(0.0);
    }
    bool isAvailable(const Order&) const override { return true; }
    std::string getEstimatedTime() const override { return "1-3 дня"; }
    std::string getName() const override { return "pickup"; }
};