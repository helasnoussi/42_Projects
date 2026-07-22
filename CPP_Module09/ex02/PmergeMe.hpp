

#pragma once
#include <vector>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <deque>
#include <utility>

template <typename T>
class PmergeMe {
    public:
        PmergeMe() {}
        ~PmergeMe() {}

        void sort(std::vector<T>& vec) {
            sortVector(vec);
        }

        void sort(std::deque<T>& deq) {
            sortDeque(deq);
        }

    private:
        void sortVector(std::vector<T>& container) {
            if (container.size() <= 1) return;

            typedef typename std::vector<T>::value_type value_type;
            std::vector< std::pair<value_type, value_type> > pairs;
            std::vector<T> winners;

            pmerge_detail::splitIntoWinnersAndLosersVector(container, pairs, winners);

            if (winners.size() > 1) {
                sortVector(winners);
            }

            std::vector<std::size_t> order = pmerge_detail::buildJacobsthalInsertionOrder(pairs.size());
            pmerge_detail::insertLosersByOrderVector(winners, pairs, order);

            container = winners;
        }

        void sortDeque(std::deque<T>& container) {
            if (container.size() <= 1) return;

            typedef typename std::deque<T>::value_type value_type;
            std::vector< std::pair<value_type, value_type> > pairs;
            std::deque<T> winners;

            pmerge_detail::splitIntoWinnersAndLosersDeque(container, pairs, winners);

            if (winners.size() > 1) {
                sortDeque(winners);
            }

            std::vector<std::size_t> order = pmerge_detail::buildJacobsthalInsertionOrder(pairs.size());
            pmerge_detail::insertLosersByOrderDeque(winners, pairs, order);

            container = winners;
        }
};

template <typename Container>
void printContainer(const Container& cont) {
    for (typename Container::const_iterator it = cont.begin(); it != cont.end(); ++it) {
        if (it != cont.begin()) std::cout << " ";
        std::cout << *it;
    }
    std::cout << std::endl;
}

template <typename T>
void printVector(const std::vector<T>& vec) { printContainer(vec); }

namespace pmerge_detail {
// Build the insertion order used by the Ford-Johnson algorithm.
// The order follows Jacobsthal numbers to reduce comparisons.
std::vector<std::size_t> buildJacobsthalInsertionOrder(std::size_t pairCount) {
    std::vector<std::size_t> order;

    if (pairCount == 0) {
        return order;
    }

    order.push_back(1);
    if (pairCount == 1) {
        return order;
    }

    std::size_t previousJacob = 1; // Jacobsthal number
    std::size_t currentJacob = 3;  

    while (order.size() < pairCount) {
        std::size_t limit = std::min(currentJacob, pairCount);

        while (limit > previousJacob) {
            order.push_back(limit);
            --limit;
        }

        if (order.size() >= pairCount) {
            break;
        }

        std::size_t nextJacob = currentJacob + (previousJacob * 2);
        previousJacob = currentJacob;
        currentJacob = nextJacob;
    }

    return order;
}

// versions for std::vector
template <typename T>
void splitIntoWinnersAndLosersVector(const std::vector<T>& container,
                                     std::vector< std::pair<T, T> >& pairs,
                                     std::vector<T>& winners) {
    typedef T value_type;
    typename std::vector<T>::const_iterator it = container.begin();
    while (it != container.end()) {
        value_type first = *it;
        ++it;

        if (it == container.end()) {
            winners.push_back(first);
            break;
        }

        value_type second = *it;
        ++it;

        if (first < second) {
            winners.push_back(second);
            pairs.push_back(std::make_pair(second, first));
        } else {
            winners.push_back(first);
            pairs.push_back(std::make_pair(first, second));
        }
    }
}

// versions for std::deque
template <typename T>
void splitIntoWinnersAndLosersDeque(const std::deque<T>& container,
                                    std::vector< std::pair<T, T> >& pairs,
                                    std::deque<T>& winners) {
    typedef T value_type;
    typename std::deque<T>::const_iterator it = container.begin();
    while (it != container.end()) {
        value_type first = *it;
        ++it;

        if (it == container.end()) {
            winners.push_back(first);
            break;
        }

        value_type second = *it;
        ++it;

        if (first < second) {
            winners.push_back(second);
            pairs.push_back(std::make_pair(second, first));
        } else {
            winners.push_back(first);
            pairs.push_back(std::make_pair(first, second));
        }
    }
}

// versions for std::vector
template <typename T>
void insertLosersByOrderVector(std::vector<T>& winners,
                               const std::vector< std::pair<T, T> >& pairs,
                               const std::vector<std::size_t>& order) {
    typedef T value_type;
    for (typename std::vector<std::size_t>::const_iterator orderIt = order.begin(); orderIt != order.end(); ++orderIt) {
        std::size_t pairIndex = *orderIt - 1;
        const value_type& winnerValue = pairs[pairIndex].first;
        const value_type& loserValue = pairs[pairIndex].second;

        typename std::vector<T>::iterator winnerPos = std::lower_bound(winners.begin(), winners.end(), winnerValue);
        typename std::vector<T>::iterator insertPos = std::lower_bound(winners.begin(), winnerPos, loserValue);
        winners.insert(insertPos, loserValue);
    }
}

// versions for std::deque
template <typename T>
void insertLosersByOrderDeque(std::deque<T>& winners,
                              const std::vector< std::pair<T, T> >& pairs,
                              const std::vector<std::size_t>& order) {
    typedef T value_type;
    for (typename std::vector<std::size_t>::const_iterator orderIt = order.begin(); orderIt != order.end(); ++orderIt) {
        std::size_t pairIndex = *orderIt - 1;
        const value_type& winnerValue = pairs[pairIndex].first;
        const value_type& loserValue = pairs[pairIndex].second;

        typename std::deque<T>::iterator winnerPos = std::lower_bound(winners.begin(), winners.end(), winnerValue);
        typename std::deque<T>::iterator insertPos = std::lower_bound(winners.begin(), winnerPos, loserValue);
        winners.insert(insertPos, loserValue);
    }
}
}

