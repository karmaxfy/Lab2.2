#include "alg.h"
#include "stack.h"
#include <limits>
#include <stdexcept>

int baseball(Input& input) {
    Stack scores;
    std::size_t count = 0;
    int sum = 0;
    const auto max = std::numeric_limits<int>::max();
    std::string op;
    while (input.next(op)) {
        int score;
        if (op == "C") {
            if (!count) throw std::runtime_error("для C нужен предыдущий счёт");
            sum -= parseNumber(scores.pop());
            --count;
            continue;
        } else if (op == "D") {
            if (!count) throw std::runtime_error("для D нужен предыдущий счёт");
            auto last = parseNumber(scores.top());
            if (last > max / 2) throw std::runtime_error("переполнение");
            score = 2 * last;
        } else if (op == "+") {
            if (count < 2) throw std::runtime_error("для + нужны два счёта");
            auto last = scores.pop();
            int a = parseNumber(last);
            int b = parseNumber(scores.top());
            if (a > max - b) throw std::runtime_error("переполнение");
            score = a + b;
            scores.push(last);
        } else {
            score = parseNumber(op);
            if (score <= 0) throw std::runtime_error("очки должны быть положительными");
        }
        if (score > max - sum) throw std::runtime_error("переполнение суммы");
        scores.push(std::to_string(score));
        ++count;
        sum += score;
    }
    return sum;
}
