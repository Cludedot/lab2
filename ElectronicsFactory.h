#pragma once
#include "ProductFactory.h"
#include "Smartphone.h"
#include "Laptop.h"

class ElectronicsFactory : public ProductFactory {
public:
    enum class Type { Smartphone, Laptop };
private:
    Type type;
public:
    explicit ElectronicsFactory(Type t) : type(t) {}

    std::unique_ptr<Product> createProduct(
        int id, const std::string& name,
        double price, int quantity, double weight) const override
    {
        if (type == Type::Smartphone)
            return std::make_unique<Smartphone>(id, name, Price(price),
                                                Quantity(quantity), Weight(weight));
        return std::make_unique<Laptop>(id, name, Price(price),
                                        Quantity(quantity), Weight(weight));
    }
};