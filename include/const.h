#pragma once
#include <array>
#include <string>

const char MULT = '*';
const char DIV = '/';
const char ADD = '+';
const char SOUS = '-';
const char EXP = '^';
const char PARG = '(';
const char PARD = ')';
const char SPACE = ' ';
const char X = 'x';
const char E  = 'e';
constexpr std::array<char,9> charList = {MULT, DIV, ADD, SOUS, EXP, PARG, PARD, X, E};

const std::string e = "2.718281828459";
constexpr std::string_view SIN = "sin";
constexpr std::string_view COS = "cos";

const int nPts = 1+300;