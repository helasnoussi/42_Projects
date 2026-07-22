
#include <string>
#include <climits>
#include <cctype>
#include <cstdlib>
#include <cerrno>
#include <iomanip>
#include <sys/time.h>
#include "PmergeMe.hpp"

static bool isPositiveInteger(const std::string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    errno = 0;
    char* endptr = NULL;
    long val = std::strtol(s.c_str(), &endptr, 10);
    if (endptr == s.c_str() || *endptr != '\0') return false;
    if (errno == ERANGE) return false;
    if (val <= 0 || val > INT_MAX) return false;
    return true;
}

static double elapsedMicroseconds(const timeval& start, const timeval& end) {
    return static_cast<double>((end.tv_sec - start.tv_sec) * 1000000.0 + (end.tv_usec - start.tv_usec));
}

int main(int argc, char** argv) {
    std::vector<int> seq;
    if (argc < 2) {
        // Read integers from stdin (allows many numbers via pipe/redirection)
        std::string token;
        while (std::cin >> token) {
            if (!isPositiveInteger(token)) {
                std::cerr << "Error" << std::endl;
                return 1;
            }
            errno = 0;
            char* endptr = NULL;
            long val = std::strtol(token.c_str(), &endptr, 10);
            (void)endptr;
            seq.push_back(static_cast<int>(val));
        }
        if (seq.empty()) {
            std::cerr << "Error" << std::endl;
            return 1;
        }
    } else {
        for (int i = 1; i < argc; ++i) {
            std::string s(argv[i]);
            if (!isPositiveInteger(s)) {
                std::cerr << "Error" << std::endl;
                return 1;
            }
            errno = 0;
            char* endptr = NULL;
            long val = std::strtol(s.c_str(), &endptr, 10);
            (void)endptr;
            seq.push_back(static_cast<int>(val));
        }
    }

    // Detect duplicate inputs: if any duplicates, report Error and exit
    if (seq.size() > 1) {
        std::vector<int> tmp = seq;
        std::sort(tmp.begin(), tmp.end());
        for (size_t i = 1; i < tmp.size(); ++i) {
                if (tmp[i] == tmp[i - 1]) {
                std::cerr << "Error" << std::endl;
                return 1;
            }
        }
    }

    PmergeMe<int> sorter;

    std::cout << "Before: ";
    printVector(seq);

    std::vector<int> vecCopy = seq;
    timeval vectorStart;
    timeval vectorEnd;
    gettimeofday(&vectorStart, NULL);
    sorter.sort(vecCopy);
    gettimeofday(&vectorEnd, NULL);

    std::deque<int> deq(seq.begin(), seq.end());
    timeval dequeStart;
    timeval dequeEnd;
    gettimeofday(&dequeStart, NULL);
    sorter.sort(deq);
    gettimeofday(&dequeEnd, NULL);

    std::cout << "After: ";
    printVector(vecCopy);

    double vectorTimeUs = elapsedMicroseconds(vectorStart, vectorEnd);
    double dequeTimeUs = elapsedMicroseconds(dequeStart, dequeEnd);

    std::cout << std::fixed << std::setprecision(5);

    std::cout << "Time to process a range of " << seq.size()
              << " elements with std::vector : " << vectorTimeUs << " us" << std::endl;
    std::cout << "Time to process a range of " << seq.size()
              << " elements with std::deque : " << dequeTimeUs << " us" << std::endl;

    return 0;
}
