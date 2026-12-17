#include <iostream>
#include <list>
#include <string>
#include <stack>
#include "MutantStack.hpp"

// Test from the subject, with MutantStack
static void	subjectTest(void)
{
	MutantStack<int>	mstack;

	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);

	MutantStack<int>::iterator	it = mstack.begin();
	MutantStack<int>::iterator	ite = mstack.end();

	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int>	s(mstack);		// a MutantStack is a std::stack
}

// Same test with std::list: the output must be identical
static void	listTest(void)
{
	std::list<int>	mstack;

	mstack.push_back(5);
	mstack.push_back(17);
	std::cout << mstack.back() << std::endl;
	mstack.pop_back();
	std::cout << mstack.size() << std::endl;
	mstack.push_back(3);
	mstack.push_back(5);
	mstack.push_back(737);
	mstack.push_back(0);

	std::list<int>::iterator	it = mstack.begin();
	std::list<int>::iterator	ite = mstack.end();

	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::list<int>	s(mstack);
}

int	main(void)
{
	std::cout << "=== MutantStack (subject test) ===" << std::endl;
	subjectTest();
	std::cout << "=== std::list (must be identical) ===" << std::endl;
	listTest();

	std::cout << "=== more tests ===" << std::endl;
	MutantStack<int>	stack;
	for (int i = 1; i <= 5; i++)
		stack.push(i);						// 1 2 3 4 5, top is 5

	// Reverse iterators: from the top to the bottom
	std::cout << "top to bottom:";
	for (MutantStack<int>::reverse_iterator r = stack.rbegin(); r != stack.rend(); ++r)
		std::cout << " " << *r;
	std::cout << std::endl;

	// Modify the elements through a normal iterator
	for (MutantStack<int>::iterator it = stack.begin(); it != stack.end(); ++it)
		*it *= 10;
	std::cout << "top after *10: " << stack.top() << std::endl;

	// Copy and assignment: independent from the original
	MutantStack<int>	copy(stack);
	MutantStack<int>	assigned;
	assigned = stack;
	stack.pop();
	std::cout << "sizes: original " << stack.size() << ", copy " << copy.size()
		<< ", assigned " << assigned.size() << std::endl;

	// Const iterators on a const MutantStack
	MutantStack<int> const	&constRef = copy;
	std::cout << "const bottom to top:";
	for (MutantStack<int>::const_iterator c = constRef.begin(); c != constRef.end(); ++c)
		std::cout << " " << *c;
	std::cout << std::endl;

	// Other types, and an empty stack
	MutantStack<std::string>	words;
	std::cout << "empty: " << words.empty() << ", begin == end: "
		<< (words.begin() == words.end()) << std::endl;
	words.push("hello");
	words.push("world");
	for (MutantStack<std::string>::iterator it = words.begin(); it != words.end(); ++it)
		std::cout << *it << " ";
	std::cout << std::endl;
	return (0);
}
