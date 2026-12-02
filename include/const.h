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
constexpr std::string_view TAN = "tan";
constexpr std::string_view LOG = "log";
constexpr std::string_view LN = "ln";
constexpr std::string_view ABS = "abs";
constexpr std::string_view SQRT = "sqrt";
constexpr std::array<std::string_view, 7> funcList = {SIN,COS,TAN,LOG,LN,ABS,SQRT};
//ajouter fct : calculs.cpp (resoudreFunc())

const float GRAPHSIZERATIO = 0.75; //le graph prend combien despace en x
const int nPts = 1+2000;
const float tolerance = 1e-06;