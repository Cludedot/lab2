#pragma once
#include <string>
#include <memory>
#include "Price.h"

class Order; // forward

class Delivery {
public:
    virtual ~Delivery() = default;

    // Стоимость доставки. Не меняет заказ. Бросает DeliveryUnavailable при недоступности.
    virtual Price getCost(const Order& order) const = 0;

    // Доступность (без побочных эффектов).
    virtual bool isAvailable(const Order& order) const = 0;

    // Оценка срока — строка, единая для всех стратегий.
    virtual std::string getEstimatedTime() const = 0;

    // Имя способа — для ключа кеша и логов.
    virtual std::string getName() const = 0;
};

class DeliveryUnavailable : public std::runtime_error {
public:
    explicit DeliveryUnavailable(const std::string& msg)
        : std::runtime_error(msg) {}
};