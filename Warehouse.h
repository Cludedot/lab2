#pragma once
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include <algorithm>
#include "Product.h"

class Warehouse {
public:
    
    class Iterator {
        using BaseIt = std::vector<std::unique_ptr<Product>>::iterator;
        BaseIt it;
    public:
        explicit Iterator(BaseIt i) : it(i) {}
        Product& operator*() const { return **it; }
        Product* operator->() const { return it->get(); }
        Iterator& operator++() { ++it; return *this; }
        Iterator operator++(int) { Iterator tmp = *this; ++it; return tmp; }
        bool operator==(const Iterator& o) const { return it == o.it; }
        bool operator!=(const Iterator& o) const { return it != o.it; }
    };

    class ConstIterator {
        using BaseIt = std::vector<std::unique_ptr<Product>>::const_iterator;
        BaseIt it;
    public:
        explicit ConstIterator(BaseIt i) : it(i) {}
        const Product& operator*() const { return **it; }
        const Product* operator->() const { return it->get(); }
        ConstIterator& operator++() { ++it; return *this; }
        ConstIterator operator++(int) { ConstIterator tmp = *this; ++it; return tmp; }
        bool operator==(const ConstIterator& o) const { return it == o.it; }
        bool operator!=(const ConstIterator& o) const { return it != o.it; }
    };

private:
    std::vector<std::unique_ptr<Product>> items;
    size_t maxSize;

public:
    
    explicit Warehouse(size_t maxSize);
    ~Warehouse() = default;

    Warehouse(const Warehouse& other);
    Warehouse& operator=(const Warehouse& other);

    Warehouse(Warehouse&& other) noexcept;
    Warehouse& operator=(Warehouse&& other) noexcept;

    
    void addProduct(std::unique_ptr<Product> product, bool checkId = true);
    void removeById(int id);
    void removeAt(size_t index);

    
    Product* findById(int id);
    std::vector<Product*> findByCategory(const std::string& cat);
    std::vector<Product*> findByPriceRange(double minPrice, double maxPrice);

    
    size_t size() const { return items.size(); }
    size_t getMaxSize() const { return maxSize; }
    bool empty() const { return items.empty(); }
    const Product& at(size_t idx) const { return *items.at(idx); }

    
    Iterator begin() { return Iterator(items.begin()); }
    Iterator end()   { return Iterator(items.end()); }
    ConstIterator begin() const { return ConstIterator(items.begin()); }
    ConstIterator end()   const { return ConstIterator(items.end()); }

    void printAll() const;
};