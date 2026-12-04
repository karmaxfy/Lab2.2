#include "alg.h"
#include "table.h"
#include <iostream>
#include <iomanip>
#include "array.h"
void hashDemo(Input& input, const std::string& method) {
    if (method != "linear" && method != "double") throw std::runtime_error("выберите linear или double");
    HashTable<std::string> table(10, method == "linear" ? Method::Linear : Method::Double);
    std::string op;
    while (input.next(op)) {
        if (op == "SIZE") { std::cout << table.size() << '\n'; continue; }
        if (op == "CAP") { std::cout << table.capacity() << '\n'; continue; }
        auto key = input.token();
        if (op == "PUT") table.put(key, input.token());
        else if (op == "ADD") { if (!table.get(key)) table.put(key, key); }
        else if (op == "DEL") table.erase(key);
        else if (op == "GET") { auto value = table.get(key); std::cout << (value ? *value : "-1") << '\n'; }
        else if (op == "HAS") std::cout << (table.get(key) ? "true" : "false") << '\n';
        else throw std::runtime_error("неизвестная команда таблицы");
    }
}
void benchmark() {
    Array<std::string> keys;
    std::uint32_t random = 29;
    for (std::size_t i = 0; i < 8500; ++i) {
        random = random * 1664525u + 1013904223u;
        keys.push(std::to_string(random) + "-" + std::to_string(i));
    }
    std::cout << "method load insert hit miss\n" << std::fixed << std::setprecision(3);
    for (auto method : {Method::Linear, Method::Double}) {
        for (std::size_t n : {5000, 7500, 8500}) {
            HashTable<bool> table(10000, method);
            for (std::size_t i = 0; i < n; ++i) table.put(keys[i], true);
            double insert = double(table.probes)/n;
            table.probes = 0;
            for (std::size_t i = 0; i < n; ++i) table.get(keys[i]);
            double hit = double(table.probes)/n;
            table.probes = 0;
            for (std::size_t i = 0; i < n; ++i) table.get("?" + keys[i]);
            std::cout << (method == Method::Linear ? "linear" : "double") << ' '
                << n/100 << "% " << insert << ' ' << hit << ' ' << double(table.probes)/n << '\n';
        }
    }
}
