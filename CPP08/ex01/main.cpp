#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <cstdlib>
#include "Span.hpp"

int	main(void)
{
	// --- Test from the subject: must print 2 then 14 ---
	Span	sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;

	// --- Adding to a full Span ---
	try
	{
		sp.addNumber(42);
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}

	// --- Not enough numbers: empty, then only one ---
	Span	small(10);
	try
	{
		small.shortestSpan();
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}
	small.addNumber(1);
	try
	{
		small.longestSpan();
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}

	// --- Duplicates: shortest span is 0 ---
	small.addNumber(1);
	std::cout << "duplicates: " << small.shortestSpan() << std::endl;

	// --- Big test: 20000 numbers 0, 3, 6, ... shuffled, added in ONE call ---
	// Expected: shortest = 3, longest = 3 * 19999 = 59997
	std::vector<int>	big;
	for (int i = 0; i < 20000; i++)
		big.push_back(i * 3);
	std::random_shuffle(big.begin(), big.end());

	Span	bigSpan(20000);
	bigSpan.addRange(big.begin(), big.end());
	std::cout << "big shortest: " << bigSpan.shortestSpan() << std::endl;
	std::cout << "big longest: " << bigSpan.longestSpan() << std::endl;

	// --- addRange with another container, and with a range that is too big ---
	std::list<int>	lst(3, 7);		// 7 7 7
	Span			fromList(5);
	fromList.addRange(lst.begin(), lst.end());
	try
	{
		fromList.addRange(lst.begin(), lst.end());	// 3 + 3 > 5
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}
	std::cout << "after failed addRange, shortest: "
		<< fromList.shortestSpan() << std::endl;	// still only 3 numbers

	// --- Copy: the copy is independent of the original ---
	Span	copy(sp);
	Span	assigned;
	assigned = sp;
	std::cout << "copy: " << copy.shortestSpan() << " "
		<< copy.longestSpan() << ", assigned: "
		<< assigned.shortestSpan() << std::endl;
	return (0);
}
