#include <cstdlib>
#include <ctime>
#include "Bureaucrat.hpp"
#include "Intern.hpp"

int main()
{
	std::srand(std::time(NULL));

	Intern		someRandomIntern;
	Bureaucrat	boss("Boss", 1);

	std::cout << "--- 1. robotomy (the example from the subject) ---" << std::endl;
	AForm *rrf = someRandomIntern.makeForm("robotomy request", "Bender");
	if (rrf)
	{
		boss.signForm(*rrf);
		boss.executeForm(*rrf);
		delete rrf; // we used new inside makeForm, so we delete here
	}

	std::cout << "--- 2. shrubbery ---" << std::endl;
	AForm *scf = someRandomIntern.makeForm("shrubbery creation", "garden");
	if (scf)
	{
		boss.signForm(*scf);
		boss.executeForm(*scf);
		delete scf;
	}

	std::cout << "--- 3. pardon ---" << std::endl;
	AForm *ppf = someRandomIntern.makeForm("presidential pardon", "Ford");
	if (ppf)
	{
		boss.signForm(*ppf);
		boss.executeForm(*ppf);
		delete ppf;
	}

	std::cout << "--- 4. unknown form ---" << std::endl;
	AForm *bad = someRandomIntern.makeForm("coffee request", "Bob");
	if (bad)
		delete bad; // not reached: makeForm returned NULL
	else
		std::cout << "No form was created (NULL returned)." << std::endl;

	std::cout << "--- 5. copy of an Intern ---" << std::endl;
	Intern other(someRandomIntern);
	Intern third;
	third = other;
	AForm *f = third.makeForm("robotomy request", "Marvin");
	if (f)
		delete f;

	return 0;
}