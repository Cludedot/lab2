#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include <vector>
#include <set>
#include "Order.h"
#include "OrderObserver.h"

class OrderManager : public OrderObserver {
public:
    static constexpr int MAX_ACTIVE_PER_CUSTOMER = 5;

private:
    std::unordered_map<int, std::unique_ptr<Order>> orders;
    int nextId = 1;

   
    Price grossTurnover{0.0};
    Price refunds{0.0};
    std::set<std::string> uniqueCustomers;
    
    std::set<int> paidOrders;
    std::set<int> refundedOrders;

    int activeCountFor(const std::string& customer) const;

public:
    Order* createOrder(const std::string& customer, const std::string& region = "default");
    Order* findOrder(int id);
    void removeOrder(int id);

    void onOrderStatusChanged(const OrderStatusEvent& e) override;

    
    Price getTurnover() const { return Price(grossTurnover.getValue() - refunds.getValue()); }
    Price getGrossTurnover() const { return grossTurnover; }
    Price getRefunds() const { return refunds; }
    size_t getUniqueCustomers() const { return uniqueCustomers.size(); }
    size_t getOrderCount() const { return orders.size(); }
    size_t getActiveCount(const std::string& customer) const;
};