#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

void printHelp() {
    cout << "Запуск: ./calculator -o ОПЕРАЦИЯ ЧИСЛА\n"
         << "Ключ операции: -o или --operation\n"
         << "  mean    среднее арифметическое\n"
         << "  median  медиана\n"
         << "Введите от 6 до 8 чисел через пробел.\n"
         << "Пример: ./calculator -o mean 1 2 3 4 5 6\n";
}

long double mean(const vector<double>& numbers) {
    long double sum = 0;
    for (double x : numbers) {
        sum += x;
    }
    return sum / numbers.size();
}

long double median(vector<double> numbers) {
    sort(numbers.begin(), numbers.end());
    size_t mid = numbers.size() / 2;
    if (numbers.size() % 2 == 1) {
        return numbers[mid];
    }
    long double left = numbers[mid - 1];
    return (left + numbers[mid]) / 2;
}

int main(int argc, char* argv[]) {
    if (argc == 1 || (argc == 2 &&
        (string(argv[1]) == "-h" || string(argv[1]) == "--help"))) {
        printHelp();
        return 0;
    }

    string operation;
    vector<double> numbers;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "-o" || arg == "--operation") {
            if (!operation.empty()) {
                cerr << "Ошибка: укажите только одну операцию.\n";
                return 1;
            }
            if (i + 1 == argc) {
                cerr << "Ошибка: укажите название операции.\n";
                return 1;
            }
            operation = argv[++i];
            if (operation != "mean" && operation != "median") {
                cerr << "Ошибка: выберите mean или median.\n";
                return 1;
            }
        } else {
            istringstream input(arg);
            double x;
            if (!(input >> x) || !input.eof() || !isfinite(x)) {
                cerr << "Ошибка: неверное число " << arg << '\n';
                return 1;
            }
            numbers.push_back(x);
        }
    }

    if (operation.empty()) {
        cerr << "Ошибка: укажите операцию с помощью -o.\n";
        return 1;
    }
    if (numbers.size() < 6 || numbers.size() > 8) {
        cerr << "Ошибка: требуется от 6 до 8 чисел.\n";
        return 1;
    }

    cout << setprecision(15);
    if (operation == "mean") {
        cout << mean(numbers) << '\n';
    } else {
        cout << median(numbers) << '\n';
    }
    return 0;
}
