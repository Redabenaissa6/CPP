#include "BitcoinExchange.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <limits>

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
    : _database(other._database)
{
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        _database = other._database;
    return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
}

std::string BitcoinExchange::trim(const std::string &str)
{
    std::string::size_type first = str.find_first_not_of(" \t\r\n\f\v");
    if (first == std::string::npos)
        return ("");
    std::string::size_type last = str.find_last_not_of(" \t\r\n\f\v");
    return (str.substr(first, last - first + 1));
}

bool BitcoinExchange::isLeapYear(int year)
{
    return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
}

bool BitcoinExchange::isValidDate(const std::string &date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return (false);

    for (std::string::size_type i = 0; i < date.size(); ++i)
    {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
            return (false);
    }

    int year = 0;
    for (int i = 0; i < 4; ++i)
        year = year * 10 + (date[i] - '0');

    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day = (date[8] - '0') * 10 + (date[9] - '0');

    if (year == 0 || month < 1 || month > 12 || day < 1)
        return (false);

    const int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                              31, 31, 30, 31, 30, 31};

    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year))
        maxDay = 29;

    return (day <= maxDay);
}

bool BitcoinExchange::parseNumber(const std::string &str, double &number)
{
    std::istringstream ss(str);
    char extra;

    if (!(ss >> number) || (ss >> extra))
        return (false);

    // Also reject NaN and infinity, without C++11 functions.
    const double max = std::numeric_limits<double>::max();
    return (number >= -max && number <= max);
}

void BitcoinExchange::loadDatabase(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("could not open database.");

    std::string line;
    if (!std::getline(file, line) || trim(line) != "date,exchange_rate")
        throw std::runtime_error("invalid database header.");

    // Build a temporary map so a failed reload leaves the old map intact.
    std::map<std::string, double> database;

    while (std::getline(file, line))
    {
        if (trim(line).empty())
            continue;
        std::string::size_type pos = line.find(',');
        if (pos == std::string::npos)
            throw std::runtime_error("invalid database line => " + line);

        std::string date = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));
        double rate;

        if (!isValidDate(date) || !parseNumber(value, rate) || rate < 0)
            throw std::runtime_error("invalid database line => " + line);
        database[date] = rate;
    }

    if (file.bad() || !file.eof())
        throw std::runtime_error("could not read database.");
    if (database.empty())
        throw std::runtime_error("empty database.");

    _database.swap(database);
}

double BitcoinExchange::getRate(const std::string &date) const
{
    if (!isValidDate(date))
        throw std::runtime_error("bad date => " + date);

    std::map<std::string, double>::const_iterator it;
    it = _database.upper_bound(date);

    if (it == _database.begin())
        throw std::runtime_error("no earlier date available => " + date);

    --it;
    return (it->second);
}

void BitcoinExchange::processLine(const std::string &line) const
{
    std::string::size_type pos = line.find('|');

    if (pos == std::string::npos)
        throw std::runtime_error("bad input => " + line);

    std::string date = trim(line.substr(0, pos));
    std::string value = trim(line.substr(pos + 1));
    double amount;

    if (!isValidDate(date) || !parseNumber(value, amount))
        throw std::runtime_error("bad input => " + line);

    if (amount < 0)
        throw std::runtime_error("not a positive number.");
    if (amount > 1000)
        throw std::runtime_error("too large a number.");

    double rate = getRate(date);
    if (amount > 1 && rate > std::numeric_limits<double>::max() / amount)
        throw std::runtime_error("result is too large.");

    std::cout << date << " => " << amount << " = "
              << amount * rate << std::endl;
}

void BitcoinExchange::processInput(const std::string &filename) const
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("could not open file.");

    std::string line;
    bool firstLine = true;

    while (std::getline(file, line))
    {
        if (firstLine)
        {
            firstLine = false;
            if (trim(line) == "date | value")
                continue;
        }

        try
        {
            processLine(line);
        }
        catch (const std::runtime_error &e)
        {
            // Report the invalid line and continue processing the file.
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    if (file.bad() || !file.eof())
        throw std::runtime_error("could not read input file.");
    if (firstLine)
        std::cout << "Error: empty input file." << std::endl;
}
