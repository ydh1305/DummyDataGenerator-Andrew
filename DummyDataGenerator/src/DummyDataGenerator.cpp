#include "DummyDataGenerator.h"

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>

// ──────────────────────────── Static data ───────────────────────────────── //

namespace {

const char* kFirstNames[] = {
    "Minjun", "Seoyeon", "Jiho", "Sua", "Hyunwoo",
    "Daeun", "Junseo", "Haeun", "Doyun", "Soyul",
    "Jiwoo", "Yeeun", "Minjae", "Seohyun", "Junhyuk",
    "Jiyeon", "Siwoo", "Naeun", "Taeyang", "Chaeyeon"
};

const char* kLastNames[] = {
    "Kim", "Lee", "Park", "Choi", "Jung",
    "Kang", "Cho", "Yoon", "Lim", "Han",
    "Oh", "Shin", "Hwang", "Baek", "Nam"
};

const char* kEmailDomains[] = {
    "gmail.com", "naver.com", "kakao.com", "daum.net",
    "outlook.com", "yahoo.com"
};

const char* kCategories[] = {
    "Electronics", "Clothing", "Food", "Books",
    "Sports", "Furniture", "Beauty", "Toys"
};

const char* kAdjectives[] = {
    "Premium", "Classic", "Ultra", "Smart",
    "Eco", "Pro", "Elite", "Basic"
};

const char* kNouns[] = {
    "Laptop", "Jacket", "Snack Pack", "Notebook",
    "Sneakers", "Desk Chair", "Face Cream", "Puzzle Set"
};

const char* kOrderStatuses[] = {
    "pending", "confirmed", "shipped", "delivered", "cancelled"
};

template <typename T, size_t N>
const T& Pick(const T (&arr)[N]) {
    return arr[static_cast<size_t>(std::rand()) % N];
}

// Serialize a C++ string as a JSON string literal (with surrounding quotes)
std::string JStr(const std::string& s) {
    std::string result = "\"";
    for (char c : s) {
        if (c == '"')       result += "\\\"";
        else if (c == '\\') result += "\\\\";
        else if (c == '\n') result += "\\n";
        else if (c == '\r') result += "\\r";
        else if (c == '\t') result += "\\t";
        else                result += c;
    }
    result += '"';
    return result;
}

} // anonymous namespace

// ─────────────────────── Struct ToJson methods ──────────────────────────── //

JsonObject User::ToJson() const {
    return {
        {"id",         std::to_string(id)},
        {"name",       JStr(name)},
        {"email",      JStr(email)},
        {"age",        std::to_string(age)},
        {"phone",      JStr(phone)},
        {"created_at", JStr(createdAt)}
    };
}

JsonObject Product::ToJson() const {
    std::ostringstream priceStr;
    priceStr << std::fixed << std::setprecision(2) << price;
    return {
        {"id",          std::to_string(id)},
        {"name",        JStr(name)},
        {"category",    JStr(category)},
        {"price",       priceStr.str()},
        {"stock",       std::to_string(stock)},
        {"description", JStr(description)}
    };
}

JsonObject Order::ToJson() const {
    std::ostringstream priceStr;
    priceStr << std::fixed << std::setprecision(2) << totalPrice;
    return {
        {"id",          std::to_string(id)},
        {"user_id",     std::to_string(userId)},
        {"product_id",  std::to_string(productId)},
        {"quantity",    std::to_string(quantity)},
        {"total_price", priceStr.str()},
        {"status",      JStr(status)},
        {"created_at",  JStr(createdAt)}
    };
}

// ──────────────────────── DummyDataGenerator ────────────────────────────── //

DummyDataGenerator::DummyDataGenerator() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

int DummyDataGenerator::RandInt(int min, int max) {
    return min + std::rand() % (max - min + 1);
}

double DummyDataGenerator::RandDouble(double min, double max) {
    return min + (static_cast<double>(std::rand()) / RAND_MAX) * (max - min);
}

std::string DummyDataGenerator::RandomFirstName() const { return Pick(kFirstNames); }
std::string DummyDataGenerator::RandomLastName()  const { return Pick(kLastNames);  }

std::string DummyDataGenerator::RandomEmail(const std::string& baseName) const {
    std::string lower;
    for (char c : baseName) {
        lower += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    // Remove spaces
    lower.erase(std::remove(lower.begin(), lower.end(), ' '), lower.end());
    return lower + std::to_string(RandInt(1, 9999)) + "@" + Pick(kEmailDomains);
}

std::string DummyDataGenerator::RandomPhone() const {
    std::ostringstream oss;
    oss << "010-"
        << std::setw(4) << std::setfill('0') << RandInt(1000, 9999)
        << "-"
        << std::setw(4) << std::setfill('0') << RandInt(1000, 9999);
    return oss.str();
}

std::string DummyDataGenerator::RandomCategory() const { return Pick(kCategories); }

std::string DummyDataGenerator::RandomProductName() const {
    return std::string(Pick(kAdjectives)) + " " + Pick(kNouns);
}

std::string DummyDataGenerator::RandomOrderStatus() const { return Pick(kOrderStatuses); }

std::string DummyDataGenerator::CurrentTimestamp() const {
    std::time_t now = std::time(nullptr);
    std::tm tm_info{};
#ifdef _WIN32
    localtime_s(&tm_info, &now);
#else
    localtime_r(&now, &tm_info);
#endif
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", &tm_info);
    return buf;
}

std::vector<User> DummyDataGenerator::GenerateUsers(int count, size_t startId) {
    std::vector<User> users;
    users.reserve(static_cast<size_t>(count));

    for (int i = 0; i < count; ++i) {
        User u;
        u.id        = static_cast<int>(startId) + i + 1;
        u.name      = RandomLastName() + " " + RandomFirstName();
        u.email     = RandomEmail(u.name);
        u.age       = RandInt(18, 65);
        u.phone     = RandomPhone();
        u.createdAt = CurrentTimestamp();
        users.push_back(std::move(u));
    }
    return users;
}

std::vector<Product> DummyDataGenerator::GenerateProducts(int count, size_t startId) {
    std::vector<Product> products;
    products.reserve(static_cast<size_t>(count));

    for (int i = 0; i < count; ++i) {
        Product p;
        p.id          = static_cast<int>(startId) + i + 1;
        p.category    = RandomCategory();
        p.name        = RandomProductName();
        // Round to nearest 100
        p.price       = std::round(RandDouble(1000.0, 500000.0) / 100.0) * 100.0;
        p.stock       = RandInt(0, 500);
        p.description = "[" + p.category + "] " + p.name;
        products.push_back(std::move(p));
    }
    return products;
}

std::vector<Order> DummyDataGenerator::GenerateOrders(
    int count, size_t startId, size_t userCount, size_t productCount)
{
    std::vector<Order> orders;
    orders.reserve(static_cast<size_t>(count));

    for (int i = 0; i < count; ++i) {
        Order o;
        o.id         = static_cast<int>(startId) + i + 1;
        o.userId     = RandInt(1, static_cast<int>(userCount));
        o.productId  = RandInt(1, static_cast<int>(productCount));
        o.quantity   = RandInt(1, 10);
        o.totalPrice = std::round(RandDouble(5000.0, 200000.0) / 100.0) * 100.0;
        o.status     = RandomOrderStatus();
        o.createdAt  = CurrentTimestamp();
        orders.push_back(std::move(o));
    }
    return orders;
}
