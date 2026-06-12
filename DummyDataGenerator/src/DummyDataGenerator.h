#pragma once
#include "JsonDB.h"
#include <string>
#include <vector>

// ─────────────────────────── Data structures ────────────────────────────── //

struct User {
    int         id;
    std::string name;
    std::string email;
    int         age;
    std::string phone;
    std::string createdAt;

    JsonObject ToJson() const;
};

struct Product {
    int         id;
    std::string name;
    std::string category;
    double      price;
    int         stock;
    std::string description;

    JsonObject ToJson() const;
};

struct Order {
    int         id;
    int         userId;
    int         productId;
    int         quantity;
    double      totalPrice;
    std::string status;
    std::string createdAt;

    JsonObject ToJson() const;
};

// ──────────────────────────── Generator class ────────────────────────────── //

class DummyDataGenerator {
public:
    DummyDataGenerator();

    /// @param count    Number of records to create
    /// @param startId  ID offset (use db.Count("users") so IDs are unique)
    std::vector<User>    GenerateUsers(int count, size_t startId = 0);
    std::vector<Product> GenerateProducts(int count, size_t startId = 0);
    std::vector<Order>   GenerateOrders(int count, size_t startId,
                                        size_t userCount, size_t productCount);

private:
    std::string RandomFirstName() const;
    std::string RandomLastName() const;
    std::string RandomEmail(const std::string& baseName) const;
    std::string RandomPhone() const;
    std::string RandomCategory() const;
    std::string RandomProductName() const;
    std::string RandomOrderStatus() const;
    std::string CurrentTimestamp() const;

    static int    RandInt(int min, int max);
    static double RandDouble(double min, double max);
};
