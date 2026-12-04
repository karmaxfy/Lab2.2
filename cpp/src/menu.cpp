#include "menu.h"
#include "alg.h"
#include "file.h"
#include <iostream>
#include <stdexcept>

using namespace std;

struct Back {};

string ask(const string& prompt) {
    cout << prompt << flush;
    string line;
    if (!getline(cin, line) || line == "BACK" || line == "exit") throw Back{};
    return line;
}

int menuNumber(const string& choice) {
    if (choice == "6.1") return 61;
    if (choice == "6.2") return 62;
    if (choice.size() == 1 && choice[0] >= '0' && choice[0] <= '9')
        return choice[0] - '0';
    return -1;
}

void run(int choice) {
    switch (choice) {
        case 1: {
            Input input(ask("Операции: "));
            cout << baseball(input) << '\n';
            break;
        }
        case 2: {
            string path = ask("Файл: ");
            while (true) fileQuery(path, ask("Запрос (BACK - меню): "));
        }
        case 3: {
            string first = ask("Первый геном: ");
            string second = ask("Второй геном: ");
            Input input(first + " " + second);
            cout << genome(input) << '\n';
            break;
        }
        case 4: {
            string text = ask("Количество слов: ");
            Input count(text);
            auto n = count.size();
            count.end();
            for (size_t i = 0; i < n; ++i) text += "\n" + ask("Слово: ");
            text += "\n" + ask("Текст: ");
            Input input(text);
            cout << stress(input) << '\n';
            break;
        }
        case 5: {
            Input input(ask("Ключи дерева: "));
            tree(input);
            break;
        }
        case 6:
        case 61:
        case 62: {
            string method = ask("Метод (linear / double / bench): ");
            if (method == "bench") {
                benchmark();
                break;
            }
            string text;
            while (true) {
                string line = ask("Команда (END - выполнить): ");
                if (line == "END") break;
                text += line + "\n";
            }
            Input input(text);
            hashDemo(input, method);
            break;
        }
        case 7: {
            string text = ask("Ёмкость и число запросов: ");
            Input header(text);
            header.size();
            auto n = header.size();
            header.end();
            for (size_t i = 0; i < n; ++i) text += "\n" + ask("Запрос: ");
            Input input(text);
            lru(input);
            break;
        }
        default:
            cout << "Нет такого задания\n";
    }
}

void runMenu() {
    while (true) {
        cout << "\n1. Бейсбол\n2. Множество\n3. Геном\n4. Ударения\n"
                "5. Чтение змейкой\n6.1. Хеширование\n6.2. Реструктуризация\n"
                "7. LRU-кэш\n0. Выход\nВыбор: " << flush;
        string choice;
        if (!getline(cin, choice) || choice == "0") return;
        try { run(menuNumber(choice)); }
        catch (const Back&) { if (!cin) return; }
        catch (const exception& e) { cout << "Ошибка: " << e.what() << '\n'; }
    }
}
