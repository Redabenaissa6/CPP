#include "PmergeMe.hpp"

PmergeMe::PmergeMe() : vect_time(0), deq_time(0)
{
}

PmergeMe::PmergeMe(const PmergeMe &other)
    : numbers(other.numbers),vect_time(other.vect_time), deq_time(other.deq_time)
{
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        numbers = other.numbers;
        vect_time = other.vect_time;
        deq_time = other.deq_time;
    }
    return (*this);
}

PmergeMe::~PmergeMe()
{
}

std::vector<int>& PmergeMe::GetNumbers()
{
    return numbers;
}

double& PmergeMe::GetDeq_time()
{
    return deq_time;
}

double& PmergeMe::GetVect_time()
{
    return vect_time;
}

void printVector(const std::string &name, const std::vector<int> &numbers)
{
    std::cout << name;
    std::size_t i = 0;
    while (i < numbers.size())
    {
        std::cout << numbers[i] << " ";
        i++;
    }
    std::cout << std::endl;
}

std::vector<int> recur(std::vector<int> &numbers)
{
    // Base case
    if (numbers.size() <= 1)
        return numbers;

    std::vector<std::pair<int, int> > PairedNumbers;
    std::vector<int> larger;
    std::vector<int> pend;
    std::vector<int> pendPartners;

    bool hasStraggler = false;
    int straggler = 0;

    // 1. Create pairs
    std::size_t i = 0;
    while (i + 1 < numbers.size())
    {
        if (numbers[i] > numbers[i + 1])
            PairedNumbers.push_back(std::make_pair(numbers[i + 1], numbers[i]));
        else
            PairedNumbers.push_back(std::make_pair(numbers[i], numbers[i + 1]));

        i += 2;
    }
    

    // 2. Extract straggler
    if (i < numbers.size())
    {
        hasStraggler = true;
        straggler = numbers[i];
    }

    // 3. Build larger
    i = 0;
    while (i < PairedNumbers.size())
    {
        larger.push_back(PairedNumbers[i].second);
        i++;
    }

    // 4. Recursively sort larger
    std::vector<int> mainChain = recur(larger);

    // 5. Build pend in mainChain order
    std::vector<bool> used(PairedNumbers.size(), false);

    std::size_t k = 0;
    while (k < mainChain.size()) // mainChain.size() = 2
    {
        std::size_t j = 0;
        // k = 1 and j = 0
        while (j < PairedNumbers.size()) //PairedNumbers.size() = 2
        {   // (mainchain[0]=6) == PairedNumbers[0].second=6  &&  false (first cycle of the loop)
            //(mainchain[1]=7) == PairedNumbers[1].second=7   &&  false (second cycle of the loop)
            if (mainChain[k] == PairedNumbers[j].second && !used[j])
            {
                pend.push_back(PairedNumbers[j].first);
                pendPartners.push_back(PairedNumbers[j].second);
                used[j] = true;
                break;
            }
            j++;
        }
        k++;
    }

    // Remember how many pend elements have partners
    std::size_t pairedPendCount = pend.size();

    // 6. Add straggler to pend
    if (hasStraggler)
        pend.push_back(straggler);

    // 8. Insert first pending element at the beginning
    if (pairedPendCount > 0)
        mainChain.insert(mainChain.begin(), pend[0]);

    // 9. Insert remaining paired elements in Jacobsthal order
    std::size_t jacobPrev = 1;
    std::size_t jacobCurr = 3;

    while (jacobPrev < pairedPendCount)
    {
        std::size_t groupEnd = jacobCurr; // jacobCurr = 3, jacobPrev = 1, groupEnd = 3 second cycle of the loop is 
        if (groupEnd > pairedPendCount) // groupEnd = 3 > pairedPendCount = 2 
            groupEnd = pairedPendCount; // groupEnd = 2

        std::size_t p = groupEnd; // p = 2

        while (p > jacobPrev) // p = 2 > jacobPrev = 1 
        {
            p--;
            if (p == 0)
                continue;

            std::vector<int>::iterator partnerPos;
            partnerPos = std::lower_bound(mainChain.begin(),mainChain.end(),pendPartners[p]);

            std::vector<int>::iterator pos;
            pos = std::lower_bound(mainChain.begin(),partnerPos,pend[p]);

            mainChain.insert(pos, pend[p]);
        }

        jacobPrev = jacobCurr; // jacobPrev = 3
        jacobCurr = jacobCurr + 2 * jacobPrev;  // jacobCurr = 3 + 2 * 3 = 9
        
    }

    // 10. Insert straggler using the entire chain
    if (hasStraggler)
    {
        std::vector<int>::iterator pos;
        pos = std::lower_bound(mainChain.begin(),mainChain.end(),straggler);

        mainChain.insert(pos, straggler);
    }

    return mainChain;
}

std::deque<int> recurDeque(std::deque<int>& numbers)
{
    // Base case
    if (numbers.size() <= 1)
        return numbers;

    std::deque<std::pair<int, int> > PairedNumbers;
    std::deque<int> larger;
    std::deque<int> pend;
    std::deque<int> pendPartners;

    bool hasStraggler = false;
    int straggler = 0;

    // 1. Create pairs
    std::size_t i = 0;
    while (i + 1 < numbers.size())
    {
        if (numbers[i] > numbers[i + 1])
            PairedNumbers.push_back(
                std::make_pair(numbers[i + 1], numbers[i]));
        else
            PairedNumbers.push_back(
                std::make_pair(numbers[i], numbers[i + 1]));

        i += 2;
    }

    // 2. Extract straggler
    if (i < numbers.size())
    {
        hasStraggler = true;
        straggler = numbers[i];
    }

    // 3. Build larger
    i = 0;
    while (i < PairedNumbers.size())
    {
        larger.push_back(PairedNumbers[i].second);
        i++;
    }

    // 4. Recursively sort larger
    std::deque<int> mainChain = recurDeque(larger);

    // 5. Build pend in mainChain order
    std::deque<bool> used(PairedNumbers.size(), false);

    std::size_t k = 0;
    while (k < mainChain.size())
    {
        std::size_t j = 0;

        while (j < PairedNumbers.size())
        {
            if (mainChain[k] == PairedNumbers[j].second && !used[j])
            {
                pend.push_back(PairedNumbers[j].first);
                pendPartners.push_back(PairedNumbers[j].second);
                used[j] = true;
                break;
            }
            j++;
        }
        k++;
    }

    // Remember how many pend elements have partners
    std::size_t pairedPendCount = pend.size();

    // 6. Add straggler to pend
    if (hasStraggler)
        pend.push_back(straggler);

    // 7. Insert first pending element at the beginning
    if (pairedPendCount > 0)
        mainChain.insert(mainChain.begin(), pend[0]);


     // 9. Insert remaining paired elements in Jacobsthal order
    std::size_t jacobPrev = 1;
    std::size_t jacobCurr = 3;

    while (jacobPrev < pairedPendCount)
    {
        std::size_t groupEnd = jacobCurr; // jacobCurr = 3, jacobPrev = 1, groupEnd = 3 second cycle of the loop is 
        if (groupEnd > pairedPendCount) // groupEnd = 3 > pairedPendCount = 2 
            groupEnd = pairedPendCount; // groupEnd = 2

        std::size_t p = groupEnd; // p = 2

        while (p > jacobPrev) // p = 2 > jacobPrev = 1 
        {
            p--;

            if (p == 0)
                continue;

            std::deque<int>::iterator partnerPos;
            partnerPos = std::lower_bound(mainChain.begin(),mainChain.end(),pendPartners[p]);

            std::deque<int>::iterator pos;
            pos = std::lower_bound(mainChain.begin(),partnerPos,pend[p]);

            mainChain.insert(pos, pend[p]);
        }

        jacobPrev = jacobCurr; // jacobPrev = 3
        jacobCurr = jacobCurr + 2 * jacobPrev;  // jacobCurr = 3 + 2 * 3 = 9
        
    }

    // 10. Insert straggler using the entire chain
    if (hasStraggler)
    {
        std::deque<int>::iterator pos;
        pos = std::lower_bound(mainChain.begin(),mainChain.end(),straggler);

        mainChain.insert(pos, straggler);
    }

    return mainChain;
}