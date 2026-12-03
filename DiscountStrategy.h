#pragma once
#include "Price.h"
#include "Order.h"


struct DiscountResult {
    Price goodsDiscount{0.0};   
    Price deliveryDiscount{0.0};
    Price cashback{0.0};        
    std::vector<std::string> gifts; 
    std::string description;
};

class DiscountStrategy {
public:
    virtual ~DiscountStrategy() = default;
    
    virtual DiscountResult apply(const Order& order) const = 0;
    virtual std::string getName() const = 0;
};