#pragma once
#include "ProductFactory.h"
#include "Milk.h"
#include "Bread.h"

class FoodFactory : public ProductFactory {
public:
    enum class Type { Milk, Bread };
private:
    Type type;
public:
    explicit FoodFactory(Type t) : type(t) {}

    std::unique_ptr<Product> createProduct(
        int id, const std::string& name,
        double price, int quantity, double weight) const override
    {
        if (type == Type::Milk)
            return std::make_unique<Milk>(id, name, Price(price),
                                          Quantity(quantity), Weight(weight));
        return std::make_unique<Bread>(id, name, Price(price),
                                       Quantity(quantity), Weight(weight));
    }
};