#include "OrderManager.h"
#include <stdexcept>

int OrderManager::activeCountFor(const std::string& customer) const {
    int n = 0;
    for (auto& [id, o] : orders) {
        if (o->getCustomer() == customer) {
            auto s = o->getStatus();
            if (s == Order::Status::Pending || s == Order::Status::Paid || s == Order::Status::Shipped)
                ++n;
        }
    }
    return n;
}

Order* OrderManager::createOrder(const std::string& customer, const std::string& region) {
    if (activeCountFor(customer) >= MAX_ACTIVE_PER_CUSTOMER)
        throw std::logic_error("Достигнут лимит активных заказов клиента");
    int id = nextId++;
    auto o = std::make_unique<Order>(id, customer, region);
    o->subscribe(this);
    uniqueCustomers.insert(customer);
    Order* raw = o.get();
    orders[id] = std::move(o);
    return raw;
}

Order* OrderManager::findOrder(int id) {
    auto it = orders.find(id);
    return it == orders.end() ? nullptr : it->second.get();
}

void OrderManager::removeOrder(int id) {
    orders.erase(id);
}

void OrderManager::onOrderStatusChanged(const OrderStatusEvent& e) {
    Order* o = findOrder(e.orderId);
    if (!o) return;

    
    if (e.newStatus == std::to_string(static_cast<int>(Order::Status::Paid))) {
        if (paidOrders.insert(e.orderId).second) {
            grossTurnover = Price(Price::roundToKopecks(
                grossTurnover.getValue() + o->getPaidAmount().getValue()));
        }
    }
    
    if (e.newStatus == std::to_string(static_cast<int>(Order::Status::Cancelled))
        && paidOrders.count(e.orderId)) {
        if (refundedOrders.insert(e.orderId).second) {
            refunds = Price(Price::roundToKopecks(
                refunds.getValue() + o->getPaidAmount().getValue()));
        }
    }
}

size_t OrderManager::getActiveCount(const std::string& customer) const {
    return static_cast<size_t>(activeCountFor(customer));
}