#include "ScalarConverter.hpp"


// number of digits to print after the dot (at least 1)
static int getPrecision(const std::string &literal)
{
    size_t dot = literal.find('.');

    if (dot == std::string::npos)
        return 1;
    int precision = literal.length() - dot - 1;
    if (literal[literal.length() - 1] == 'f')
        precision--;
    return precision < 1 ? 1 : precision;
}

static void printImpossible()
{
    std::cout << "char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
}

static void printChar(double value)
{
    if (value < std::numeric_limits<char>::min()
        || value > std::numeric_limits<char>::max())
    {
        std::cout << "char: impossible" << std::endl;
        return;
    }
    int code = static_cast<int>(value);
    if (!std::isprint(static_cast<unsigned char>(code)))
        std::cout << "char: Non displayable" << std::endl;
    else
        std::cout << "char: '" << static_cast<char>(code) << "'" << std::endl;
}

static void printInt(double value)
{
    if (value < std::numeric_limits<int>::min()
        || value > std::numeric_limits<int>::max())
        std::cout << "int: impossible" << std::endl;
    else
        std::cout << "int: " << static_cast<int>(value) << std::endl;
}

void handleChar(const std::string &literal)
{
    char c = literal[0];

    std::cout << "char: '" << c << "'" << std::endl;
    std::cout << "int: " << static_cast<int>(c) << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "float: " << static_cast<float>(c) << "f" << std::endl;
    std::cout << "double: " << static_cast<double>(c) << std::endl;
}

void handleInt(const std::string &literal)
{
    errno = 0;
    long value = std::strtol(literal.c_str(), NULL, 10);

    if (errno == ERANGE
        || value < std::numeric_limits<int>::min()
        || value > std::numeric_limits<int>::max())
    {
        handleDouble(literal);
        return;
    }
    int number = static_cast<int>(value);

    printChar(static_cast<double>(number));
    std::cout << "int: " << number << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "float: " << static_cast<float>(number) << "f" << std::endl;
    std::cout << "double: " << static_cast<double>(number) << std::endl;
}

void handleFloat(const std::string &literal)
{
    errno = 0;
    double value = std::strtod(literal.c_str(), NULL);

    if (errno == ERANGE
        || value > std::numeric_limits<float>::max()
        || value < -std::numeric_limits<float>::max())
    {
        printImpossible();
        return;
    }
    float number = static_cast<float>(value);

    printChar(static_cast<double>(number));
    printInt(static_cast<double>(number));
    std::cout << std::fixed << std::setprecision(getPrecision(literal));
    std::cout << "float: " << number << "f" << std::endl;
    std::cout << "double: " << static_cast<double>(number) << std::endl;
}

void handleDouble(const std::string &literal)
{
    errno = 0;
    double number = std::strtod(literal.c_str(), NULL);

    if (errno == ERANGE)
    {
        printImpossible();
        return;
    }
    printChar(number);
    printInt(number);
    std::cout << std::fixed << std::setprecision(getPrecision(literal));
    if (number > std::numeric_limits<float>::max()
        || number < -std::numeric_limits<float>::max())
        std::cout << "float: impossible" << std::endl;
    else
        std::cout << "float: " << static_cast<float>(number) << "f" << std::endl;
    std::cout << "double: " << number << std::endl;
}
