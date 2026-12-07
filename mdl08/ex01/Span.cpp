#include "Span.hpp"

Span::Span() : _size(0) {}

Span::Span(unsigned int n) : _size(n) {}

Span::Span(const Span &other) : _size(other._size), _nbrs(other._nbrs) {}

Span &Span::operator=(const Span &other) {
    if (this != &other) {
        _size = other._size;
        _nbrs = other._nbrs;
    }
    return *this;
}

Span::~Span() {}

void Span::addNumber(int n) {
    if (_nbrs.size() >= _size) {
        throw std::out_of_range("Cannot add more numbers, span is full.");
    }
    _nbrs.push_back(n);
}

long Span::longestSpan() const {
    if (_nbrs.size() < 2) {
        throw std::logic_error("Not enough numbers to calculate span.");
    }
    long min = *std::min_element(_nbrs.begin(), _nbrs.end());
    long max = *std::max_element(_nbrs.begin(), _nbrs.end());
    return max - min;
}

long Span::shortestSpan() const {
    if (_nbrs.size() < 2)
        throw std::logic_error("Not enough numbers to calculate span.");
    std::vector<int> sorted(_nbrs);

    std::sort(sorted.begin(), sorted.end());
    long shortest = static_cast<long>(sorted[1]) - sorted[0];
    for (size_t i = 2; i < sorted.size(); i++)
    {
        long actual = static_cast<long>(sorted[i]) - sorted[i - 1];
        if (actual < shortest)
            shortest = actual;
    }
    return shortest;
}
