#include "Order.h"
#include <algorithm>
#include <stdexcept>

void Order::unsubscribe(OrderObserver* o) {
    observers.erase(std::remove(observers.begin(), observers.end(), o), observers.end());
}

void Order::notifyStatus(Status oldS, Status newS) {
    if (oldS == newS) return; 
    OrderStatusEvent e{id, "", ""};
    e.oldStatus = std::to_string(static_cast<int>(oldS));
    e.newStatus = std::to_string(static_cast<int>(newS));
    for (auto* o : observers) o->onOrderStatusChanged(e);
}

void Order::addLine(const OrderLine& line) {
    for (auto& l : lines)
        if (l.getProductId() == line.getProductId())
            throw std::invalid_argument("Line with this product already exists");
    lines.push_back(line);
    appliedResults.clear(); 
}

void Order::removeLine(int productId) {
    auto it = std::find_if(lines.begin(), lines.end(),
        [productId](const OrderLine& l){ return l.getProductId() == productId; });
    if (it == lines.end()) throw std::out_of_range("Line not found");
    lines.erase(it);
    appliedResults.clear();
}

void Order::setDelivery(std::shared_ptr<Delivery> d, Price cost) {
    delivery = std::move(d);
    fixedDeliveryCost = cost;
}

void Order::applyDiscounts() {
    appliedResults.clear();
    for (auto& d : discounts)
        appliedResults.push_back(d->apply(*this));
}

void Order::pay() {
    if (status == Status::Paid || status == Status::Shipped || status == Status::Delivered)
        throw std::logic_error("Already paid");
    if (status == Status::Cancelled)
        throw std::logic_error("Cannot pay cancelled order");
    fixedPaidAmount = getTotal();
    paid = true;
    Status old = status;
    status = Status::Paid;
    notifyStatus(old, status);
}

void Order::ship() {
    if (status != Status::Paid) throw std::logic_error("Only paid can be shipped");
    Status old = status; status = Status::Shipped; notifyStatus(old, status);
}
void Order::deliver() {
    if (status != Status::Shipped) throw std::logic_error("Only shipped can be delivered");
    Status old = status; status = Status::Delivered; notifyStatus(old, status);
}
void Order::cancel() {
    if (status == Status::Shipped || status == Status::Delivered)
        throw std::logic_error("Cannot cancel after shipping");
    Status old = status; status = Status::Cancelled; notifyStatus(old, status);
}

Weight Order::getTotalWeight() const {
    double w = 0.0;
    for (auto& l : lines) w += l.lineWeight().getValue();
    return Weight(w);
}

Price Order::getGoodsSubtotal() const {
    double s = 0.0;
    for (auto& l : lines) s += l.lineTotal().getValue();
    return Price(Price::roundToKopecks(s));
}

double Order::computeGoodsDiscounts() const {
    double sum = 0.0;
    for (auto& r : appliedResults) sum += r.goodsDiscount.getValue();
    return sum;
}
double Order::computeDeliveryDiscounts() const {
    double sum = 0.0;
    for (auto& r : appliedResults) sum += r.deliveryDiscount.getValue();
    return sum;
}
double Order::computeCashback() const {
    double sum = 0.0;
    for (auto& r : appliedResults) sum += r.cashback.getValue();
    return sum;
}

Price Order::getGoodsAfterDiscounts() const {
    double s = getGoodsSubtotal().getValue() - computeGoodsDiscounts();
    return Price(Price::roundToKopecks(std::max(0.0, s)));
}
Price Order::getDeliveryCost() const {
    double s = computeDeliveryRaw() - computeDeliveryDiscounts();
    return Price(Price::roundToKopecks(std::max(0.0, s)));
}
Price Order::getTotal() const {
    return Price(Price::roundToKopecks(
        getGoodsAfterDiscounts().getValue() + getDeliveryCost().getValue()));
}
Price Order::getCashback() const {
    return Price(Price::roundToKopecks(computeCashback()));
}