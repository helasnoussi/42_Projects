#pragma once
#include <algorithm>
#include <cctype>
#include <vector>
#include <map>
#include <string>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cmath>

template<typename T>
class MyContainer {
    public:
        MyContainer() {}
        void push_back(const T& value) { data.push_back(value); }
        size_t size() const { return data.size(); }
        const T& operator[](size_t idx) const { return data[idx]; }
        T& operator[](size_t idx) { return data[idx]; }
    private:
        std::vector<T> data;
};

class BitcoinExchange {
    public:
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);
        ~BitcoinExchange();
        void loadData(const std::string& filename);
        void processInput(const std::string& filename);
        const std::string& getLastUsedDate() const;
    private:
        std::map<std::string, double> exchangeRates;
        bool isValidDate(const std::string& date);
        double getExchangeRate(const std::string& date);
        void trim(std::string& str);
        std::string lastUsedDate;
};

