#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <algorithm>
#include <iterator>
#include <stdexcept>

class Span {
	private:
		unsigned int     _size;
		std::vector<int> _nbrs;
	public:
		Span();
		Span(unsigned int n);
		Span(const Span &other);
		Span &operator=(const Span &other);
		~Span();

		void addNumber(int n);
		long longestSpan() const;
		long shortestSpan() const;

		template <typename It>
		void addRange(It first, It last)
		{
			unsigned long count = std::distance(first, last);
			if (count > _size - _nbrs.size())
				throw std::out_of_range("Cannot add range, not enough space in span.");
			_nbrs.insert(_nbrs.end(), first, last);
		}
};

#endif
