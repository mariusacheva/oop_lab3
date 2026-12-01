#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include "ShopFacade.h"
#include "CommandHandlers.h"

bool runCmd(ShopFacade& shop, const CommandParser& parser, const std::string& line, bool echo = true) {
    if (echo) {
        std::cout << "> " << line << "\n";
    }
    try {
        auto cmd = parser.parse(line);
        if (cmd) {
            cmd->execute(shop);
        }
        return true;
    } catch (const std::exception& e) {
        if (echo) {
            std::cout << "Перехвачено исключение: " << e.what() << "\n";
        }
        return false;
    }
}

void runScenarios() {
    std::cout << "Демонстрационные сценарии и проверка целостности системы\n\n";

    ShopFacade shop(20, 10, 2);
    CommandParser parser;

    std::cout << "Сценарий 1: Инициализация склада через фабрики и перемещение товара\n";
    assert(runCmd(shop, parser, "add_product smartphone iPhone_15 90000 5 0.2"));
    assert(runCmd(shop, parser, "add_product laptop MacBook_Pro 180000 3 1.6"));
    assert(runCmd(shop, parser, "add_product tshirt Худи_Nike 3500 10 0.4"));
    assert(runCmd(shop, parser, "add_product milk Молоко_Простоквашино 90 20 1.0"));
    assert(runCmd(shop, parser, "warehouse"));
    assert(runCmd(shop, parser, "transfer_product 4"));
    assert(runCmd(shop, parser, "warehouse secondary"));
    std::cout << "\n";

    std::cout << "Сценарий 2: Создание заказа, резервирование, скидки и полный цикл доставки\n";
    assert(runCmd(shop, parser, "create_order Мария Россия 1:2 3:1"));
    assert(shop.getMainWarehouse().getReservedQuantity(1) == 2);
    assert(shop.getMainWarehouse().getAvailableQuantity(1) == 3);

    assert(runCmd(shop, parser, "discount 1 percent 10"));
    assert(runCmd(shop, parser, "discount 1 cashback 5"));
    assert(runCmd(shop, parser, "delivery 1 courier Россия"));
    assert(runCmd(shop, parser, "order 1"));

    assert(runCmd(shop, parser, "pay 1"));
    assert(!runCmd(shop, parser, "pay 1"));
    assert(shop.getOrderManager().getTurnover().getValue() == 165650);

    assert(runCmd(shop, parser, "ship 1"));
    assert(shop.getMainWarehouse().getReservedQuantity(1) == 0);
    assert(shop.getMainWarehouse().findById(1)->getQuantity().getValue() == 3);

    assert(runCmd(shop, parser, "deliver 1"));
    assert(shop.getOrderManager().getActiveOrdersCount() == 0);
    std::cout << "\n";

    std::cout << "Сценарий 3: Отмена заказа до отправки и возврат резерва на склад\n";
    assert(runCmd(shop, parser, "create_order Михаил Россия 2:1"));
    assert(shop.getMainWarehouse().getReservedQuantity(2) == 1);
    assert(runCmd(shop, parser, "delivery 2 post Россия"));
    assert(runCmd(shop, parser, "discount 2 freedelivery"));
    assert(runCmd(shop, parser, "discount 2 gift Чехол_для_ноутбука"));

    assert(runCmd(shop, parser, "cancel 2"));
    assert(shop.getMainWarehouse().getReservedQuantity(2) == 0);
    assert(shop.getMainWarehouse().getAvailableQuantity(2) == 3);
    assert(!runCmd(shop, parser, "cancel 2"));
    std::cout << "\n";

    std::cout << "Сценарий 4: Атомарность создания заказа при нехватке одной из позиций\n";
    assert(!runCmd(shop, parser, "create_order Анна Россия 1:1 2:50"));
    assert(shop.getMainWarehouse().getReservedQuantity(1) == 0);
    assert(shop.getMainWarehouse().getAvailableQuantity(1) == 3);
    std::cout << "\n";

    std::cout << "Сценарий 5: Независимость цены в заказе от изменений в каталоге и защита резерва\n";
    assert(runCmd(shop, parser, "create_order Мария Россия 3:2"));
    auto order3 = shop.getOrderManager().findOrderById(3);
    int fixedSum = order3->getTotalPrice().getValue();
    assert(fixedSum == 7000);

    assert(runCmd(shop, parser, "set_price 3 5000"));
    assert(order3->getTotalPrice().getValue() == fixedSum);
    assert(!runCmd(shop, parser, "remove_product 3"));

    assert(runCmd(shop, parser, "delivery 3 pickup Россия"));
    assert(runCmd(shop, parser, "pay 3"));
    assert(runCmd(shop, parser, "ship 3"));
    assert(!runCmd(shop, parser, "cancel 3"));
    std::cout << "\n";

    std::cout << "Сценарий 6: Проверка ограничений доставки (регион и вес) и некорректных команд\n";
    assert(runCmd(shop, parser, "create_order Иван Беларусь 4:2"));
    assert(!runCmd(shop, parser, "delivery 4 courier Россия"));
    assert(runCmd(shop, parser, "cancel 4"));

    assert(runCmd(shop, parser, "create_order Иван Россия 4:15"));
    assert(!runCmd(shop, parser, "delivery 5 post Россия"));
    assert(runCmd(shop, parser, "cancel 5"));

    assert(!runCmd(shop, parser, "create_order Иван Россия 999:1"));
    assert(!runCmd(shop, parser, "pay 999"));
    assert(!runCmd(shop, parser, "unknown_cmd 123"));
    assert(!runCmd(shop, parser, "pay abc"));
    std::cout << "\n";

    std::cout << "Сценарий 7: Итоговая статистика и список заказов\n";
    assert(runCmd(shop, parser, "orders"));
    assert(runCmd(shop, parser, "stats"));
    std::cout << "Все автоматические сценарии и проверки целостности успешно пройдены!\n\n";
}

void runConsole() {
    std::cout << "Интерактивный режим управления магазином (введите 'help' для справки или 'exit' для выхода)\n";

    ShopFacade shop(50, 30, 5);
    CommandParser parser;

    runCmd(shop, parser, "add_product smartphone iPhone_15 90000 10 0.2", false);
    runCmd(shop, parser, "add_product laptop MacBook_Pro 180000 5 1.6", false);
    runCmd(shop, parser, "add_product tshirt Худи_Nike 3500 20 0.4", false);
    runCmd(shop, parser, "add_product milk Молоко_Простоквашино 90 30 1.0", false);

    runCmd(shop, parser, "help", true);

    std::string line;
    while (true) {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit" || line == "quit") {
            std::cout << "Работа программы завершена.\n";
            break;
        }
        if (line.empty()) continue;
        runCmd(shop, parser, line, true);
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    runScenarios();
    runConsole();

    return 0;
}
