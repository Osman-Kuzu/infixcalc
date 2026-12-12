#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace infixcalc {

enum class Kind { Number, Operator, LeftParen, RightParen };

struct Token {
    Kind kind;
    double value = 0.0;
    char op = '\0';
};

std::vector<Token> tokenize(const std::string& input) {
    std::vector<Token> tokens;
    for (std::size_t i = 0; i < input.size();) {
        const char c = input[i];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            ++i;
            continue;
        }
        if ((c >= '0' && c <= '9') || c == '.') {
            const std::size_t start = i;
            bool saw_digit = false;
            bool saw_dot = false;
            while (i < input.size() &&
                   ((input[i] >= '0' && input[i] <= '9') || input[i] == '.')) {
                if (input[i] == '.') {
                    if (saw_dot) throw std::runtime_error("invalid number");
                    saw_dot = true;
                } else {
                    saw_digit = true;
                }
                ++i;
            }
            if (!saw_digit) throw std::runtime_error("invalid number");
            const std::string text = input.substr(start, i - start);
            std::size_t parsed = 0;
            const double value = std::stod(text, &parsed);
            if (parsed != text.size() || !std::isfinite(value))
                throw std::runtime_error("invalid number");
            tokens.push_back({Kind::Number, value, '\0'});
            continue;
        }
        if (c == '(') tokens.push_back({Kind::LeftParen, 0.0, c});
        else if (c == ')') tokens.push_back({Kind::RightParen, 0.0, c});
        else if (c == '+' || c == '-' || c == '*' || c == '/')
            tokens.push_back({Kind::Operator, 0.0, c});
        else
            throw std::runtime_error("unknown character");
        ++i;
    }
    if (tokens.empty()) throw std::runtime_error("empty expression");
    return tokens;
}

int precedence(char op) {
    if (op == '~') return 3;  // Internal unary-minus operator.
    if (op == '*' || op == '/') return 2;
    return 1;
}

std::vector<Token> to_rpn(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    std::vector<char> operators;
    bool expects_operand = true;

    for (const Token& token : tokens) {
        if (token.kind == Kind::Number) {
            if (!expects_operand) throw std::runtime_error("missing operator");
            output.push_back(token);
            expects_operand = false;
        } else if (token.kind == Kind::LeftParen) {
            if (!expects_operand) throw std::runtime_error("missing operator");
            operators.push_back('(');
            expects_operand = true;
        } else if (token.kind == Kind::RightParen) {
            if (expects_operand) throw std::runtime_error("missing operand");
            while (!operators.empty() && operators.back() != '(') {
                output.push_back({Kind::Operator, 0.0, operators.back()});
                operators.pop_back();
            }
            if (operators.empty()) throw std::runtime_error("unbalanced parentheses");
            operators.pop_back();
            expects_operand = false;
        } else {
            char op = token.op;
            if (expects_operand) {
                if (op != '-') throw std::runtime_error("missing operand");
                op = '~';
            }
            while (!operators.empty() && operators.back() != '(' &&
                   (precedence(operators.back()) > precedence(op) ||
                    (precedence(operators.back()) == precedence(op) && op != '~'))) {
                output.push_back({Kind::Operator, 0.0, operators.back()});
                operators.pop_back();
            }
            operators.push_back(op);
            expects_operand = true;
        }
    }
    if (expects_operand) throw std::runtime_error("missing operand");
    while (!operators.empty()) {
        if (operators.back() == '(') throw std::runtime_error("unbalanced parentheses");
        output.push_back({Kind::Operator, 0.0, operators.back()});
        operators.pop_back();
    }
    return output;
}

double evaluate_rpn(const std::vector<Token>& rpn) {
    std::vector<double> values;
    for (const Token& token : rpn) {
        if (token.kind == Kind::Number) {
            values.push_back(token.value);
            continue;
        }
        if (token.op == '~') {
            if (values.empty()) throw std::runtime_error("missing operand");
            values.back() = -values.back();
            continue;
        }
        if (values.size() < 2) throw std::runtime_error("missing operand");
        const double right = values.back(); values.pop_back();
        const double left = values.back(); values.pop_back();
        double result = 0.0;
        switch (token.op) {
            case '+': result = left + right; break;
            case '-': result = left - right; break;
            case '*': result = left * right; break;
            case '/':
                if (right == 0.0) throw std::runtime_error("division by zero");
                result = left / right;
                break;
            default: throw std::runtime_error("invalid expression");
        }
        if (!std::isfinite(result)) throw std::runtime_error("result out of range");
        values.push_back(result);
    }
    if (values.size() != 1) throw std::runtime_error("invalid expression");
    return values.back();
}

double evaluate(const std::string& expression) {
    return evaluate_rpn(to_rpn(tokenize(expression)));
}

}  // namespace infixcalc

#ifndef INFIXCALC_TEST
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: infixcalc \"expression\"\n";
        return 2;
    }
    try {
        std::cout << std::setprecision(15) << infixcalc::evaluate(argv[1]) << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
#endif
