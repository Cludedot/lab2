#pragma once
#include <string>
#include "Price.h"
#include "Weight.h"


class OrderLine {
public:
    OrderLine(int productId, const std::string& name,
              int quantity, const Price& unitPrice, const Weight& unitWeight)
        : productId(productId), name(name),
          quantity(quantity), unitPrice(unitPrice), unitWeight(unitWeight)
    {
        if (quantity <= 0)
            throw std::invalid_argument("OrderLine quantity must be > 0");
    }

    int getProductId() const { return productId; }
    const std::string& getName() const { return name; }
    int getQuantity() const { return quantity; }
    const Price& getUnitPrice() const { return unitPrice; }
    const Weight& getUnitWeight() const { return unitWeight; }

   
    Price lineTotal() const {
        return Price(Price::roundToKopecks(unitPrice.getValue() * quantity));
    }

    
    Weight lineWeight() const {
        return Weight(unitWeight.getValue() * quantity);
    }

private:
    int productId;
    std::string name;
    int quantity;
    Price unitPrice;
    Weight unitWeight;
};