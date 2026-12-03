#pragma once
#include <string>
#include <memory>
#include <iostream>
#include "Price.h"
#include "Quantity.h"
#include "Weight.h"

class Warehouse; 

class Product {
protected:
    int id;
    std::string name;
    Price price;
    Quantity quantity;
    Weight weight;
    std::string category;

public:
    Product(int id, const std::string& name, const Price& price,
            const Quantity& quantity, const Weight& weight,
            const std::string& category)
        : id(id), name(name), price(price),
          quantity(quantity), weight(weight), category(category) {}

    virtual ~Product() = default;

    
    int getId() const { return id; }
    const std::string& getName() const { return name; }
    const Price& getPrice() const { return price; }
    const Quantity& getQuantity() const { return quantity; }
    const Weight& getWeight() const { return weight; }
    const std::string& getCategory() const { return category; }

   
    void setPrice(const Price& newPrice) { price = newPrice; }
    void changeQuantity(int delta);
    void transferTo(Warehouse& other); 

    
    virtual void printInfo() const = 0;          
    virtual std::unique_ptr<Product> clone() const = 0; 
};