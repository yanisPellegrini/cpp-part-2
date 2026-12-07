#include "Span.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <ctime>

static void title(const char *s)
{
	std::cout << "\n===== " << s << " =====" << std::endl;
}

static void printSpans(const Span &sp)
{
	try
	{
		long s = sp.shortestSpan();
		std::cout << "shortest: " << s << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "shortest -> exception: " << e.what() << std::endl;
	}
	try
	{
		long l = sp.longestSpan();
		std::cout << "longest:  " << l << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "longest  -> exception: " << e.what() << std::endl;
	}
}

// verification "naive" O(n^2) : compare toutes les paires
static long bruteShortest(const std::vector<int> &v)
{
	long best = LONG_MAX;
	for (size_t i = 0; i < v.size(); i++)
		for (size_t j = i + 1; j < v.size(); j++)
		{
			long d = static_cast<long>(v[i]) - v[j];
			if (d < 0)
				d = -d;
			if (d < best)
				best = d;
		}
	return best;
}

int main()
{
	std::srand(std::time(0));

	title("1. Subject example (expected: 2 / 14)");
	{
		Span sp = Span(5);
		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);
		std::cout << sp.shortestSpan() << std::endl;
		std::cout << sp.longestSpan() << std::endl;
	}

	title("2. Empty span (expected: 2 exceptions)");
	{
		Span sp(5);
		printSpans(sp);
	}

	title("3. Only one number (expected: 2 exceptions)");
	{
		Span sp(5);
		sp.addNumber(42);
		printSpans(sp);
	}

	title("4. Span full (expected: exception on 4th add)");
	{
		Span sp(3);
		try
		{
			sp.addNumber(1);
			sp.addNumber(2);
			sp.addNumber(3);
			std::cout << "3 numbers added" << std::endl;
			sp.addNumber(4);
			std::cout << "ERROR: 4th number was added!" << std::endl;
		}
		catch (const std::exception &e)
		{
			std::cout << "exception: " << e.what() << std::endl;
		}
	}

	title("5. Span(0) (expected: exception on first add)");
	{
		Span sp(0);
		try
		{
			sp.addNumber(1);
			std::cout << "ERROR: number was added!" << std::endl;
		}
		catch (const std::exception &e)
		{
			std::cout << "exception: " << e.what() << std::endl;
		}
	}

	title("6. Duplicates (expected: shortest 0 / longest 10)");
	{
		Span sp(4);
		sp.addNumber(5);
		sp.addNumber(15);
		sp.addNumber(5);
		sp.addNumber(10);
		printSpans(sp);
	}

	title("7. Negative numbers (expected: shortest 3 / longest 30)");
	{
		Span sp(4);
		sp.addNumber(-10);
		sp.addNumber(-20);
		sp.addNumber(10);
		sp.addNumber(-7);
		printSpans(sp);
	}

	title("8. Overflow: INT_MIN and INT_MAX (expected: 4294967295 twice)");
	{
		Span sp(2);
		sp.addNumber(INT_MIN);
		sp.addNumber(INT_MAX);
		printSpans(sp);
	}

	title("9. Works on a const Span (expected: 10 twice)");
	{
		Span sp(4);
		sp.addNumber(40);
		sp.addNumber(10);
		sp.addNumber(30);
		sp.addNumber(20);
		const Span &ref = sp;     // ne compile que si les fonctions sont const
		std::cout << "first call:  " << ref.shortestSpan() << std::endl;
		std::cout << "second call: " << ref.shortestSpan() << std::endl;
	}

	title("10. Copy constructor (deep copy, expected: copy 100 / original 2)");
	{
		Span a(3);
		a.addNumber(1);
		a.addNumber(3);
		Span b(a);
		b.addNumber(101);
		std::cout << "copy longest:     " << b.longestSpan() << std::endl;
		std::cout << "original longest: " << a.longestSpan() << std::endl;
	}

	title("11. Assignment operator (deep copy, expected: copy 99 / original 1)");
	{
		Span a(3);
		a.addNumber(1);
		a.addNumber(2);
		Span b(10);
		b = a;
		b.addNumber(100);
		std::cout << "copy longest:     " << b.longestSpan() << std::endl;
		std::cout << "original longest: " << a.longestSpan() << std::endl;
		try
		{
			b.addNumber(5);   // b a pris le max de a (3), il est plein
			std::cout << "ERROR: max was not copied!" << std::endl;
		}
		catch (const std::exception &e)
		{
			std::cout << "copy is full (max copied too): " << e.what() << std::endl;
		}
	}

	title("12. addRange with a vector (expected: shortest 1 / longest 99)");
	{
		std::vector<int> v;
		for (int i = 1; i <= 100; i++)
			v.push_back(i);
		Span sp(100);
		sp.addRange(v.begin(), v.end());
		printSpans(sp);
	}

	title("13. addRange with a list (any container must work)");
	{
		std::list<int> l;
		l.push_back(100);
		l.push_back(-5);
		l.push_back(42);
		Span sp(10);
		sp.addRange(l.begin(), l.end());
		printSpans(sp);   // expected: shortest 47 / longest 105
	}

	title("14. addRange too big (expected: exception, NOTHING added)");
	{
		std::vector<int> v(10, 7);
		Span sp(5);
		sp.addNumber(1);
		sp.addNumber(50);
		try
		{
			sp.addRange(v.begin(), v.end());
			std::cout << "ERROR: range was added!" << std::endl;
		}
		catch (const std::exception &e)
		{
			std::cout << "exception: " << e.what() << std::endl;
		}
		printSpans(sp);   // must still be 49 / 49: no 7 was added
	}

	title("15. addRange after addNumber (mixed)");
	{
		std::vector<int> v;
		v.push_back(20);
		v.push_back(30);
		Span sp(3);
		sp.addNumber(1);
		sp.addRange(v.begin(), v.end());
		printSpans(sp);   // expected: shortest 10 / longest 29
	}

	title("16. 10 000 random numbers, checked against brute force");
	{
		std::vector<int> v;
		for (int i = 0; i < 10000; i++)
			v.push_back(std::rand());
		Span sp(10000);
		sp.addRange(v.begin(), v.end());

		long expectedLongest = static_cast<long>(*std::max_element(v.begin(), v.end()))
			- *std::min_element(v.begin(), v.end());
		long expectedShortest = bruteShortest(v);

		std::cout << "shortest: " << sp.shortestSpan()
		          << (sp.shortestSpan() == expectedShortest ? "  OK" : "  WRONG") << std::endl;
		std::cout << "longest:  " << sp.longestSpan()
		          << (sp.longestSpan() == expectedLongest ? "  OK" : "  WRONG") << std::endl;
	}

	title("17. 1 000 000 numbers (speed test)");
	{
		std::vector<int> v;
		for (int i = 0; i < 1000000; i++)
			v.push_back(std::rand());
		Span sp(1000000);
		std::clock_t start = std::clock();
		sp.addRange(v.begin(), v.end());
		long s = sp.shortestSpan();
		long l = sp.longestSpan();
		double ms = 1000.0 * (std::clock() - start) / CLOCKS_PER_SEC;
		std::cout << "shortest: " << s << std::endl;
		std::cout << "longest:  " << l << std::endl;
		std::cout << "time: " << ms << " ms" << std::endl;
	}

	return 0;
}