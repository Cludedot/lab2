#include "Warehouse.h"
#include <iostream>

Warehouse::Warehouse(size_t maxSize) : maxSize(maxSize) {
    if (maxSize == 0)
        throw std::invalid_argument("Warehouse maxSize must be > 0");
}


Warehouse::Warehouse(const Warehouse& other)
    : maxSize(other.maxSize)
{
    items.reserve(other.items.size());
    for (const auto& p : other.items)
        items.push_back(p->clone());
}

Warehouse& Warehouse::operator=(const Warehouse& other) {
    if (this != &other) {
        std::vector<std::unique_ptr<Product>> newItems;
        newItems.reserve(other.items.size());
        for (const auto& p : other.items)
            newItems.push_back(p->clone());
        items = std::move(newItems);
        maxSize = other.maxSize;
    }
    return *this;
}


Warehouse::Warehouse(Warehouse&& other) noexcept
    : items(std::move(other.items)), maxSize(other.maxSize)
{
    other.maxSize = 0;
}

Warehouse& Warehouse::operator=(Warehouse&& other) noexcept {
    if (this != &other) {
        items = std::move(other.items);
        maxSize = other.maxSize;
        other.maxSize = 0;
    }
    return *this;
}


void Warehouse::addProduct(std::unique_ptr<Product> product, bool checkId) {
    if (!product)
        throw std::invalid_argument("Cannot add null product");
    if (items.size() >= maxSize)
        throw std::length_error("Warehouse is full (max size reached)");
    if (checkId && findById(product->getId()))
        throw std::invalid_argument("Product with this ID already exists");
    items.push_back(std::move(product));
}


void Warehouse::removeById(int id) {
    auto it = std::find_if(items.begin(), items.end(),
        [id](const std::unique_ptr<Product>& p) { return p->getId() == id; });
    if (it == items.end())
        throw std::out_of_range("Product with such ID not found");
    items.erase(it);
}

void Warehouse::removeAt(size_t index) {
    if (index >= items.size())
        throw std::out_of_range("Index out of range");
    items.erase(items.begin() + static_cast<std::ptrdiff_t>(index));
}


Product* Warehouse::findById(int id) {
    for (auto& p : items)
        if (p->getId() == id) return p.get();
    return nullptr;
}

std::vector<Product*> Warehouse::findByCategory(const std::string& cat) {
    std::vector<Product*> result;
    for (auto& p : items)
        if (p->getCategory() == cat) result.push_back(p.get());
    return result;
}

std::vector<Product*> Warehouse::findByPriceRange(double minPrice, double maxPrice) {
    std::vector<Product*> result;
    for (auto& p : items) {
        double v = p->getPrice().getValue();
        if (v >= minPrice && v <= maxPrice) result.push_back(p.get());
    }
    return result;
}


void Warehouse::printAll() const {
    std::cout << "Warehouse (" << items.size() << "/" << maxSize << "):\n";
    for (const auto& p : items)
        p->printInfo();
}