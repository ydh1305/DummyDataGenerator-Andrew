#include "DummyDataGenerator.h"
#include "JsonDB.h"

#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
#define NOMINMAX   // prevent windows.h from defining min/max macros
#include <windows.h>
#endif

namespace {

constexpr const char* kDbPath = "data/db.json";

void SetupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void PrintHeader() {
    std::cout << "\n";
    std::cout << "+======================================+\n";
    std::cout << "|     Dummy Data Generator v1.0        |\n";
    std::cout << "|  JSON File Database / C++17 / PoC   |\n";
    std::cout << "+======================================+\n\n";
}

void PrintMenu() {
    std::cout << "+--------------------------------------+\n";
    std::cout << "|            Main Menu                 |\n";
    std::cout << "+--------------------------------------+\n";
    std::cout << "|  1. Generate Users                   |\n";
    std::cout << "|  2. Generate Products                |\n";
    std::cout << "|  3. Generate Orders                  |\n";
    std::cout << "|  4. View DB Stats                    |\n";
    std::cout << "|  5. Exit                             |\n";
    std::cout << "+--------------------------------------+\n";
    std::cout << "Choice: ";
}

int ReadInt(const std::string& prompt, int min, int max) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= min && value <= max) break;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  Please enter a number between " << min << " and " << max << ".\n";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

} // anonymous namespace

int main() {
    SetupConsole();

    JsonDB db(kDbPath);
    if (!db.Load()) {
        std::cout << "[Info] No existing DB found. Starting fresh.\n";
        // Pre-register collections so they appear in output
        db.Append("users",    {});
        db.Append("products", {});
        db.Append("orders",   {});
        // Save the empty skeleton
        db.Save();
        // Reload to apply the collection order
        db.Load();
    }

    DummyDataGenerator generator;

    PrintHeader();

    int choice = 0;
    while (choice != 5) {
        PrintMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1: {
            int count = ReadInt("How many users? (1-100): ", 1, 100);
            auto users = generator.GenerateUsers(count, db.Count("users"));
            for (const auto& u : users) db.Append("users", u.ToJson());
            if (db.Save())
                std::cout << "  [OK] " << count << " user(s) added.\n\n";
            else
                std::cerr << "  [Error] Failed to save DB.\n\n";
            break;
        }
        case 2: {
            int count = ReadInt("How many products? (1-100): ", 1, 100);
            auto products = generator.GenerateProducts(count, db.Count("products"));
            for (const auto& p : products) db.Append("products", p.ToJson());
            if (db.Save())
                std::cout << "  [OK] " << count << " product(s) added.\n\n";
            else
                std::cerr << "  [Error] Failed to save DB.\n\n";
            break;
        }
        case 3: {
            if (db.Count("users") == 0 || db.Count("products") == 0) {
                std::cout << "  [Warning] Orders require existing users and products.\n"
                             "            Please generate users and products first.\n\n";
                break;
            }
            int count = ReadInt("How many orders? (1-100): ", 1, 100);
            auto orders = generator.GenerateOrders(
                count, db.Count("orders"),
                db.Count("users"), db.Count("products"));
            for (const auto& o : orders) db.Append("orders", o.ToJson());
            if (db.Save())
                std::cout << "  [OK] " << count << " order(s) added.\n\n";
            else
                std::cerr << "  [Error] Failed to save DB.\n\n";
            break;
        }
        case 4:
            db.PrintStats();
            break;
        case 5:
            std::cout << "\nGoodbye.\n";
            break;
        default:
            std::cout << "  Invalid choice. Please select 1-5.\n\n";
            break;
        }
    }

    return 0;
}
