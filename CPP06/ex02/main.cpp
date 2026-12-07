#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Identify.hpp"
#include "A.hpp"

int main()
{
	std::srand(std::time(NULL));

	for (int i = 0; i < 6; i++)
	{
		Base *p = generate();
		std::cout << "  identify(Base*): ";
		identify(p);
		std::cout << "  identify(Base&): ";
		identify(*p);
		delete p;
	}

	std::cout << "--- plain Base (neither A, B nor C) ---" << std::endl;
	Base base;
	identify(&base);
	identify(base);
	return 0;
}
