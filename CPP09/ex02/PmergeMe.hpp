#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <string>
#include <iostream>
#include <cstdlib>
#include <climits>
#include <cerrno>
#include <vector>
#include <ctime>
#include <iomanip>
#include <deque>



class PmergeMe
{
    private:
        std::vector<int> numbers;
        double vect_time;
		double deq_time;
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

        double& GetVect_time();
        double& GetDeq_time();
        std::vector<int>& GetNumbers();
    
};

bool ValidateInput(const std::string &input);
bool ParseInput(int argc, char **argv, std::vector<int> &numbers);
void printVector(const std::string &name, const std::vector<int> &numbers);
std::vector<int> recur(std::vector<int> &numbers);
std::deque<int> recurDeque(std::deque<int>& numbers);