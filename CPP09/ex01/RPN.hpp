#ifndef RPN_HPP
# define RPN_HPP

# include <stack>
# include <list>
# include <string>

class RPN
{
    private:
        // Use list, not stack's default deque: deque is reserved for ex02.
        std::stack<int, std::list<int> > _stack;

        static bool isOperator(const std::string &token);
        static int calculate(int left, int right, char op);

    public:
        RPN();
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN();

        int evaluate(const std::string &expression);
};

#endif
