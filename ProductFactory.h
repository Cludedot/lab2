#pragma once
#include <memory>
#include <string>
#include "Product.h"

class ProductFactory {
public:
    virtual ~ProductFactory() = default;
    virtual std::unique_ptr<Product> createProduct(
        int id, const std::string& name,
        double price, int quantity, double weight) const = 0;
};