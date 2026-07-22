#include <iostream>
#include <vector>
#include "Span.hpp"

int main() {
    try {
        // Test exceptions when not enough numbers
        Span s0(5);
        bool caught = false;
        try { s0.shortestSpan(); } catch (const std::exception &e) { caught = true; std::cout << "shortest exception ok\n"; }
        if (!caught) return 1;
        caught = false;
        try { s0.longestSpan(); } catch (const std::exception &e) { caught = true; std::cout << "longest exception ok\n"; }
        if (!caught) return 2;

        // Test addNumber overflow
        Span s1(3);
        s1.addNumber(1);
        s1.addNumber(2);
        s1.addNumber(3);
        caught = false;
        try { s1.addNumber(4); } catch (const std::exception &e) { caught = true; std::cout << "overflow exception ok\n"; }
        if (!caught) return 3;

        // Test with 100 000 numbers
        const unsigned int N = 100000;
        Span sLarge(N);
        std::vector<int> values;
        values.reserve(N);
        for (unsigned int i = 0; i < N; ++i) values.push_back(i * 2); // Even numbers: 0, 2, 4, ..., (N-1)*2
        sLarge.addRange(values.begin(), values.end());
        int shortest = sLarge.shortestSpan();
        int longest = sLarge.longestSpan();
        if (shortest != 2) return 4;
        if (longest != (int)( (N - 1) * 2 )) return 5;

        // Example from subject
        Span sp = Span(5);
        sp.addNumber(6);
        sp.addNumber(3);
        sp.addNumber(17);
        sp.addNumber(9);
        sp.addNumber(11);
        std::cout << sp.shortestSpan() << std::endl;
        std::cout << sp.longestSpan() << std::endl;

        // addRange overflow test
        int overflowArr[] = {1, 2, 3, 4};
        Span sSmall(2);
        caught = false;
        try {
            sSmall.addRange(overflowArr, overflowArr + 4);
        } catch (const std::exception &e) {
            caught = true;
            std::cout << "addRange overflow ok\n";
        }
        if (!caught) return 8;

        std::cout << "TESTS PASSED:\n";
        std::cout << " - exceptions: shortest, longest, overflow\n";
        std::cout << " - values: shortest=" << shortest << " longest=" << longest << "\n";
        return 0;
    } catch (const std::exception &e) {
        std::cerr << "UNEXPECTED EXCEPTION: " << e.what() << '\n';
        return 10;
    }
}
