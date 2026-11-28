#include "Bureaucrat.hpp"

int main()
{
	// 1. Valid bureaucrat
	try
	{
		Bureaucrat bob("Bob", 2);
		std::cout << bob << std::endl;
		bob.incrementGrade();	// 2 -> 1
		std::cout << bob << std::endl;
		bob.incrementGrade();	// throws: grade 0 is too high
		std::cout << "Not reached" << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	// 2. Invalid grade in the constructor (too high)
	try
	{
		Bureaucrat a("Alice", 0);
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	// 3. Invalid grade in the constructor (too low)
	try
	{
		Bureaucrat c("Carl", 151);
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	// 4. Decrement at the lowest grade
	try
	{
		Bureaucrat d("Dan", 150);
		d.decrementGrade();
	}
	catch (Bureaucrat::GradeTooLowException &e)
	{
		std::cout << "Caught specific exception: " << e.what() << std::endl;
	}

	// 5. Copy and assignment
	Bureaucrat x("Xavier", 42);
	Bureaucrat y(x);
	Bureaucrat z;
	z = x;
	std::cout << y << std::endl << z << std::endl;

	return 0;
}