#include "Bureaucrat.hpp"
#include "Form.hpp"

int main()
{
	// 1. Sign with too low / high enough grade
	try
	{
		Bureaucrat boss("Boss", 10);
		Bureaucrat intern("Intern", 140);
		Form tax("Tax", 50, 20);

		std::cout << tax << std::endl;
		intern.signForm(tax);	// fails: 140 > 50
		boss.signForm(tax);		// works: 10 <= 50
		std::cout << tax << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	// 2. Invalid form grades
	try
	{
		Form bad("Bad", 0, 50);
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
	try
	{
		Form bad("Bad", 50, 151);
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}

	// 3. Copy
	Form a("A", 20, 20);
	Form b(a);
	std::cout << b << std::endl;

	return 0;
}