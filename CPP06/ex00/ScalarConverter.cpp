#include "ScalarConverter.hpp"
#include <iostream>
#include <cctype>


static bool isChar(const std::string &s)
{
    return (s.length() == 1
        && !std::isdigit(static_cast<unsigned char>(s[0]))
        && std::isprint(static_cast<unsigned char>(s[0])));
}


static bool isDouble(const std::string &s)
{
    size_t i = 0;
    bool dot = false;
    bool digit = false;

    if (!s.empty() && (s[0] == '+' || s[0] == '-'))
        i = 1;
    for (; i < s.length(); i++)
    {
        if (s[i] == '.' && !dot)
            dot = true;
        else if (std::isdigit(static_cast<unsigned char>(s[i])))
            digit = true;
        else
            return false;
    }
    return digit;
}

static bool isInt(const std::string &s)
{
    return (isDouble(s) && s.find('.') == std::string::npos);
}

static bool isFloat(const std::string &s)
{
    return (s.length() > 1 && s[s.length() - 1] == 'f'
        && s.find('.') != std::string::npos
        && isDouble(s.substr(0, s.length() - 1)));
}

void ScalarConverter::convert(const std::string &literal)
{
    if (literal.empty())
        std::cout << "Error: empty input" << std::endl;
    else if (literal == "nan" || literal == "nanf")
        std::cout << "char: impossible\nint: impossible\nfloat: nanf\ndouble: nan\n";
    else if (literal == "+inf" || literal == "+inff")
        std::cout << "char: impossible\nint: impossible\nfloat: +inff\ndouble: +inf\n";
    else if (literal == "-inf" || literal == "-inff")
        std::cout << "char: impossible\nint: impossible\nfloat: -inff\ndouble: -inf\n";
    else if (isChar(literal))
        handleChar(literal);
    else if (isInt(literal))
        handleInt(literal);
    else if (isFloat(literal))
        handleFloat(literal);
    else if (isDouble(literal))
        handleDouble(literal);
    else
        std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
}
