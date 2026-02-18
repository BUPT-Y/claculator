#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>
#include <complex>

struct HistoryEntry {
    std::string input;
    bool hasResult;
    std::complex<double> resultValue;

    HistoryEntry(const std::string& in) : input(in), hasResult(false), resultValue(0) {}
    HistoryEntry(const std::string& in, const std::complex<double>& res)
        : input(in), hasResult(true), resultValue(res) {
    }
};

class History {
public:
    void add(const std::string& line);
    void add(const std::string& line, const std::complex<double>& result);
    void show() const;
    bool replay(int index, std::string& line) const;
    size_t size() const { return entries.size(); }
    const HistoryEntry& getEntry(size_t index) const { return entries[index]; }
private:
    std::vector<HistoryEntry> entries;
};

#endif