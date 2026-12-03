#include <iostream>
#include <memory>
#include "Warehouse.h"
#include "ElectronicsFactory.h"
#include "ClothingFactory.h"
#include "FoodFactory.h"
#include "OrderManager.h"
#include "CourierDelivery.h"
#include "PickupDelivery.h"
#include "PostDelivery.h"
#include "DeliveryProxy.h"
#include "PercentDiscount.h"
#include "Cashback.h"
#include "FreeDelivery.h"
#include "Gift.h"
#ifdef _WIN32
#include <windows.h>
#endif

static int nextProductId = 1000;
static int genPid() { return nextProductId++; }

int main() {

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    try {
        
        ElectronicsFactory phoneF(ElectronicsFactory::Type::Smartphone);
        ElectronicsFactory laptopF(ElectronicsFactory::Type::Laptop);
        FoodFactory milkF(FoodFactory::Type::Milk);

        auto phone  = phoneF.createProduct(genPid(), "Galaxy S24", 799.0, 10, 0.18);
        auto laptop = laptopF.createProduct(genPid(), "MacBook Air", 1299.0, 3, 1.24);
        auto milk   = milkF.createProduct(genPid(), "Milk 1L", 1.5, 100, 1.0);

        
        OrderManager mgr;

        std::cout << "Создание заказа + процентная акция:\n";
        Order* o1 = mgr.createOrder("alice");
        o1->addLine(OrderLine(phone->getId(), phone->getName(),
                              phone->getQuantity().getValue() > 0 ? 1 : 0,
                              phone->getPrice(), phone->getWeight()));
        o1->addLine(OrderLine(laptop->getId(), laptop->getName(), 1,
                              laptop->getPrice(), laptop->getWeight()));
        o1->addDiscount(std::make_unique<PercentDiscount>(10.0));
        o1->applyDiscounts();
        std::cout << "Goods subtotal: " << o1->getGoodsSubtotal().getValue() << "\n";
        std::cout << "After 10%: "     << o1->getGoodsAfterDiscounts().getValue() << "\n";

        std::cout << "\nДоставка через Proxy:\n";
        auto logger = [](const std::string& s){ std::cout << "  [log] " << s << "\n"; };

        
        DeliveryProxy courier(
            std::make_unique<CourierDelivery>(), logger);
        Price cost = courier.getCost(*o1);       
        std::cout << "Courier cost: " << cost.getValue() << "\n";
        courier.getCost(*o1);                    
        o1->setDelivery(std::make_shared<CourierDelivery>(), cost);

        
        DeliveryProxy post(std::make_unique<PostDelivery>(), logger);
        std::cout << "Post cost: " << post.getCost(*o1).getValue() << "\n";

        
        Order heavy(999, "bob");
        heavy.addLine(OrderLine(laptop->getId(), laptop->getName(), 10,
                                laptop->getPrice(), laptop->getWeight())); 
        DeliveryProxy post2(std::make_unique<PostDelivery>(), logger);
        try {
            post2.getCost(heavy); 
        } catch (const DeliveryUnavailable& e) {
            std::cout << "  rejected: " << e.what() << "\n";
        }

        std::cout << "\nObserver + оплата + статистика:\n";
        o1->pay();
        std::cout << "Paid amount: " << o1->getPaidAmount().getValue() << "\n";
        std::cout << "Turnover: " << mgr.getTurnover().getValue() << "\n";
        try { o1->pay(); } catch (const std::exception& e) {
            std::cout << "  повтор оплаты: " << e.what() << "\n";
        }
        std::cout << "Turnover после повтора: " << mgr.getTurnover().getValue() << "\n";

        std::cout << "\nЧетыре акции:\n";
        Order* o2 = mgr.createOrder("carol");
        o2->addLine(OrderLine(milk->getId(), milk->getName(), 10,
                              milk->getPrice(), milk->getWeight()));
        o2->setDelivery(std::make_shared<PostDelivery>(), Price(200.0));

        o2->addDiscount(std::make_unique<Cashback>(5.0));
        o2->addDiscount(std::make_unique<FreeDelivery>());
        o2->addDiscount(std::make_unique<Gift>("Sticker"));
        o2->applyDiscounts();
        std::cout << "Goods after discounts: " << o2->getGoodsAfterDiscounts().getValue() << "\n";
        std::cout << "Delivery (после FreeDelivery): " << o2->getDeliveryCost().getValue() << "\n";
        std::cout << "Cashback: " << o2->getCashback().getValue() << "\n";
        for (auto& r : o2->getAppliedResults())
            std::cout << "  - " << r.description << "\n";

        std::cout << "\nОтмена и освобождение лимита:\n";
        Order* o3 = mgr.createOrder("dave");
        o3->addLine(OrderLine(milk->getId(), milk->getName(), 1,
                              milk->getPrice(), milk->getWeight()));
        std::cout << "Active dave: " << mgr.getActiveCount("dave") << "\n";
        o3->cancel();
        std::cout << "Active dave после отмены: " << mgr.getActiveCount("dave") << "\n";

        std::cout << "\nИтог статистики:\n";
        std::cout << "GrossTurnover: " << mgr.getGrossTurnover().getValue() << "\n";
        std::cout << "Refunds: "       << mgr.getRefunds().getValue() << "\n";
        std::cout << "Turnover: "      << mgr.getTurnover().getValue() << "\n";
        std::cout << "Unique customers: " << mgr.getUniqueCustomers() << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}