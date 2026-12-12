#define INFIXCALC_TEST
#include "infixcalc.cpp"

#include <cassert>
#include <cmath>
#include <string>

int main() {
    using infixcalc::evaluate;
    assert(evaluate("2+3*4") == 14.0);
    assert(evaluate("(2+3)*4") == 20.0);
    assert(evaluate("-2 * (3 + 0.5)") == -7.0);
    assert(evaluate("--2") == 2.0);
    assert(evaluate("8/4/2") == 1.0);
    assert(evaluate(".5 + 2.") == 2.5);
    assert(std::abs(evaluate("1/3") - (1.0 / 3.0)) < 1e-14);

    const auto throws = [](const std::string& expression, const std::string& expected) {
        try {
            (void)evaluate(expression);
        } catch (const std::runtime_error& error) {
            return expected == error.what();
        }
        return false;
    };
    assert(throws("1/0", "division by zero"));
    assert(throws("(1+2", "unbalanced parentheses"));
    assert(throws("1+2)", "unbalanced parentheses"));
    assert(throws("1$2", "unknown character"));
    assert(throws("", "empty expression"));
    assert(throws("1..2", "invalid number"));
    assert(throws("2(3)", "missing operator"));
    assert(throws("1+", "missing operand"));
    return 0;
}
