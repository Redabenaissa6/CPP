#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <stdexcept>

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("ShrubberyCreationForm", 145, 137), _target("default")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm &other)
	: AForm(other), _target(other._target)
{
}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(const ShrubberyCreationForm &other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

void ShrubberyCreationForm::performAction() const
{
	std::ofstream file((_target + "_shrubbery").c_str()); // c_str() needed in C++98
	if (!file.is_open())
		throw std::runtime_error("could not create the shrubbery file");
	file << "    /\\\n"
		 << "   /  \\\n"
		 << "  /    \\\n"
		 << " /______\\\n"
		 << "    ||\n"
		 << "\n"
		 << "    /\\\n"
		 << "   /  \\\n"
		 << "  /____\\\n"
		 << "    ||\n";
}