#pragma once
#include "Product.h"

class Milk : public Product {
public:
    Milk(int id, const std::string& name, const Price& price,
         const Quantity& quantity, const Weight& weight)
        : Product(id, name, price, quantity, weight, "food") {}

    void printInfo() const override {
        std::cout << "[Milk] id=" << id << " name=" << name
                  << " price=" << price.getValue()
                  << " qty=" << quantity.getValue()
                  << " weight=" << weight.getValue() << "g\n";
    }

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Milk>(*this);
    }
};