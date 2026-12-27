#include "PmergeMe.hpp"

bool ValidateInput(const std::string &input)
{
    if (input.empty())
        return false;

    for (std::size_t i = 0; i < input.length(); i++)
    {
        if (input[i] < '0' || input[i] > '9')
            return false;
    }

    return true;
}

bool ParseInput(int argc, char **argv, std::vector<int> &numbers)
{
    if (argc < 2)
        return false;

    for (int i = 1; i < argc; i++)
    {
        std::string input(argv[i]);

        if (!ValidateInput(input))
            return false;

        errno = 0;
        char *end;
        long value = std::strtol(input.c_str(), &end, 10);

        if (errno == ERANGE || *end != '\0')
            return false;

        if (value <= 0 || value > INT_MAX)
            return false;

        numbers.push_back(static_cast<int>(value));
    }

    return true;
}

double nowInMicroseconds()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (static_cast<double>(ts.tv_sec) * 1000000.0)
        + (static_cast<double>(ts.tv_nsec) / 1000.0);
}

void printDeque(const std::string &message, const std::deque<int> &deq)
{
    std::cout << message;
    for (std::deque<int>::const_iterator it = deq.begin();
         it != deq.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

int main(int argc, char **argv)
{
    PmergeMe data;

    if (!ParseInput(argc, argv, data.GetNumbers()))
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    printVector("Before: ", data.GetNumbers());

    // Vector timing
    double startVect = nowInMicroseconds();

    std::vector<int> vect(data.GetNumbers());
    vect = recur(vect);

    double endVect = nowInMicroseconds();

    data.GetVect_time() = endVect - startVect;

    // Deque timing
    double startDeq = nowInMicroseconds();

    std::deque<int> deq(data.GetNumbers().begin(),data.GetNumbers().end()); // why didnt we insurt it not unlike the vector?
    deq = recurDeque(deq);

    double endDeq = nowInMicroseconds();

    data.GetDeq_time() = endDeq - startDeq;

    // Print results
    if (vect != std::vector<int>(deq.begin(), deq.end()))
    {
        std::cerr << "Sorting results differ!" << std::endl;
        return 1;
    }   
    printVector("After: ", vect);

    std::cout << std::fixed << std::setprecision(5)
        << "Time to process a range of "
        << data.GetNumbers().size()
        << " elements with std::vector : "
        << data.GetVect_time() << " us" << std::endl;

    std::cout << std::fixed << std::setprecision(5)
        << "Time to process a range of "
        << data.GetNumbers().size()
        << " elements with std::deque : "
        << data.GetDeq_time() << " us" << std::endl;

    return 0;
}