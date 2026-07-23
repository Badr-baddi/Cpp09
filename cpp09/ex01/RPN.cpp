#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN& other) : _stack(other._stack) {}

RPN& RPN::operator=(const RPN& other) {
    if (this != &other) {
        this->_stack = other._stack;
    }
    return *this;
}

RPN::~RPN() {}

bool RPN::isOperator(char c) const {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

bool RPN::applyOperation(char op) {
    if (_stack.size() < 2)
        return false;

    double right = _stack.top();
    _stack.pop();
    double left = _stack.top();
    _stack.pop();

    if (op == '+')
        _stack.push(left + right);
    else if (op == '-')
        _stack.push(left - right);
    else if (op == '*')
        _stack.push(left * right);
    else if (op == '/') {
        if (right == 0)
            return false;
        _stack.push(left / right);
    }
    return true;
}

void RPN::evaluate(const std::string& expression) {
    std::istringstream iss(expression);
    std::string token;

    while (iss >> token) {
        if (token.length() != 1) {
            std::cerr << "Error" << std::endl;
            return;
        }

        char c = token[0];

        if (std::isdigit(c)) {
            _stack.push(c - '0');
        } else if (isOperator(c)) {
            if (!applyOperation(c)) {
                std::cerr << "Error" << std::endl;
                return;
            }
        } else {
            std::cerr << "Error" << std::endl;
            return;
        }
    }

    if (_stack.size() != 1) {
        std::cerr << "Error" << std::endl;
        return;
    }

    std::cout << _stack.top() << std::endl;
}