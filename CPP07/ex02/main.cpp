#include <iostream>
#include <string>
#include "Array.hpp"

int	main(void)
{
	// Empty array
	Array<int>	empty;
	std::cout << "empty size: " << empty.size() << std::endl;

	// Sized array: elements start at 0
	Array<int>	numbers(3);
	std::cout << "size: " << numbers.size()
		<< ", numbers[0]: " << numbers[0] << std::endl;
	numbers[0] = 42;

	// Deep copy: changing the original must not change the copies
	Array<int>	copy(numbers);
	Array<int>	assigned;
	assigned = numbers;
	numbers[0] = 100;
	std::cout << "original: " << numbers[0] << ", copy: " << copy[0]
		<< ", assigned: " << assigned[0] << std::endl;

	// And changing a copy must not change the original
	copy[1] = 7;
	std::cout << "original[1]: " << numbers[1]
		<< ", copy[1]: " << copy[1] << std::endl;

	// Complex type
	Array<std::string>	words(2);
	words[0] = "hello";
	words[1] = "42";

	// A const array can only be read
	Array<std::string> const	constWords(words);
	std::cout << constWords[0] << " " << constWords[1] << std::endl;

	// Out of bounds: index == size, negative index, and empty array
	try
	{
		std::cout << numbers[3] << std::endl;
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		numbers[-1] = 0;
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}
	try
	{
		std::cout << empty[0] << std::endl;
	}
	catch (std::exception const &e)
	{
		std::cout << e.what() << std::endl;
	}
	return (0);
}
