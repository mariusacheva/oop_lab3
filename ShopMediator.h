#ifndef SHOP_MEDIATOR_H
#define SHOP_MEDIATOR_H

#include <string>
#include <vector>
#include <memory>
#include "Warehouse.h"
#include "OrderManager.h"
#include "Factories.h"

class ShopMediator {
private:
    Warehouse mainWarehouse_;
    Warehouse secondaryWarehouse_;
    OrderManager orderManager_;

    std::unique_ptr<ProductFactory> getFactoryByCategory(const std::string& category) const;

public:
    ShopMediator(size_t mainCapacity = 50, size_t secondaryCapacity = 30, size_t maxOrdersPerCustomer = 3);

    int addProductToWarehouse(const std::string& category, const std::string& name, int price, int quantity, double weight);
    void changeProductPrice(int productId, int newPrice);
    void changeProductQuantity(int productId, int delta);
    void removeProduct(int productId);
    void transferProductToSecondary(int productId);

    const Warehouse& getMainWarehouse() const;
    const Warehouse& getSecondaryWarehouse() const;

    int createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& itemsReq, const std::string& region = "Россия");
    void addItemToOrder(int orderId, int productId, int quantity);
    void removeItemFromOrder(int orderId, int productId);
    void applyDiscountToOrder(int orderId, const Discount& discount);
    void setOrderDelivery(int orderId, const std::string& deliveryType, const std::string& allowedRegion = "Россия");
    void payOrder(int orderId);
    void shipOrder(int orderId);
    void deliverOrder(int orderId);
    void cancelOrder(int orderId);

    std::shared_ptr<Order> getOrder(int orderId) const;
    const OrderManager& getOrderManager() const;
};

#endif
