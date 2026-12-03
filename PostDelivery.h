#pragma once
#include "Delivery.h"
#include "Order.h"

class PostDelivery : public Delivery {
public:
    static constexpr double FEE = 200.0;
    static constexpr double MAX_WEIGHT = 10.0;

    Price getCost(const Order& order) const override {
        if (!isAvailable(order))
            throw DeliveryUnavailable("Post: заказ превышает 10 кг");
        return Price(FEE);
    }
    bool isAvailable(const Order& order) const override {
        return order.getTotalWeight().getValue() <= MAX_WEIGHT;
    }
    std::string getEstimatedTime() const override { return "5-10 дней"; }
    std::string getName() const override { return "post"; }
};