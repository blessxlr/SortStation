#include <iostream>
#include <string>
#include <stack>

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}
bool isLeftAssociative(char op) {
    if (op == '^') return false;  
    return true;                  
}
std::string shuntingYard(const std::string& expression) {
    std::string output;        
    std::stack<char> opStack; 

    for (size_t i = 0; i < expression.length(); ++i) {
        char token = expression[i];

        if (token == ' ')
            continue;

        if (isDigit(token) || token == '.') {
            while (i < expression.length() && (isDigit(expression[i]) || expression[i] == '.')) {
                output += expression[i];
                ++i;
            }
            --i;                  
            output += ' ';       
        }
        else if (isOperator(token)) {
            while (!opStack.empty() && opStack.top() != '(' &&
                   (precedence(opStack.top()) > precedence(token) ||
                    (precedence(opStack.top()) == precedence(token) && isLeftAssociative(token)))) {
                output += opStack.top();
                output += ' ';
                opStack.pop();
            }
            opStack.push(token);
        }
        else if (token == '(') {
            opStack.push(token);
        }
        else if (token == ')') {
            while (!opStack.empty() && opStack.top() != '(') {
                output += opStack.top();
                output += ' ';
                opStack.pop();
            }
            if (!opStack.empty() && opStack.top() == '(')
                opStack.pop();
        }
    }
    while (!opStack.empty()) {
        output += opStack.top();
        output += ' ';
        opStack.pop();
    }

    return output;
}

int main() {
    std::string expr = "3 + 4 * 2 / ( 1 - 5 ) ^ 2 ^ 3";

    std::cout << "Инфикс: " << expr << std::endl;

    std::string rpn = shuntingYard(expr);

    std::cout << "RPN:    " << rpn << std::endl;

    return 0;
}
