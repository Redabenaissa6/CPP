#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP


#include <string>
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cerrno>
#include <limits>
#include <cctype>

class ScalarConverter
{
    private:
        ScalarConverter();
        ScalarConverter(ScalarConverter const &other);
        ScalarConverter &operator=(ScalarConverter const &other);
        ~ScalarConverter();
        

    public:
        static void convert(const std::string &literal);
};

void handleChar(const std::string &literal);
void handleInt(const std::string &literal);
void handleFloat(const std::string &literal);
void handleDouble(const std::string &literal);

#endif
