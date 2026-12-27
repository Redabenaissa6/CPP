#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>

class BitcoinExchange
{
    private:
        std::map<std::string, double> _database;

        static std::string trim(const std::string &str);
        static bool isLeapYear(int year);
        static bool isValidDate(const std::string &date);
        static bool parseNumber(const std::string &str, double &number);

        void processLine(const std::string &line) const;

    public:
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        void loadDatabase(const std::string &filename);
        double getRate(const std::string &date) const;
        void processInput(const std::string &filename) const;
};

#endif
