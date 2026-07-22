#include "BitcoinExchange.hpp"
#include <cstdlib>

namespace {
bool parseDouble(const std::string& text, double& value) {
    std::istringstream stream(text);
    stream >> value;
    return stream && stream.eof();
}

// utilise `timegm` pour convertir une struct tm (UTC) en time_t.
time_t my_timegm(std::tm* tm) {
    return timegm(tm);
}
}

BitcoinExchange::BitcoinExchange() {}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
    : exchangeRates(other.exchangeRates), lastUsedDate(other.lastUsedDate) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        exchangeRates = other.exchangeRates;
        lastUsedDate = other.lastUsedDate;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

const std::string& BitcoinExchange::getLastUsedDate() const {
    return lastUsedDate;
}

void BitcoinExchange::loadData(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }   
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string date, rateStr;
        if (std::getline(ss, date, ',') && std::getline(ss, rateStr)) { 
            trim(date);
            trim(rateStr);
            if (date == "date") {
                continue;
            }
            try {
                double rate;
                if (parseDouble(rateStr, rate)) {
                    exchangeRates[date] = rate;
                } else {
                    throw std::invalid_argument("invalid rate");
                }
            } catch (const std::invalid_argument& e) {
                std::cerr << "Invalid rate for date " << date << ": " << rateStr << std::endl;
            }
        } else {
            std::cerr << "Error: bad input => " << line << std::endl;
        }
    }
    file.close();
}   

void BitcoinExchange::processInput(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string date, valueStr;
        if (std::getline(ss, date, '|') && std::getline(ss, valueStr)) {
            trim(date);
            trim(valueStr);
            if (date == "date") {
                continue;
            }

            if (!isValidDate(date)) {
                std::cerr << "Error: bad input => " << date << std::endl;
                continue;
            }

            double value;
            if (!parseDouble(valueStr, value)) {
                std::cerr << "Error: invalid value." << std::endl;
                continue;
            }
            if (value < 0) {
                std::cerr << "Error: not a positive number." << std::endl;
                continue;
            }
            if (value > 1000) {
                std::cerr << "Error: too large number." << std::endl;
                continue;
            }

            double rate = getExchangeRate(date);
            if (rate < 0) {
                std::cerr << "No exchange rate available for date: " << date << std::endl;
                continue;
            }

            double result = value * rate;
            std::ostringstream out;
            out << std::fixed << std::setprecision(2);
            if (!lastUsedDate.empty() && lastUsedDate != date) {
                out << date << " => " << value << " = " << result
                    << " (using rate from " << lastUsedDate << ")";
            } else {
                out << date << " => " << value << " = " << result;
            }
            std::cout << out.str() << std::endl;
        } else {
            std::cerr << "Error: bad input => " << line << std::endl;
        }
    }
    file.close();
}

bool BitcoinExchange::isValidDate(const std::string& date) {
    std::tm tm = {};
    char* end = strptime(date.c_str(), "%Y-%m-%d", &tm);
    if (end == NULL || *end != '\0') {
        return false;
    }

    std::tm normalized = tm;
    // Utilise une conversion UTC-safe pour éviter les effets de fuseau horaire.
    time_t parsedTime = my_timegm(&normalized);
    if (parsedTime == -1) {
        return false;
    }

    return normalized.tm_year == tm.tm_year
        && normalized.tm_mon == tm.tm_mon
        && normalized.tm_mday == tm.tm_mday;
}

double BitcoinExchange::getExchangeRate(const std::string& date) { // 
    lastUsedDate.clear();
    if (exchangeRates.empty()) {
        return -1;
    }
    std::map<std::string, double>::const_iterator it = exchangeRates.find(date); // recherche d'une date exacte
    if (it != exchangeRates.end()) {
        lastUsedDate = date;
        return it->second;
    }
    std::map<std::string, double>::const_iterator lb = exchangeRates.lower_bound(date); // trouve la première date >= date 
    if (lb == exchangeRates.begin()) {
        return -1;
    }
    if (lb == exchangeRates.end()) {
        std::map<std::string, double>::const_iterator last = exchangeRates.end(); // itérateur après le dernier élément
        --last;
        lastUsedDate = last->first;
        return last->second;
    }
    --lb;
    lastUsedDate = lb->first;
    return lb->second; // retourne le taux de la date la plus proche antérieure à date
}

void BitcoinExchange::trim(std::string& str) { // Supprime les espaces en début et fin de chaîne
    std::string::size_type start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == std::string::npos) {
        str.clear();
        return;
    }

    std::string::size_type end = str.find_last_not_of(" \t\n\r\f\v"); // trouve le dernier caractère non-espace
    str = str.substr(start, end - start + 1);
}


