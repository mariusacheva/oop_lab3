#ifndef ORDER_MANAGER_H
#define ORDER_MANAGER_H

#include <vector>
#include <set>
#include <string>
#include <memory>
#include "Order.h"
#include "Observer.h"

class OrderManager : public IObserver {
private:
    std::vector<std::shared_ptr<Order>> orders_;
    std::set<std::string> customers_;
    Price turnover_;
    size_t maxActiveOrders_;
    int nextOrderId_;
    std::set<int> countedPaidOrders_;

    size_t countActiveOrdersForCustomer(const std::string& customer) const;

public:
    OrderManager(size_t maxActiveOrders = 5);

    std::shared_ptr<Order> createOrder(const std::string& customer,
                                       const std::vector<OrderItem>& items = {},
                                       const std::string& region = "Россия");

    void updateStatus(int orderId, OrderStatus newStatus);
    void onOrderEvent(const OrderEvent& event) override;

    Price getTurnover() const;
    size_t getCustomerCount() const;
    size_t getActiveOrdersCount() const;
    std::shared_ptr<Order> findOrderById(int id) const;
    const std::vector<std::shared_ptr<Order>>& getAllOrders() const;
};

#endif
