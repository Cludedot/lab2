#include "Product.h"
#include "Warehouse.h"
#include <stdexcept>

void Product::changeQuantity(int delta) {
    int newQty = quantity.getValue() + delta;
    if (newQty < 0)
        throw std::invalid_argument("Quantity can't become negative");
    quantity.setValue(newQty);
}

void Product::transferTo(Warehouse& other) {
    
    other.addProduct(this->clone(), /*checkId=*/true);
    if (quantity.getValue() > 0)
        changeQuantity(-1);
    else
        throw std::logic_error("No items left to transfer");
}