#pragma once
#include "Delivery.h"
#include "Order.h"

class CourierDelivery : public Delivery {
public:
    static constexpr double FEE = 500.0;        // руб.
    static constexpr double MAX_WEIGHT = 20.0;  // кг

    Price getCost(const Order& order) const override;
    bool isAvailable(const Order& order) const override;
    std::string getEstimatedTime() const override { return "1-2 дня"; }
    std::string getName() const override { return "courier"; }
};

inline Price CourierDelivery::getCost(const Order& order) const {
    if (!isAvailable(order))
        throw DeliveryUnavailable("Courier: заказ превышает 20 кг");
    return Price(FEE);
}
inline bool CourierDelivery::isAvailable(const Order& order) const {
    return order.getTotalWeight().getValue() <= MAX_WEIGHT;
}