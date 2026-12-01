#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <vector>
#include <algorithm>

enum class OrderStatus {
    Pending,
    Paid,
    Shipped,
    Delivered,
    Cancelled
};

std::string statusToString(OrderStatus status);

struct OrderEvent {
    int orderId;
    OrderStatus oldStatus;
    OrderStatus newStatus;
    std::string timestamp;

    OrderEvent(int id, OrderStatus oldSt, OrderStatus newSt, const std::string& time);
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onOrderEvent(const OrderEvent& event) = 0;
};

class IObservable {
protected:
    std::vector<IObserver*> observers_;

public:
    virtual ~IObservable() = default;
    void subscribe(IObserver* observer);
    void unsubscribe(IObserver* observer);
    void notify(const OrderEvent& event);
};

#endif
