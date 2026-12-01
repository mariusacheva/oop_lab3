#include "ShopFacade.h"
#include <iostream>

ShopFacade::ShopFacade(size_t mainCapacity, size_t secondaryCapacity, size_t maxOrdersPerCustomer)
    : mediator_(mainCapacity, secondaryCapacity, maxOrdersPerCustomer) {}

int ShopFacade::addProduct(const std::string& category, const std::string& name, int price, int quantity, double weight) {
    return mediator_.addProductToWarehouse(category, name, price, quantity, weight);
}

void ShopFacade::changePrice(int productId, int newPrice) {
    mediator_.changeProductPrice(productId, newPrice);
}

void ShopFacade::changeQuantity(int productId, int delta) {
    mediator_.changeProductQuantity(productId, delta);
}

void ShopFacade::removeProduct(int productId) {
    mediator_.removeProduct(productId);
}

void ShopFacade::transferProduct(int productId) {
    mediator_.transferProductToSecondary(productId);
}

void ShopFacade::printWarehouse(bool secondary) const {
    const Warehouse& wh = secondary ? mediator_.getSecondaryWarehouse() : mediator_.getMainWarehouse();
    std::cout << (secondary ? "Резервный склад\n" : "Основной склад\n");
    bool empty = true;
    for (auto it = wh.begin(); it != wh.end(); ++it) {
        empty = false;
        const Product* p = *it;
        int reserved = wh.getReservedQuantity(p->getId());
        int avail = wh.getAvailableQuantity(p->getId());
        std::cout << "ID: " << p->getId()
                  << " | " << p->getName()
                  << " (" << p->getCategory() << ")"
                  << " | Цена: " << p->getPrice().getValue() << " руб."
                  << " | Всего: " << p->getQuantity().getValue()
                  << " (Резерв: " << reserved << ", Доступно: " << avail << ")"
                  << " | Вес: " << p->getWeight().getValue() << " кг\n";
    }
    if (empty) std::cout << "Склад пуст.\n";
}

void ShopFacade::searchProductsByCategory(const std::string& category) const {
    auto list = mediator_.getMainWarehouse().findByCategory(category);
    std::cout << "Товары категории '" << category << "':\n";
    if (list.empty()) {
        std::cout << "  Ничего не найдено.\n";
        return;
    }
    for (const auto* p : list) {
        std::cout << "  [ID " << p->getId() << "] " << p->getName()
                  << " - " << p->getPrice().getValue() << " руб.\n";
    }
}

void ShopFacade::searchProductsByMaxPrice(int maxPrice) const {
    auto list = mediator_.getMainWarehouse().findByPrice(Price(maxPrice));
    std::cout << "Товары до " << maxPrice << " руб.:\n";
    if (list.empty()) {
        std::cout << "  Ничего не найдено.\n";
        return;
    }
    for (const auto* p : list) {
        std::cout << "  [ID " << p->getId() << "] " << p->getName()
                  << " - " << p->getPrice().getValue() << " руб.\n";
    }
}

int ShopFacade::createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& items, const std::string& region) {
    return mediator_.createOrder(customer, items, region);
}

void ShopFacade::addItemToOrder(int orderId, int productId, int quantity) {
    mediator_.addItemToOrder(orderId, productId, quantity);
}

void ShopFacade::removeItemFromOrder(int orderId, int productId) {
    mediator_.removeItemFromOrder(orderId, productId);
}

void ShopFacade::applyPercentDiscount(int orderId, double percent) {
    mediator_.applyDiscountToOrder(orderId, PercentDiscount(percent));
}

void ShopFacade::applyCashbackDiscount(int orderId, double percent) {
    mediator_.applyDiscountToOrder(orderId, CashbackDiscount(percent));
}

void ShopFacade::applyFreeDelivery(int orderId) {
    mediator_.applyDiscountToOrder(orderId, FreeDeliveryDiscount());
}

void ShopFacade::applyGiftDiscount(int orderId, const std::string& giftName) {
    mediator_.applyDiscountToOrder(orderId, GiftDiscount(giftName));
}

void ShopFacade::selectDelivery(int orderId, const std::string& deliveryType, const std::string& allowedRegion) {
    mediator_.setOrderDelivery(orderId, deliveryType, allowedRegion);
}

void ShopFacade::payOrder(int orderId) {
    mediator_.payOrder(orderId);
}

void ShopFacade::shipOrder(int orderId) {
    mediator_.shipOrder(orderId);
}

void ShopFacade::deliverOrder(int orderId) {
    mediator_.deliverOrder(orderId);
}

void ShopFacade::cancelOrder(int orderId) {
    mediator_.cancelOrder(orderId);
}

void ShopFacade::printOrder(int orderId) const {
    auto order = mediator_.getOrder(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    std::cout << *order;
}

void ShopFacade::printAllOrders() const {
    const auto& orders = mediator_.getOrderManager().getAllOrders();
    std::cout << "Список заказов\n";
    if (orders.empty()) {
        std::cout << "Заказов пока нет.\n";
        return;
    }
    for (const auto& o : orders) {
        std::cout << *o << "\n";
    }
}

void ShopFacade::printStats() const {
    const auto& mgr = mediator_.getOrderManager();
    std::cout << " Статистика магазина\n"
              << "Уникальных клиентов: " << mgr.getCustomerCount() << "\n"
              << "Активных заказов: " << mgr.getActiveOrdersCount() << "\n"
              << "Общий оборот: " << mgr.getTurnover().getValue() << " руб.\n";
}
