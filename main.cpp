#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <clocale>
#include <exception>

using namespace std;

struct Number {
    string value;
    int base;
    uint64_t decimalValue;
};

bool isValidBase(int base) {
    return base >= 1 && base <= 16;
}

int digitValue(char c) {
    c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

bool validateNumber(const string& value, int base) {
    if (value.empty() || !isValidBase(base)) return false;

    // Основание 1 обрабатывается как унарная система:
    // положительное число N записывается N символами '1'.
    if (base == 1) {
        for (char c : value) {
            if (c != '1') return false;
        }
        return true;
    }

    for (char c : value) {
        int d = digitValue(c);
        if (d < 0 || d >= base) return false;
    }
    return true;
}

bool toDecimal(const string& value, int base, uint64_t& result) {
    if (!validateNumber(value, base)) return false;

    if (base == 1) {
        result = static_cast<uint64_t>(value.size());
        return result > 0;
    }

    result = 0;
    for (char c : value) {
        int d = digitValue(c);

        if (result > (numeric_limits<uint64_t>::max() -
                      static_cast<uint64_t>(d)) /
                         static_cast<uint64_t>(base)) {
            return false;
        }

        result = result * static_cast<uint64_t>(base) +
                 static_cast<uint64_t>(d);
    }

    return result > 0;
}

bool fromDecimal(uint64_t value, int base, string& result) {
    if (!isValidBase(base)) return false;

    const string digits = "0123456789ABCDEF";

    if (base == 1) {
        const uint64_t maxUnaryLength = 100000;
        if (value == 0 || value > maxUnaryLength) return false;

        result.assign(static_cast<size_t>(value), '1');
        return true;
    }

    if (value == 0) {
        result = "0";
        return true;
    }

    vector<char> output;

    while (value > 0) {
        output.push_back(digits[value % static_cast<uint64_t>(base)]);
        value /= static_cast<uint64_t>(base);
    }

    reverse(output.begin(), output.end());
    result.assign(output.begin(), output.end());
    return true;
}

bool readPositiveInteger(const string& prompt, uint64_t& value) {
    string input;

    while (true) {
        cout << prompt;
        if (!getline(cin, input)) return false;

        bool onlyDigits = !input.empty();

        for (unsigned char c : input) {
            if (!isdigit(c)) {
                onlyDigits = false;
                break;
            }
        }

        if (!onlyDigits) {
            cout << "Ошибка: введите положительное целое число.\n";
            continue;
        }

        try {
            size_t pos = 0;
            unsigned long long temp = stoull(input, &pos);

            if (pos != input.size() || temp == 0) {
                cout << "Ошибка: число должно быть положительным.\n";
                continue;
            }

            value = static_cast<uint64_t>(temp);
            return true;
        } catch (const exception&) {
            cout << "Ошибка: число выходит за допустимый диапазон.\n";
        }
    }
}

int readBase(const string& prompt) {
    string input;

    while (true) {
        cout << prompt;
        if (!getline(cin, input)) return -1;

        bool onlyDigits = !input.empty();

        for (unsigned char c : input) {
            if (!isdigit(c)) {
                onlyDigits = false;
                break;
            }
        }

        if (!onlyDigits) {
            cout << "Ошибка: введите целое число от 1 до 16.\n";
            continue;
        }

        try {
            size_t pos = 0;
            int base = stoi(input, &pos);

            if (pos == input.size() && isValidBase(base)) {
                return base;
            }
        } catch (const exception&) {
            // Некорректное или слишком большое значение.
        }

        cout << "Ошибка: основание должно быть от 1 до 16.\n";
    }
}

Number readNumber(const string& prompt) {
    Number n{};

    while (true) {
        cout << prompt;
        if (!getline(cin, n.value)) return {"", -1, 0};

        n.base = readBase("Введите основание (1-16): ");
        if (n.base == -1) return {"", -1, 0};

        if (!validateNumber(n.value, n.base)) {
            cout << "Ошибка: цифры не соответствуют основанию.\n";
            continue;
        }

        if (!toDecimal(n.value, n.base, n.decimalValue)) {
            cout << "Ошибка: число слишком велико или равно нулю.\n";
            continue;
        }

        return n;
    }
}

bool addNumbers(uint64_t a, uint64_t b, uint64_t& sum) {
    if (a > numeric_limits<uint64_t>::max() - b) {
        return false;
    }

    sum = a + b;
    return true;
}

void showMenu() {
    cout << "\n===== СЛОЖЕНИЕ ЧИСЕЛ =====\n";
    cout << "1. Выполнить сложение\n";
    cout << "0. Выход\n";
}

int main() {
    setlocale(LC_ALL, "");

    string choice;

    while (true) {
        showMenu();
        cout << "Выберите пункт: ";

        if (!getline(cin, choice)) break;

        if (choice == "0") {
            cout << "Завершение программы.\n";
            break;
        }

        if (choice != "1") {
            cout << "Ошибка: выберите 0 или 1.\n";
            continue;
        }

        uint64_t first = 0;

        if (!readPositiveInteger(
                "Введите первое число (десятичная система): ", first)) {
            break;
        }

        Number second = readNumber("Введите второе число: ");
        if (second.base == -1) break;

        int resultBase = readBase(
            "Введите основание результата (1-16): ");
        if (resultBase == -1) break;

        uint64_t sum = 0;

        if (!addNumbers(first, second.decimalValue, sum)) {
            cout << "Ошибка: переполнение при сложении.\n";
            continue;
        }

        string result;

        if (!fromDecimal(sum, resultBase, result)) {
            cout << "Ошибка: результат невозможно представить "
                    "в выбранной системе счисления.\n";
            continue;
        }

        cout << "\nСумма в десятичной системе: " << sum << '\n';
        cout << "Результат: " << result
             << " (основание " << resultBase << ")\n";
    }

    return 0;
}
