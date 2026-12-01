#include "OrderManager.h"
#include "LoggingProxy.h"
#include <stdexcept>

OrderManager::OrderManager(size_t maxActiveOrders)
    : turnover_(0), maxActiveOrders_(maxActiveOrders), nextOrderId_(1) {}

size_t OrderManager::countActiveOrdersForCustomer(const std::string& customer) const {
    size_t count = 0;
    for (const auto& order : orders_) {
        if (order->getCustomer() == customer &&
            order->getStatus() != OrderStatus::Delivered &&
            order->getStatus() != OrderStatus::Cancelled) {
            count++;
        }
    }
    return count;
}

std::shared_ptr<Order> OrderManager::createOrder(const std::string& customer,
                                                 const std::vector<OrderItem>& items,
                                                 const std::string& region) {
    if (countActiveOrdersForCustomer(customer) >= maxActiveOrders_) {
        throw std::runtime_error("Превышен лимит активных заказов для клиента: " + customer);
    }

    auto order = std::make_shared<Order>(nextOrderId_++, customer, region);
    order->subscribe(this);

    for (const auto& item : items) {
        order->addItem(item);
    }

    orders_.push_back(order);
    customers_.insert(customer);
    LoggingProxy::log(LogSource::MANAGER, "Создан заказ #" + std::to_string(order->getId()) + " для клиента " + customer);
    return order;
}

void OrderManager::updateStatus(int orderId, OrderStatus newStatus) {
    auto order = findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    order->setStatus(newStatus);
}

void OrderManager::onOrderEvent(const OrderEvent& event) {
    LoggingProxy::log(LogSource::MANAGER, "Событие заказа #" + std::to_string(event.orderId) +
                      " в " + event.timestamp + " (" + statusToString(event.newStatus) + ")");

    auto order = findOrderById(event.orderId);
    if (!order) return;

    if (event.newStatus == OrderStatus::Paid) {
        if (countedPaidOrders_.find(event.orderId) == countedPaidOrders_.end()) {
            countedPaidOrders_.insert(event.orderId);
            int paidSum = order->getPaidAmount().getValue();
            if (paidSum == 0) {
                paidSum = order->getTotalPrice().getValue() + order->getDeliveryCost().getValue();
            }
            turnover_ = Price(turnover_.getValue() + paidSum);
            LoggingProxy::log(LogSource::MANAGER, "Оборот обновлён: " + std::to_string(turnover_.getValue()) + " руб.");
        }
    } else if (event.newStatus == OrderStatus::Cancelled) {
        LoggingProxy::log(LogSource::MANAGER, "Лимит заказов клиента " + order->getCustomer() + " освобождён");
    }
}

Price OrderManager::getTurnover() const { return turnover_; }
size_t OrderManager::getCustomerCount() const { return customers_.size(); }

size_t OrderManager::getActiveOrdersCount() const {
    size_t count = 0;
    for (const auto& order : orders_) {
        if (order->getStatus() != OrderStatus::Delivered &&
            order->getStatus() != OrderStatus::Cancelled) {
            count++;
        }
    }
    return count;
}

std::shared_ptr<Order> OrderManager::findOrderById(int id) const {
    for (const auto& order : orders_) {
        if (order->getId() == id) return order;
    }
    return nullptr;
}

const std::vector<std::shared_ptr<Order>>& OrderManager::getAllOrders() const {
    return orders_;
}

