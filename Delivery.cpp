#include "Delivery.h"
#include "Order.h"
#include "LoggingProxy.h"
#include <stdexcept>

double CourierDelivery::getCost(const Order& order) const { return 500.0; }
std::string CourierDelivery::getEstimatedTime() const { return "1-2 дня"; }
bool CourierDelivery::isAvailable(const Order& order) const { return order.getTotalWeight() <= 20.0; }
std::string CourierDelivery::getName() const { return "Курьер"; }

double PickupDelivery::getCost(const Order& order) const { return 0.0; }
std::string PickupDelivery::getEstimatedTime() const { return "1-3 дня"; }
bool PickupDelivery::isAvailable(const Order& order) const { return true; }
std::string PickupDelivery::getName() const { return "Самовывоз"; }

double PostDelivery::getCost(const Order& order) const { return 200.0; }
std::string PostDelivery::getEstimatedTime() const { return "5-10 дней"; }
bool PostDelivery::isAvailable(const Order& order) const { return order.getTotalWeight() <= 10.0; }
std::string PostDelivery::getName() const { return "Почта"; }

DeliveryProxy::DeliveryProxy(std::shared_ptr<Delivery> realDelivery, const std::string& allowedRegion)
    : realDelivery_(realDelivery), allowedRegion_(allowedRegion) {
    if (!realDelivery_) throw std::invalid_argument("Способ доставки не задан!");
}

bool DeliveryProxy::isAvailable(const Order& order) const {
    LoggingProxy::log(LogSource::DELIVERY, "Проверка доступности '" + realDelivery_->getName() + "' для заказа #" + std::to_string(order.getId()));
    if (order.getRegion() != allowedRegion_) {
        LoggingProxy::log(LogSource::DELIVERY, "Отказ: регион '" + order.getRegion() + "' не поддерживается");
        return false;
    }
    if (!realDelivery_->isAvailable(order)) {
        LoggingProxy::log(LogSource::DELIVERY, "Отказ: превышен допустимый вес заказа");
        return false;
    }
    return true;
}

double DeliveryProxy::getCost(const Order& order) const {
    std::string cacheKey = std::to_string(order.getId()) + "_" +
                           std::to_string(order.getItems().size()) + "_" +
                           std::to_string(order.getTotalWeight());

    auto it = costCache_.find(cacheKey);
    if (it != costCache_.end()) {
        LoggingProxy::log(LogSource::DELIVERY, "Стоимость взята из кэша: " + std::to_string(it->second));
        return it->second;
    }

    if (!isAvailable(order)) {
        throw std::runtime_error("Выбранный способ доставки недоступен!");
    }

    double cost = realDelivery_->getCost(order);
    costCache_[cacheKey] = cost;
    LoggingProxy::log(LogSource::DELIVERY, "Рассчитана стоимость доставки: " + std::to_string(cost));
    return cost;
}

std::string DeliveryProxy::getEstimatedTime() const { return realDelivery_->getEstimatedTime(); }
std::string DeliveryProxy::getName() const { return realDelivery_->getName() + " (Proxy)"; }

