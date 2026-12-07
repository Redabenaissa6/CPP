#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cerrno>
#include <cctype>
#include <cfloat>
#include <climits>

namespace
{
	enum Type { CHAR, INT, FLOAT, DOUBLE, PSEUDO, INVALID };

	bool isPseudo(const std::string &s)
	{
		return s == "nan" || s == "nanf" || s == "+inf" || s == "-inf"
			|| s == "+inff" || s == "-inff";
	}

	// [sign] digits
	bool isIntLiteral(const std::string &s)
	{
		size_t i = 0;
		if (s[i] == '+' || s[i] == '-')
			i++;
		if (i == s.length())
			return false;
		for (; i < s.length(); i++)
			if (!std::isdigit(static_cast<unsigned char>(s[i])))
				return false;
		return true;
	}

	// [sign] digits '.' digits   (+ optional trailing 'f')
	bool isDecimalLiteral(const std::string &s, bool withF)
	{
		size_t end = s.length();
		if (withF)
		{
			if (end == 0 || s[end - 1] != 'f')
				return false;
			end--;
		}
		size_t i = 0;
		if (i < end && (s[i] == '+' || s[i] == '-'))
			i++;
		bool dot = false;
		int digits = 0;
		for (; i < end; i++)
		{
			if (s[i] == '.' && !dot)
				dot = true;
			else if (std::isdigit(static_cast<unsigned char>(s[i])))
				digits++;
			else
				return false;
		}
		return dot && digits > 0;
	}

	Type detectType(const std::string &s)
	{
		if (s.empty())
			return INVALID;
		if (isPseudo(s))
			return PSEUDO;
		if (s.length() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])))
			return CHAR;
		if (s.length() == 3 && s[0] == '\'' && s[2] == '\'')
			return CHAR;
		if (isIntLiteral(s))
			return INT;
		if (isDecimalLiteral(s, true))
			return FLOAT;
		if (isDecimalLiteral(s, false))
			return DOUBLE;
		return INVALID;
	}

	bool isNan(double d) { return d != d; }
	bool isInf(double d) { return d > DBL_MAX || d < -DBL_MAX; }

	// Digits after the '.' in the input (min 1), to print the value faithfully.
	int precisionOf(const std::string &s, Type t)
	{
		if (t != FLOAT && t != DOUBLE)
			return 1;
		size_t dot = s.find('.');
		if (dot == std::string::npos)
			return 1;
		size_t end = (t == FLOAT) ? s.length() - 1 : s.length();
		int p = static_cast<int>(end - dot - 1);
		return p < 1 ? 1 : p;
	}

	void printAll(double d, int precision)
	{
		// char
		std::cout << "char: ";
		if (isNan(d) || isInf(d) || d < 0 || d > 127)
			std::cout << "impossible";
		else
		{
			char c = static_cast<char>(d);
			if (std::isprint(static_cast<unsigned char>(c)))
				std::cout << "'" << c << "'";
			else
				std::cout << "Non displayable";
		}
		std::cout << std::endl;

		// int
		std::cout << "int: ";
		if (isNan(d) || isInf(d) || d < static_cast<double>(INT_MIN)
			|| d > static_cast<double>(INT_MAX))
			std::cout << "impossible";
		else
			std::cout << static_cast<int>(d);
		std::cout << std::endl;

		// float
		std::cout << "float: ";
		if (isNan(d))
			std::cout << "nanf";
		else if (isInf(d))
			std::cout << (d < 0 ? "-inff" : "+inff");
		else if (d > static_cast<double>(FLT_MAX) || d < -static_cast<double>(FLT_MAX))
			std::cout << "impossible";
		else
			std::cout << std::fixed << std::setprecision(precision)
					  << static_cast<float>(d) << "f";
		std::cout << std::endl;

		// double
		std::cout << "double: ";
		if (isNan(d))
			std::cout << "nan";
		else if (isInf(d))
			std::cout << (d < 0 ? "-inf" : "+inf");
		else
			std::cout << std::fixed << std::setprecision(precision) << d;
		std::cout << std::endl;
	}
}

void ScalarConverter::convert(const std::string &literal)
{
	Type type = detectType(literal);

	// An integer too big for an int is still a valid number: treat it as a double.
	long l = 0;
	if (type == INT)
	{
		errno = 0;
		l = std::strtol(literal.c_str(), NULL, 10);
		if (errno == ERANGE || l > INT_MAX || l < INT_MIN)
			type = DOUBLE;
	}

	double d = 0;
	switch (type)
	{
		case CHAR:
		{
			char c = (literal.length() == 3) ? literal[1] : literal[0];
			d = static_cast<double>(c);
			break;
		}
		case INT:
			d = static_cast<double>(static_cast<int>(l));
			break;
		case FLOAT:
			d = static_cast<double>(static_cast<float>(std::strtod(literal.c_str(), NULL)));
			break;
		case DOUBLE:
			d = std::strtod(literal.c_str(), NULL);
			break;
		case PSEUDO:
		{
			// strtod understands "nan", "+inf", "-inf"; strip the float suffix first.
			std::string s = literal;
			if (s == "nanf" || s == "+inff" || s == "-inff")
				s.erase(s.length() - 1);
			d = std::strtod(s.c_str(), NULL);
			break;
		}
		default:
			std::cout << "Error: invalid literal \"" << literal << "\"" << std::endl;
			return;
	}
	printAll(d, precisionOf(literal, type));
}
