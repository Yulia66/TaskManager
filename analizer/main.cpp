#include "FileName.h"
#include <iostream>

using namespace std;

int main() {
    cout << "=== КАЛЬКУЛЯТОР ===" << endl;
    cout << "Доступные операции: + - * / %" << endl;
    cout << "Функции: sqrt(x), pow(x,y)" << endl;
    cout << "Переменные: let x = 5; const pi = 3.14;" << endl;
    cout << "Введите выражение и ';' для вычисления" << endl;
    cout << "Введите 'q' для выхода" << endl;
    cout << "Примеры: 2 + 3 * 4; let x = 10; x * 2;" << endl;
    cout << "=================================" << endl;

    // Предопределенные константы
    st.declare("pi", 3.1415926535, true);
    st.declare("e", 2.7182818284, true);

    Token_stream ts;

    try {
        calculate(ts);
    }
    catch (exception& e) {
        cerr << "Fatal error: " << e.what() << endl;
        return 1;
    }
    catch (...) {
        cerr << "Unknown exception!" << endl;
        return 2;
    }

    return 0;
}