#include "elem.h"
#include "const.h"
#include "calculs.h"
#include <iostream>
#include <algorithm>
#include <string>


Elem::Elem(const string& s) {
    std::pair<Elem::Type, string> result = trouverType(s);
    type_ = result.first;
    if (type_ != wrong) elem_ = result.second;
}

std::pair<Elem::Type, string> Elem::trouverType(const string& s) {
    std::pair<Elem::Type, string> result;

    if (s.size() == 0) {
        result.first = wrong;
        return result;
    }
    if (isInt(s)) {
        result.first = nombre;
        result.second = s;
        return result;
    }
    if (std::any_of(funcList.begin(), funcList.end(), [&s](std::string_view a){return s == a;})) {
        result.first = fonction;
        result.second = s;
        return result;
    }
    if (s.size() != 1) {
        result.first = wrong;
        return result;
    }

    char firstchar = s[0];
    switch(firstchar) {
        case(X):
        case(E):
            result.first = variable;
            result.second = s;
            break;
        case(PARG):
        case(PARD):
            result.first = parenthese;
            result.second = s;
            break;
        case(MULT):
        case(DIV):
        case(ADD):
        case(SOUS):
        case(EXP):
            result.first = operation;
            result.second = s;
            break;
        default:
            result.first = wrong;
            break;
    }
    return result;
}

void Elem::setElement(const string& s) {
    auto result = trouverType(s);
    type_ = result.first;
    elem_ = result.first == Elem::wrong ? "" : result.second;
}

Elem::Type Elem::getType() const {
    return type_;
}
string Elem::getElement() const {
    return elem_;
}

bool Elem::operator==(const Elem& autre) const {
    if (this == &autre) return true;
    if (autre.type_ == wrong && type_ == wrong) return true;
    return (type_ == autre.type_ && elem_ == autre.elem_);
}

std::ostream& operator<<(std::ostream& os, const Elem& elem){
    if (elem.getType() == Elem::wrong) return os << "Mauvaise valeur";
    return os << elem.getElement();
}