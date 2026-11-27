#pragma once
#include <vector>
#include <string>
#include <utility>
using std::vector, std::string;

class Elem {
public:
	enum Type {
		operation, parenthese, nombre, fonction, variable, wrong
	};

	Elem(const string& s); 
    Elem(char c) : Elem(string(1,c)){}
    std::pair<Type, string> trouverType(const string& s);

    void setElement(const string& c);

    Type getType() const;
    string getElement() const;
    //string getChar() const; // a implementer idk

    bool operator==(const Elem& autre) const;
    friend std::ostream& operator<<(std::ostream& os, const Elem& elem);

private:
	Type type_;
    string elem_;
};