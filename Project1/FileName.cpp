#include <iostream>
using namespace std;


double expression() {
    double left = term();  // Сначала вычисляем умножение/деление
    char op;
    cin >> op;

    if (op == '+') return left + term();
    if (op == '-') return left - term();
    return left;  // Если нет +/-, просто возвращаем
}

double term() {
    double left = primary();  // Базовые числа
    char op;
    cin >> op;

    if (op == '*') return left * primary();
    if (op == '/') return left / primary();
    return left;
}

double primary() {
    double number;
    cin >> number;
    return number;
}

int main() {
    cout << "Введите 2+2: ";

    double left, right;
    char op;

    cin >> left >> op >> right;

    if (op == '+') {
        cout << "Результат: " << left + right << endl;
    }

    return 0;
}