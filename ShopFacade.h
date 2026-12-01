#ifndef SHOP_FACADE_H
#define SHOP_FACADE_H

#include <string>
#include <vector>
#include "ShopMediator.h"

class ShopFacade {
private:
    ShopMediator mediator_;

public:
    ShopFacade(size_t mainCapacity = 50, size_t secondaryCapacity = 30, size_t maxOrdersPerCustomer = 3);

    int addProduct(const std::string& category, const std::string& name, int price, int quantity, double weight);
    void changePrice(int productId, int newPrice);
    void changeQuantity(int productId, int delta);
    void removeProduct(int productId);
    void transferProduct(int productId);
    void printWarehouse(bool secondary = false) const;
    void searchProductsByCategory(const std::string& category) const;
    void searchProductsByMaxPrice(int maxPrice) const;

    int createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& items, const std::string& region = "Россия");
    void addItemToOrder(int orderId, int productId, int quantity);
    void removeItemFromOrder(int orderId, int productId);
    void applyPercentDiscount(int orderId, double percent);
    void applyCashbackDiscount(int orderId, double percent);
    void applyFreeDelivery(int orderId);
    void applyGiftDiscount(int orderId, const std::string& giftName);
    void selectDelivery(int orderId, const std::string& deliveryType, const std::string& allowedRegion = "Россия");

    void payOrder(int orderId);
    void shipOrder(int orderId);
    void deliverOrder(int orderId);
    void cancelOrder(int orderId);

    void printOrder(int orderId) const;
    void printAllOrders() const;
    void printStats() const;

    const Warehouse& getMainWarehouse() const { return mediator_.getMainWarehouse(); }
    const Warehouse& getSecondaryWarehouse() const { return mediator_.getSecondaryWarehouse(); }
    const OrderManager& getOrderManager() const { return mediator_.getOrderManager(); }

};

#endif
