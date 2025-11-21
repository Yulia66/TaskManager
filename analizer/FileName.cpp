#include "FileName.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <stdexcept>

using namespace std;

//=== ��������� ===
const char number = '8';
const char quit = 'q';
const char print = ';';
const char name = 'a';
const char let = 'L';
const char con = 'C';
const string prompt = "> ";
const string result = "= ";

//=== Token_stream ===
Token_stream::Token_stream() : full(false), buffer(0) {}

Token Token_stream::get() {
    if (full) {
        full = false;
        return buffer;
    }

    char ch;
    cin >> ch;

    switch (ch) {
    case print: case quit: case '(': case ')':
    case '+': case '-': case '*': case '/':
    case '%': case '=': case ',':
        return Token(ch);

    case '.':
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
    {
        cin.putback(ch);
        double val;
        cin >> val;
        return Token(number, val);
    }

    default:
        if (isalpha(ch)) {
            string s;
            s += ch;
            while (cin.get(ch) && (isalpha(ch) || isdigit(ch) || ch == '_'))
                s += ch;
            cin.putback(ch);

            if (s == "let") return Token(let);
            if (s == "const") return Token(con);
            if (s == "sqrt" || s == "pow" || s == "log")
                return Token(name, s);
            return Token(name, s);
        }
        throw runtime_error("Bad token");
    }
}

void Token_stream::putback(Token t) {
    if (full) throw runtime_error("putback() into full buffer");
    buffer = t;
    full = true;
}

void Token_stream::ignore(char c) {
    if (full && c == buffer.kind) {
        full = false;
        return;
    }
    full = false;

    char ch = 0;
    while (cin >> ch)
        if (ch == c) return;
}

//=== Symbol_table ===
Symbol_table st;

double Symbol_table::get_value(string s) {
    for (const Variable& v : var_table)
        if (v.name == s) return v.value;
    throw runtime_error("get: undefined variable " + s);
}

void Symbol_table::set_value(string s, double d) {
    for (Variable& v : var_table) {
        if (v.name == s) {
            if (v.is_const)
                throw runtime_error("set: cannot change const variable");
            v.value = d;
            return;
        }
    }
    throw runtime_error("set: undefined variable " + s);
}

bool Symbol_table::is_declared(string var) {
    for (const Variable& v : var_table)
        if (v.name == var) return true;
    return false;
}

double Symbol_table::declare(string var, double val, bool is_const) {
    if (is_declared(var))
        throw runtime_error(var + " declared twice");
    var_table.push_back(Variable(var, val, is_const));
    return val;
}

//=== ������� ������� ===
double primary(Token_stream& ts) {
    Token t = ts.get();
    switch (t.kind) {
    case '(':
    {
        double d = expression(ts);
        t = ts.get();
        if (t.kind != ')') throw runtime_error("')' expected");
        return d;
    }
    case number:
        return t.value;
    case name:
    {
        Token t2 = ts.get();
        if (t2.kind == '(') { // ����� �������
            if (t.name == "sqrt") {
                double d = expression(ts);
                if (d < 0) throw runtime_error("sqrt: negative argument");
                t2 = ts.get();
                if (t2.kind != ')') throw runtime_error("')' expected");
                return sqrt(d);
            }
            else if (t.name == "pow") {
                t2 = ts.get();
                if (t2.kind != ')') throw runtime_error("')' expected");
                double base = expression(ts);
                t2 = ts.get();
                if (t2.kind != ',') throw runtime_error("',' expected");
                double exponent = expression(ts);
                t2 = ts.get();
                if (t2.kind != ')') throw runtime_error("')' expected");
                return pow(base, exponent);
            }
            throw runtime_error("unknown function");
        }
        else {
            ts.putback(t2);
            return st.get_value(t.name);
        }
    }
    case '-':
        return -primary(ts);
    case '+':
        return primary(ts);
    default:
        throw runtime_error("primary expected");
    }
}

double term(Token_stream& ts) {
    double left = primary(ts);

    while (true) {
        Token t = ts.get();

        switch (t.kind) {
        case '*':
            left *= primary(ts);
            break;
        case '/':
        {
            double d = primary(ts);
            if (d == 0) throw runtime_error("divide by zero");
            left /= d;
            break;
        }
        case '%':
        {
            double d = primary(ts);
            if (d == 0) throw runtime_error("%: divide by zero");
            left = fmod(left, d);
            break;
        }
        default:
            ts.putback(t);
            return left;
        }
    }
}

double expression(Token_stream& ts) {
    double left = term(ts);

    while (true) {
        Token t = ts.get();

        switch (t.kind) {
        case '+':
            left += term(ts);
            break;
        case '-':
            left -= term(ts);
            break;
        default:
            ts.putback(t);
            return left;
        }
    }
}

double declaration(Token_stream& ts, bool is_const) {
    Token t = ts.get();
    if (t.kind != name) throw runtime_error("name expected in declaration");
    string var_name = t.name;

    Token t2 = ts.get();
    if (t2.kind != '=') throw runtime_error("= missing in declaration");

    double d = expression(ts);
    return st.declare(var_name, d, is_const);
}

double statement(Token_stream& ts) {
    Token t = ts.get();
    switch (t.kind) {
    case let:
        return declaration(ts);
    case con:
        return declaration(ts, true);
    case name:
    {
        Token t2 = ts.get();
        if (t2.kind == '=') {
            double d = expression(ts);
            st.set_value(t.name, d);
            return d;
        }
        ts.putback(t2);
        ts.putback(t);
        return expression(ts);
    }
    default:
        ts.putback(t);
        return expression(ts);
    }
}

void clean_up_mess(Token_stream& ts) {
    ts.ignore(print);
}

void calculate(Token_stream& ts) {
    while (cin) {
        try {
            cout << prompt;
            Token t = ts.get();
            while (t.kind == print) t = ts.get();
            if (t.kind == quit) return;
            ts.putback(t);
            cout << result << statement(ts) << endl;
        }
        catch (exception& e) {
            cerr << "Error: " << e.what() << endl;
            clean_up_mess(ts);
        }
    }
}