#include <iostream>
#include <limits>
#include <string>
#include "Inventory.h"
#include "SearchModule.h"
#include "AuditModule.h"
#include "FileModule.h"

static void printDevices(const std::vector<Device>& list) {
    for (const auto& d : list) {
        std::cout << "[" << d.id << "] " << d.name << " | " << d.department
                  << " | Лет: " << d.yearsInUse
                  << " | Исправен: " << (d.isWorking ? "Да" : "Нет") << "\n";
    }
}

int main() {
    Inventory inv;
    inv.addDevice("Ноутбук Lenovo", "Бухгалтерия", 4, true);
    inv.addDevice("Принтер HP", "Отдел кадров", 7, false);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== InventoCPP ===\n"
                  << "1. Показать все | 2. Поиск | 3. Аудит износа | 4. Сохранить в файл | 0. Выход\n"
                  << "Выбор: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (choice == 1) {
            printDevices(inv.getAll());
        } else if (choice == 2) {
            int sub = 0;
            std::cout << "1. По отделу | 2. Неисправные: ";
            std::cin >> sub;
            if (sub == 1) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::string dept;
                std::cout << "Отдел: ";
                std::getline(std::cin, dept);
                printDevices(SearchModule::findByDepartment(inv.getAll(), dept));
            } else if (sub == 2) {
                printDevices(SearchModule::getBrokenDevices(inv.getAll()));
            }
        } else if (choice == 3) {
            const auto& all = inv.getAll();
            std::cout << "Устройств на списание: "
                      << AuditModule::countForWriteOff(all) << "\n";
            for (const auto& d : all) {
                if (AuditModule::needsReplacement(d)) {
                    std::cout << "  - [" << d.id << "] " << d.name
                              << " (" << d.department << ")\n";
                }
            }
        } else if (choice == 4) {
            std::string filename;
            std::cout << "Имя файла: ";
            std::cin >> filename;
            if (FileModule::saveToFile(inv.getAll(), filename)) {
                std::cout << "Сохранено в " << filename << "\n";
            } else {
                std::cout << "Ошибка открытия файла.\n";
            }
        }
    }
    return 0;
}
