#pragma once
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Key-value pair preserving insertion order
using JsonField  = std::pair<std::string, std::string>;
// One JSON object — ordered list of fields; values are raw JSON tokens
using JsonObject = std::vector<JsonField>;

/// @brief Simple JSON file database.
///        Stores named collections of JSON objects in a single .json file.
class JsonDB {
public:
    explicit JsonDB(const std::string& filePath);

    /// Load database from file. Returns false if file is missing (starts fresh).
    bool Load();

    /// Persist current state to file.
    bool Save() const;

    /// Append a record to the named collection.
    void Append(const std::string& collection, const JsonObject& record);

    /// Number of records in a collection.
    size_t Count(const std::string& collection) const;

    /// Print collection record counts to the given stream.
    void PrintStats(std::ostream& out = std::cout) const;

private:
    std::string filePath_;
    // Preserves collection insertion order
    std::vector<std::string>                              collectionOrder_;
    std::map<std::string, std::vector<JsonObject>>        data_;

    static std::string Serialize(
        const std::vector<std::string>&                        order,
        const std::map<std::string, std::vector<JsonObject>>& data);

    static bool Deserialize(
        const std::string&                                     content,
        std::vector<std::string>&                              order,
        std::map<std::string, std::vector<JsonObject>>&        data);
};
