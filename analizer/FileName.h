#pragma once
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>

//=== ������� ===
struct Token {
    char kind;
    double value;
    std::string name;

    Token(char ch) : kind(ch), value(0) {}
    Token(char ch, double val) : kind(ch), value(val) {}
    Token(char ch, std::string n) : kind(ch), name(n) {}
};

//=== ����� ������ ===
class Token_stream {
public:
    Token_stream();
    Token get();
    void putback(Token t);
    void ignore(char c);

private:
    bool full;
    Token buffer;
};

//=== ���������� ===
class Variable {
public:
    std::string name;
    double value;
    bool is_const;

    Variable(std::string n, double v, bool ic = false)
        : name(n), value(v), is_const(ic) {
    }
};

//=== ������� �������� ===
class Symbol_table {
public:
    double get_value(std::string s);
    void set_value(std::string s, double d);
    bool is_declared(std::string var);
    double declare(std::string var, double val, bool is_const = false);

private:
    std::vector<Variable> var_table;
};

//=== ������� ������������ ===
double expression(Token_stream& ts);
double term(Token_stream& ts);
double primary(Token_stream& ts);
double statement(Token_stream& ts);
double declaration(Token_stream& ts, bool is_const = false);
void calculate(Token_stream& ts);
void clean_up_mess(Token_stream& ts);