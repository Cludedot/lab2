#pragma once
#include <memory>
#include <unordered_map>
#include <string>
#include <functional>
#include <iostream>
#include "Delivery.h"
#include "Order.h"

class DeliveryProxy : public Delivery {
public:
    
    using Logger = std::function<void(const std::string&)>;

private:
    std::unique_ptr<Delivery> inner;
    Logger logger;
    mutable std::unordered_map<std::string, double> cache; 

    
    std::string cacheKey(const Order& order) const {
       
        return inner->getName() + "|w=" + std::to_string(order.getTotalWeight().getValue())
             + "|r=" + order.getRegion()
             + "|v=" + std::to_string(tariffVersion);
    }

public:
    int tariffVersion = 1; 

    DeliveryProxy(std::unique_ptr<Delivery> inner, Logger logger)
        : inner(std::move(inner)), logger(std::move(logger)) {}

    
    Price getCost(const Order& order) const override {
       
        if (!inner->isAvailable(order)) {
            logger("delivery rejected: " + inner->getName()
                   + " weight=" + std::to_string(order.getTotalWeight().getValue()));
            throw DeliveryUnavailable(inner->getName() + ": недоступно для заказа");
        }
        
        std::string key = cacheKey(order);
        auto it = cache.find(key);
        if (it != cache.end()) {
            logger("delivery cache_hit: " + key + " = " + std::to_string(it->second));
            return Price(it->second);
        }
        
        Price cost = inner->getCost(order);
        cache[key] = cost.getValue();
        logger("delivery calculated: " + key + " = " + std::to_string(cost.getValue()));
        return cost;
    }

    bool isAvailable(const Order& order) const override {
        return inner->isAvailable(order);
    }
    std::string getEstimatedTime() const override { return inner->getEstimatedTime(); }
    std::string getName() const override { return inner->getName(); }
};