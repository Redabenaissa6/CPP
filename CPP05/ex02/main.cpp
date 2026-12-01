#include <cstdlib>
#include <ctime>
#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int main()
{
	std::srand(std::time(NULL)); // so rand() differs on each run

	Bureaucrat boss("Boss", 1);
	Bureaucrat mid("Mid", 140);
	Bureaucrat low("Low", 150);

	ShrubberyCreationForm	shrub("home");
	RobotomyRequestForm		robot("Bender");
	PresidentialPardonForm	pardon("Arthur");

	std::cout << "--- 1. not signed ---" << std::endl;
	boss.executeForm(shrub);	// fails: not signed

	std::cout << "--- 2. grade too low to sign ---" << std::endl;
	low.signForm(shrub);		// fails: 150 > 145

	std::cout << "--- 3. can sign but not execute ---" << std::endl;
	mid.signForm(shrub);		// ok: 140 <= 145
	mid.executeForm(shrub);		// fails: 140 > 137

	std::cout << "--- 4. boss does everything ---" << std::endl;
	boss.executeForm(shrub);	// creates home_shrubbery
	boss.signForm(robot);
	boss.executeForm(robot);
	boss.executeForm(robot);	// 50% chance each time
	boss.signForm(pardon);
	boss.executeForm(pardon);

	std::cout << "--- 5. polymorphism + virtual destructor ---" << std::endl;
	AForm *form = new PresidentialPardonForm("Ford");
	std::cout << *form << std::endl;
	boss.signForm(*form);
	boss.executeForm(*form);
	delete form; // calls ~PresidentialPardonForm then ~AForm

	return 0;
}