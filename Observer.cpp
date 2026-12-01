#include "Observer.h"

std::string statusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::Pending:   return "Pending";
        case OrderStatus::Paid:      return "Paid";
        case OrderStatus::Shipped:   return "Shipped";
        case OrderStatus::Delivered: return "Delivered";
        case OrderStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}

OrderEvent::OrderEvent(int id, OrderStatus oldSt, OrderStatus newSt, const std::string& time)
    : orderId(id), oldStatus(oldSt), newStatus(newSt), timestamp(time) {}

void IObservable::subscribe(IObserver* observer) {
    if (observer != nullptr) {
        observers_.push_back(observer);
    }
}

void IObservable::unsubscribe(IObserver* observer) {
    observers_.erase(
        std::remove(observers_.begin(), observers_.end(), observer),
        observers_.end()
    );
}

void IObservable::notify(const OrderEvent& event) {
    for (IObserver* obs : observers_) {
        if (obs != nullptr) {
            obs->onOrderEvent(event);
        }
    }
}
