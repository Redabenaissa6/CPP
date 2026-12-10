#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cctype>
#include <cfloat>
#include <climits>

// [sign] digits
static bool isInt(const std::string &s)
{
	size_t i = 0;
	if (s[0] == '+' || s[0] == '-')
		i = 1;
	if (i == s.length())
		return false;
	for (; i < s.length(); i++)
		if (!std::isdigit(s[i]))
			return false;
	return true;
}

// [sign] digits '.' digits   (ends with 'f' if withF is true)
static bool isDecimal(const std::string &s, bool withF)
{
	size_t end = s.length();
	if (withF)
	{
		if (s[end - 1] != 'f')
			return false;
		end--;
	}
	size_t i = 0;
	if (s[0] == '+' || s[0] == '-')
		i = 1;
	int dots = 0;
	int digits = 0;
	for (; i < end; i++)
	{
		if (s[i] == '.')
			dots++;
		else if (std::isdigit(s[i]))
			digits++;
		else
			return false;
	}
	return dots == 1 && digits > 0;
}

void ScalarConverter::convert(const std::string &s)
{
	double d = 0;
	int precision = 1;

	// 1. detect the type and read the value into a double
	if (s.empty())
	{
		std::cout << "Error: empty input" << std::endl;
		return;
	}
	if (s == "nan" || s == "nanf" || s == "+inf" || s == "-inf"
		|| s == "+inff" || s == "-inff")
		d = std::strtod(s.c_str(), NULL);
	else if (s.length() == 1 && !std::isdigit(s[0]))
		d = s[0];
	else if (s.length() == 3 && s[0] == '\'' && s[2] == '\'')
		d = s[1];
	else if (isInt(s))
		d = std::strtod(s.c_str(), NULL);
	else if (isDecimal(s, true) || isDecimal(s, false))
	{
		d = std::strtod(s.c_str(), NULL);
		precision = s.length() - s.find('.') - 1; // digits after the '.'
		if (s[s.length() - 1] == 'f')
			precision--;
		if (precision < 1)
			precision = 1;
	}
	else
	{
		std::cout << "Error: invalid literal" << std::endl;
		return;
	}

	// nan or inf
	bool special = (d != d || d > DBL_MAX || d < -DBL_MAX);

	// 2. convert explicitly and print
	std::cout << "char: ";
	if (special || d < 0 || d > 127)
		std::cout << "impossible";
	else if (d < 32 || d > 126)
		std::cout << "Non displayable";
	else
		std::cout << "'" << static_cast<char>(d) << "'";
	std::cout << std::endl;

	std::cout << "int: ";
	if (special || d < INT_MIN || d > INT_MAX)
		std::cout << "impossible";
	else
		std::cout << static_cast<int>(d);
	std::cout << std::endl;

	std::cout << "float: ";
	if (d != d)
		std::cout << "nanf";
	else if (d > DBL_MAX)
		std::cout << "+inff";
	else if (d < -DBL_MAX)
		std::cout << "-inff";
	else if (d > FLT_MAX || d < -FLT_MAX)
		std::cout << "impossible";
	else
		std::cout << std::fixed << std::setprecision(precision)
				  << static_cast<float>(d) << "f";
	std::cout << std::endl;

	std::cout << "double: ";
	if (d != d)
		std::cout << "nan";
	else if (d > DBL_MAX)
		std::cout << "+inf";
	else if (d < -DBL_MAX)
		std::cout << "-inf";
	else
		std::cout << std::fixed << std::setprecision(precision) << d;
	std::cout << std::endl;
}
