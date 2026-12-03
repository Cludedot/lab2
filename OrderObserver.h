#pragma once
#include <string>


struct OrderStatusEvent {
    int orderId;
    std::string oldStatus;
    std::string newStatus;
};

class OrderObserver {
public:
    virtual ~OrderObserver() = default;
    virtual void onOrderStatusChanged(const OrderStatusEvent& e) = 0;
};