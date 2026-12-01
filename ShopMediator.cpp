#include "ShopMediator.h"
#include "LoggingProxy.h"
#include <stdexcept>

ShopMediator::ShopMediator(size_t mainCapacity, size_t secondaryCapacity, size_t maxOrdersPerCustomer)
    : mainWarehouse_(mainCapacity), secondaryWarehouse_(secondaryCapacity), orderManager_(maxOrdersPerCustomer) {}

std::unique_ptr<ProductFactory> ShopMediator::getFactoryByCategory(const std::string& category) const {
    if (category == "smartphone") return std::make_unique<SmartphoneFactory>();
    if (category == "laptop")     return std::make_unique<LaptopFactory>();
    if (category == "tshirt")     return std::make_unique<TShirtFactory>();
    if (category == "jacket")     return std::make_unique<JacketFactory>();
    if (category == "milk")       return std::make_unique<MilkFactory>();
    if (category == "bread")      return std::make_unique<BreadFactory>();
    throw std::invalid_argument("Неизвестный тип товара: " + category);
}

int ShopMediator::addProductToWarehouse(const std::string& category, const std::string& name, int price, int quantity, double weight) {
    auto factory = getFactoryByCategory(category);
    auto product = factory->createProduct(0, name, price, quantity, weight);
    int id = product->getId();
    mainWarehouse_.addProduct(std::move(product));
    LoggingProxy::log(LogSource::MANAGER, "На склад добавлен товар [ID " + std::to_string(id) + "] " + name);
    return id;
}

void ShopMediator::changeProductPrice(int productId, int newPrice) {
    Product* p = mainWarehouse_.findById(productId);
    if (!p) throw std::runtime_error("Товар не найден на складе!");
    p->setPrice(Price(newPrice));
    LoggingProxy::log(LogSource::MANAGER, "Цена товара [ID " + std::to_string(productId) + "] изменена на " + std::to_string(newPrice) + " руб.");
}

void ShopMediator::changeProductQuantity(int productId, int delta) {
    mainWarehouse_.changeProductQuantity(productId, delta);
    LoggingProxy::log(LogSource::MANAGER, "Количество товара [ID " + std::to_string(productId) + "] изменено на " + std::to_string(delta));
}

void ShopMediator::removeProduct(int productId) {
    mainWarehouse_.removeById(productId);
    LoggingProxy::log(LogSource::MANAGER, "Товар [ID " + std::to_string(productId) + "] удалён со склада");
}

void ShopMediator::transferProductToSecondary(int productId) {
    Product* p = mainWarehouse_.findById(productId);
    if (!p) throw std::runtime_error("Товар не найден на основном складе!");
    p->transferTo(secondaryWarehouse_);
    LoggingProxy::log(LogSource::MANAGER, "Товар [ID " + std::to_string(productId) + "] скопирован на резервный склад");
}

const Warehouse& ShopMediator::getMainWarehouse() const { return mainWarehouse_; }
const Warehouse& ShopMediator::getSecondaryWarehouse() const { return secondaryWarehouse_; }

int ShopMediator::createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& itemsReq, const std::string& region) {
    if (itemsReq.empty()) {
        throw std::invalid_argument("Нельзя создать пустой заказ!");
    }

    std::vector<OrderItem> orderItems;
    std::vector<std::pair<int, int>> reservedNow;

    try {
        for (const auto& req : itemsReq) {
            int prodId = req.first;
            int qty = req.second;
            Product* p = mainWarehouse_.findById(prodId);
            if (!p) throw std::runtime_error("Товар с ID " + std::to_string(prodId) + " не найден!");

            mainWarehouse_.reserveProduct(prodId, qty);
            reservedNow.push_back({prodId, qty});

            orderItems.emplace_back(p->getId(), p->getName(), p->getPrice(), Quantity(qty), p->getWeight());
        }

        auto order = orderManager_.createOrder(customer, orderItems, region);
        return order->getId();
    } catch (...) {
        for (const auto& r : reservedNow) {
            mainWarehouse_.releaseReserve(r.first, r.second);
        }
        throw;
    }
}

void ShopMediator::addItemToOrder(int orderId, int productId, int quantity) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Pending) {
        throw std::runtime_error("Изменять состав можно только у заказа в статусе Pending!");
    }

    Product* p = mainWarehouse_.findById(productId);
    if (!p) throw std::runtime_error("Товар не найден на складе!");

    mainWarehouse_.reserveProduct(productId, quantity);
    try {
        order->addItem(OrderItem(p->getId(), p->getName(), p->getPrice(), Quantity(quantity), p->getWeight()));
    } catch (...) {
        mainWarehouse_.releaseReserve(productId, quantity);
        throw;
    }
}

void ShopMediator::removeItemFromOrder(int orderId, int productId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Pending) {
        throw std::runtime_error("Удалять товары можно только у заказа в статусе Pending!");
    }

    int qtyToRelease = 0;
    for (const auto& item : order->getItems()) {
        if (item.productId == productId) {
            qtyToRelease += item.quantity.getValue();
        }
    }
    if (qtyToRelease == 0) throw std::runtime_error("Такого товара нет в заказе!");

    order->removeItem(productId);
    mainWarehouse_.releaseReserve(productId, qtyToRelease);
}

void ShopMediator::applyDiscountToOrder(int orderId, const Discount& discount) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Pending) {
        throw std::runtime_error("Скидку можно применить только до оплаты!");
    }
    order->applyDiscount(discount);
}

void ShopMediator::setOrderDelivery(int orderId, const std::string& deliveryType, const std::string& allowedRegion) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Pending) {
        throw std::runtime_error("Доставку можно выбрать только до оплаты!");
    }

    std::shared_ptr<Delivery> baseDelivery;
    if (deliveryType == "courier")     baseDelivery = std::make_shared<CourierDelivery>();
    else if (deliveryType == "pickup") baseDelivery = std::make_shared<PickupDelivery>();
    else if (deliveryType == "post")   baseDelivery = std::make_shared<PostDelivery>();
    else throw std::invalid_argument("Неизвестный способ доставки: " + deliveryType);

    auto proxy = std::make_shared<DeliveryProxy>(baseDelivery, allowedRegion);
    proxy << *order;
}

void ShopMediator::payOrder(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Pending) {
        throw std::runtime_error("Оплатить можно только заказ в статусе Pending!");
    }
    if (!order->getDelivery()) {
        throw std::runtime_error("Сначала выберите способ доставки!");
    }
    order->markPaid();
}

void ShopMediator::shipOrder(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Paid) {
        throw std::runtime_error("Отправить можно только оплаченный заказ (Paid)!");
    }
        
    if (!order->getDelivery() || !order->getDelivery()->isAvailable(*order)) {
        throw std::runtime_error("Выбранный способ доставки недоступен для данного заказа!");
    }

    for (const auto& item : order->getItems()) {
        if (item.productId > 0) {
            mainWarehouse_.commitReserve(item.productId, item.quantity.getValue());
        }
    }
    orderManager_.updateStatus(orderId, OrderStatus::Shipped);
}

void ShopMediator::deliverOrder(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    if (order->getStatus() != OrderStatus::Shipped) {
        throw std::runtime_error("Доставить можно только отправленный заказ (Shipped)!");
    }
    orderManager_.updateStatus(orderId, OrderStatus::Delivered);
}

void ShopMediator::cancelOrder(int orderId) {
    auto order = orderManager_.findOrderById(orderId);
    if (!order) throw std::runtime_error("Заказ не найден!");
    OrderStatus st = order->getStatus();

    if (st == OrderStatus::Delivered || st == OrderStatus::Cancelled) {
        throw std::runtime_error("Заказ уже завершён или отменён!");
    }
    if (st == OrderStatus::Shipped) {
        throw std::runtime_error("Нельзя отменить уже отправленный заказ!");
    }

    for (const auto& item : order->getItems()) {
        if (item.productId > 0) {
            mainWarehouse_.releaseReserve(item.productId, item.quantity.getValue());
        }
    }
    orderManager_.updateStatus(orderId, OrderStatus::Cancelled);
}

std::shared_ptr<Order> ShopMediator::getOrder(int orderId) const {
    return orderManager_.findOrderById(orderId);
}

const OrderManager& ShopMediator::getOrderManager() const {
    return orderManager_;
}
