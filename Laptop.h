#pragma once
#include "Product.h"

class Laptop : public Product {
public:
    Laptop(int id, const std::string& name, const Price& price,
           const Quantity& quantity, const Weight& weight)
        : Product(id, name, price, quantity, weight, "electronics") {}

    void printInfo() const override {
        std::cout << "[Laptop] id=" << id << " name=" << name
                  << " price=" << price.getValue()
                  << " qty=" << quantity.getValue()
                  << " weight=" << weight.getValue() << "g\n";
    }

    std::unique_ptr<Product> clone() const override {
        return std::make_unique<Laptop>(*this);
    }
};