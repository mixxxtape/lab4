#pragma once
#include <vector>
#include <string>
#include <mutex>
#include <sstream>

class MultiField {
    std::vector<int> fields;
    mutable std::vector<std::mutex> locks; 
public:
    MultiField(int m) : fields(m, 0), locks(m) {}
    int read(int i) {
        if (i < 0 || i >= (int)fields.size()) return 0;
        std::lock_guard<std::mutex> g(locks[i]);
        return fields[i];
    }

    void write(int i, int v) {
        if (i < 0 || i >= (int)fields.size()) return;
        std::lock_guard<std::mutex> g(locks[i]);
        fields[i] = v;
    }

    operator std::string() const {
        std::ostringstream oss;
        oss << "{ ";
        for (int i = 0; i < (int)fields.size(); ++i) {
            std::lock_guard<std::mutex> g(locks[i]);
            oss << fields[i] << " ";
        }
        oss << "}";
        return oss.str();
    }
    std::string toString() const { return static_cast<std::string>(*this); }
};
