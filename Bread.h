#pragma once
#include "Product.h"

class Bread : public Product {
public:
    Bread(int id, const std::string& name, const Price& price,
          const Quantity& quantity, const Weight& weight)
        : Product(id, name, price, quantity, weight, "food") {}

    void printInfo() const override {
        std::cout << "[Bread] id=" << id << " name=" << name
                  << " price=" << price.getValue()
                  << " qty=" << quantity.getValue()
                  << " weight=" << weight.getValue() << "g\n";
    }

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Bread>(*this);
    }
};