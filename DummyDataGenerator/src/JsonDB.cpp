#include "JsonDB.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>

// ─────────────────────── Internal JSON parser ───────────────────────────── //

namespace {

/// Minimal recursive-descent JSON parser.
/// Values in JsonObject are stored as raw JSON tokens (e.g. `"hello"`, `42`).
class JsonParser {
public:
    explicit JsonParser(const std::string& src) : src_(src), pos_(0) {}

    bool Parse(std::vector<std::string>&                             order,
               std::map<std::string, std::vector<JsonObject>>&       out) {
        try {
            SkipWS();
            Expect('{');

            while (true) {
                SkipWS();
                if (Peek() == '}') { ++pos_; break; }

                std::string key = ParseString();
                SkipWS();
                Expect(':');
                SkipWS();

                auto arr = ParseArray();
                order.push_back(key);
                out[key] = std::move(arr);

                SkipWS();
                if (Peek() == ',') ++pos_;
            }
            return true;
        } catch (...) {
            return false;
        }
    }

private:
    const std::string& src_;
    size_t             pos_;

    char Peek() const { return pos_ < src_.size() ? src_[pos_] : '\0'; }

    void Expect(char c) {
        if (pos_ >= src_.size() || src_[pos_] != c)
            throw std::runtime_error("JSON parse error");
        ++pos_;
    }

    void SkipWS() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_])))
            ++pos_;
    }

    // Returns the unescaped string content (without surrounding quotes)
    std::string ParseString() {
        Expect('"');
        std::string result;
        while (pos_ < src_.size() && src_[pos_] != '"') {
            if (src_[pos_] == '\\') {
                ++pos_;
                if (pos_ < src_.size()) {
                    switch (src_[pos_]) {
                    case 'n':  result += '\n'; break;
                    case 't':  result += '\t'; break;
                    case 'r':  result += '\r'; break;
                    case '"':  result += '"';  break;
                    case '\\': result += '\\'; break;
                    default:   result += src_[pos_]; break;
                    }
                }
            } else {
                result += src_[pos_];
            }
            ++pos_;
        }
        Expect('"');
        return result;
    }

    // Returns a raw JSON token string suitable for direct re-serialization
    std::string ParseRawValue() {
        SkipWS();
        if (Peek() == '"') {
            std::string s = ParseString();
            // Re-serialize as a JSON string literal
            std::string raw = "\"";
            for (char c : s) {
                if (c == '"')  raw += "\\\"";
                else if (c == '\\') raw += "\\\\";
                else if (c == '\n') raw += "\\n";
                else if (c == '\r') raw += "\\r";
                else if (c == '\t') raw += "\\t";
                else raw += c;
            }
            raw += '"';
            return raw;
        }
        // Number, bool, null — read until delimiter
        std::string val;
        while (pos_ < src_.size()) {
            char c = src_[pos_];
            if (c == ',' || c == '}' || c == ']' ||
                std::isspace(static_cast<unsigned char>(c)))
                break;
            val += c;
            ++pos_;
        }
        return val;
    }

    JsonObject ParseObject() {
        JsonObject obj;
        Expect('{');
        while (true) {
            SkipWS();
            if (Peek() == '}') { ++pos_; break; }

            std::string key = ParseString();
            SkipWS();
            Expect(':');
            SkipWS();
            std::string value = ParseRawValue();
            obj.emplace_back(key, value);

            SkipWS();
            if (Peek() == ',') ++pos_;
        }
        return obj;
    }

    std::vector<JsonObject> ParseArray() {
        std::vector<JsonObject> result;
        Expect('[');
        while (true) {
            SkipWS();
            if (Peek() == ']') { ++pos_; break; }

            result.push_back(ParseObject());

            SkipWS();
            if (Peek() == ',') ++pos_;
        }
        return result;
    }
};

} // anonymous namespace

// ──────────────────────────── JsonDB impl ───────────────────────────────── //

JsonDB::JsonDB(const std::string& filePath) : filePath_(filePath) {}

bool JsonDB::Load() {
    std::ifstream file(filePath_);
    if (!file.is_open()) return false;

    std::ostringstream ss;
    ss << file.rdbuf();

    collectionOrder_.clear();
    data_.clear();

    return Deserialize(ss.str(), collectionOrder_, data_);
}

bool JsonDB::Save() const {
    // Ensure parent directory exists by attempting to open the file
    std::ofstream file(filePath_);
    if (!file.is_open()) return false;

    file << Serialize(collectionOrder_, data_);
    return file.good();
}

void JsonDB::Append(const std::string& collection, const JsonObject& record) {
    if (data_.find(collection) == data_.end()) {
        collectionOrder_.push_back(collection);
    }
    data_[collection].push_back(record);
}

size_t JsonDB::Count(const std::string& collection) const {
    auto it = data_.find(collection);
    return it != data_.end() ? it->second.size() : 0;
}

void JsonDB::PrintStats(std::ostream& out) const {
    out << "\n=== 데이터베이스 통계 ===\n";
    if (collectionOrder_.empty()) {
        out << "  (데이터 없음)\n";
    } else {
        for (const auto& name : collectionOrder_) {
            auto it = data_.find(name);
            size_t cnt = (it != data_.end()) ? it->second.size() : 0;
            out << "  " << name << ": " << cnt << "개\n";
        }
    }
    out << "  파일: " << filePath_ << "\n\n";
}

// ─────────────────────── Serialization helpers ──────────────────────────── //

std::string JsonDB::Serialize(
    const std::vector<std::string>&                        order,
    const std::map<std::string, std::vector<JsonObject>>& data)
{
    std::string out = "{\n";
    bool firstCol = true;

    for (const auto& colName : order) {
        auto it = data.find(colName);
        if (it == data.end()) continue;

        if (!firstCol) out += ",\n";
        firstCol = false;

        out += "  \"" + colName + "\": [";

        const auto& records = it->second;
        if (records.empty()) {
            out += "]";
        } else {
            out += "\n";
            bool firstRec = true;
            for (const auto& rec : records) {
                if (!firstRec) out += ",\n";
                firstRec = false;

                out += "    {\n";
                bool firstField = true;
                for (const auto& [key, val] : rec) {
                    if (!firstField) out += ",\n";
                    firstField = false;
                    out += "      \"" + key + "\": " + val;
                }
                out += "\n    }";
            }
            out += "\n  ]";
        }
    }

    out += "\n}\n";
    return out;
}

bool JsonDB::Deserialize(
    const std::string&                                     content,
    std::vector<std::string>&                              order,
    std::map<std::string, std::vector<JsonObject>>&        data)
{
    if (content.empty()) return true;
    JsonParser parser(content);
    return parser.Parse(order, data);
}
