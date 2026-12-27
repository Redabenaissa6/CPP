#include "RPN.hpp"
#include <sstream>
#include <stdexcept>
#include <climits>

RPN::RPN()
{
}

RPN::RPN(const RPN &other) : _stack(other._stack)
{
}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        _stack = other._stack;
    return (*this);
}

RPN::~RPN()
{
}

bool RPN::isOperator(const std::string &token)
{
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

// Check integer limits before performing arithmetic.
int RPN::calculate(int left, int right, char op)
{
    if (op == '+')
    {
        if ((right > 0 && left > INT_MAX - right)
            || (right < 0 && left < INT_MIN - right))
            throw std::runtime_error("integer overflow");
        return (left + right);
    }
    if (op == '-')
    {
        if ((right > 0 && left < INT_MIN + right)
            || (right < 0 && left > INT_MAX + right))
            throw std::runtime_error("integer overflow");
        return (left - right);
    }
    if (op == '*')
    {
        if ((left > 0 && right > 0 && left > INT_MAX / right)
            || (left > 0 && right < 0 && right < INT_MIN / left)
            || (left < 0 && right > 0 && left < INT_MIN / right)
            || (left < 0 && right < 0 && left < INT_MAX / right))
            throw std::runtime_error("integer overflow");
        return (left * right);
    }
    if (op == '/')
    {
        if (right == 0)
            throw std::runtime_error("division by zero");
        if (left == INT_MIN && right == -1)
            throw std::runtime_error("integer overflow");
        return (left / right);
    }
    throw std::runtime_error("invalid operator");
}

int RPN::evaluate(const std::string &expression)
{
    while (!_stack.empty())
        _stack.pop();

    std::istringstream input(expression);
    std::string token;

    while (input >> token)
    {
        if (token.size() == 1 && token[0] >= '0' && token[0] <= '9')
            _stack.push(token[0] - '0');
        else if (isOperator(token))
        {
            if (_stack.size() < 2)
                throw std::runtime_error("not enough operands");

            // The right operand is on top; subtraction/division need this order.
            int right = _stack.top();
            _stack.pop();
            int left = _stack.top();
            _stack.pop();
            _stack.push(calculate(left, right, token[0]));
        }
        else
            throw std::runtime_error("invalid token: " + token);
    }

    if (_stack.size() != 1)
        throw std::runtime_error("invalid expression");

    return (_stack.top());
}
