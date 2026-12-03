#pragma once
#include "ProductFactory.h"
#include "TShirt.h"
#include "Jacket.h"

class ClothingFactory : public ProductFactory {
public:
    enum class Type { TShirt, Jacket };
private:
    Type type;
public:
    explicit ClothingFactory(Type t) : type(t) {}

    std::unique_ptr<Product> createProduct(
        int id, const std::string& name,
        double price, int quantity, double weight) const override
    {
        if (type == Type::TShirt)
            return std::make_unique<TShirt>(id, name, Price(price),
                                            Quantity(quantity), Weight(weight));
        return std::make_unique<Jacket>(id, name, Price(price),
                                        Quantity(quantity), Weight(weight));
    }
};