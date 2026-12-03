#pragma once
#include <vector>
#include <memory>
#include <string>
#include <optional>
#include "OrderLine.h"
#include "Delivery.h"
#include "DiscountStrategy.h"
#include "OrderObserver.h"
#include "Price.h"

class Order {
public:
    enum class Status { Pending, Paid, Shipped, Delivered, Cancelled };

private:
    int id;
    std::string customer;
    std::string region;
    std::vector<OrderLine> lines;
    Status status = Status::Pending;

    std::shared_ptr<Delivery> delivery;    
    Price fixedDeliveryCost{0.0};

    std::vector<std::unique_ptr<DiscountStrategy>> discounts;
    
    std::vector<DiscountResult> appliedResults;

    Price fixedPaidAmount{0.0};            
    bool paid = false;

    std::vector<OrderObserver*> observers;

    
    double computeDeliveryRaw() const { return fixedDeliveryCost.getValue(); }
    double computeGoodsDiscounts() const;
    double computeDeliveryDiscounts() const;
    double computeCashback() const;

public:
    Order(int id, std::string customer, std::string region = "default")
        : id(id), customer(std::move(customer)), region(std::move(region)) {}

   
    void subscribe(OrderObserver* o) { observers.push_back(o); }
    void unsubscribe(OrderObserver* o);
    void notifyStatus(Status oldS, Status newS);

    
    void addLine(const OrderLine& line);
    void removeLine(int productId);

    
    void setDelivery(std::shared_ptr<Delivery> d, Price cost);
    std::shared_ptr<Delivery> getDelivery() const { return delivery; }

   
    void applyDiscounts();

     void addDiscount(std::unique_ptr<DiscountStrategy> d) {
        discounts.push_back(std::move(d));
        appliedResults.clear();
    }

   
    Status getStatus() const { return status; }
    void pay();
    void ship();
    void deliver();
    void cancel();

    
    int getId() const { return id; }
    const std::string& getCustomer() const { return customer; }
    const std::string& getRegion() const { return region; }
    const std::vector<OrderLine>& getLines() const { return lines; }

    Weight getTotalWeight() const;
    Price getGoodsSubtotal() const;       
    Price getGoodsAfterDiscounts() const; 
    Price getDeliveryCost() const;        
    Price getTotal() const;               
    Price getCashback() const;
    const std::vector<DiscountResult>& getAppliedResults() const { return appliedResults; }
    bool isPaid() const { return paid; }
    Price getPaidAmount() const { return fixedPaidAmount; }

    
    std::vector<OrderLine> snapshotLines() const { return lines; }
};