#define main number_adder_application_main
#include "main.cpp"
#undef main

#include <cassert>
#include <iostream>
#include <limits>

int main() {
    // Допустимые и недопустимые основания.
    assert(isValidBase(1));
    assert(isValidBase(16));
    assert(!isValidBase(0));
    assert(!isValidBase(17));

    // Проверка цифр.
    assert(validateNumber("1011", 2));
    assert(validateNumber("A", 16));
    assert(!validateNumber("102", 2));
    assert(!validateNumber("1G", 16));
    assert(!validateNumber("", 10));

    // Перевод позиционных чисел в десятичную систему.
    uint64_t value = 0;
    assert(toDecimal("1011", 2, value) && value == 11);
    assert(toDecimal("A", 16, value) && value == 10);
    assert(toDecimal("12", 3, value) && value == 5);

    // Унарная система.
    assert(validateNumber("111", 1));
    assert(!validateNumber("112", 1));
    assert(toDecimal("111", 1, value) && value == 3);

    // Перевод из десятичной системы.
    std::string converted;
    assert(fromDecimal(36, 8, converted) && converted == "44");
    assert(fromDecimal(14, 16, converted) && converted == "E");
    assert(fromDecimal(5, 2, converted) && converted == "101");
    assert(fromDecimal(4, 1, converted) && converted == "1111");

    // Сложение и проверка переполнения.
    uint64_t sum = 0;
    assert(addNumbers(25, 11, sum) && sum == 36);
    assert(!addNumbers(std::numeric_limits<uint64_t>::max(), 1, sum));

    // Граничное ограничение унарного результата.
    assert(fromDecimal(100000, 1, converted));
    assert(converted.size() == 100000);
    assert(!fromDecimal(100001, 1, converted));

    std::cout << "Все модульные проверки завершились успешно.\n";
    return 0;
}
