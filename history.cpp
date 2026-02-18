#include "history.h"
#include <iostream>
#include <iomanip>

void History::add(const std::string& line) {
    entries.push_back(HistoryEntry(line));
}

void History::add(const std::string& line, const std::complex<double>& result) {
    entries.push_back(HistoryEntry(line, result));
}

void History::show() const {
    for (size_t i = 0; i < entries.size(); ++i) {
        std::cout << i + 1 << ": " << entries[i].input;
        if (entries[i].hasResult) {
            std::cout << " = " << entries[i].resultValue;
        }
        std::cout << std::endl;
    }
}

bool History::replay(int index, std::string& line) const {
    if (index < 1 || index > static_cast<int>(entries.size())) return false;
    line = entries[index - 1].input;
    return true;
}