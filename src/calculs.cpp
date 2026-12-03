#include "calculs.h"
#include "const.h"
#include <cctype>
#include <algorithm>
#include <cmath>
#include <iostream>

bool isInt(const string& s) {
    if (s.empty()) {
        return false;
    }

    char first = s.front();
    char last = s.back();
    if (first == '.' || first == ',' || last == '.' || last == ',') {
        return false;
    }

    int separatorCount = 0;
    bool hasDigit = false;

    for (size_t i = 0; i < s.size(); ++i) {
        char ch = s[i];
        if (i == 0 && ch == '-') {
            continue;
        }
        if (ch == '.' || ch == ',') {
            separatorCount++;
            if (separatorCount > 1) {
                return false;
            }
        } else if (std::isdigit(static_cast<unsigned char>(ch))) {
            hasDigit = true;
        } else {
            return false;
        }
    }
    return hasDigit;
}

Elem lireNombre(const string& input, size_t& i) {
    string foo;
    while (i < input.size() && (std::isdigit(input[i]) || input[i] == '.' || input[i] == ',')) {
        foo += input[i];
        i++;
    }
    return Elem(foo);
}

bool getInput(vector<Elem>& equation) {
	std::cout << "Entre une fonction f(x): ";
	string input;
    std::getline(std::cin, input);
    std::transform(input.begin(), input.end(), input.begin(), ::tolower);

    size_t i = 0;
    while (i < input.size()) {
        if (input[i] == SPACE) {
            i++;
            continue;
        }

        if (std::isdigit(input[i])) {
            Elem elem = lireNombre(input, i);
            if (elem.getType() == Elem::wrong) return false;
            equation.push_back(elem);
            continue;
        }

        /*if (i + 2 < input.size() && std::any_of(funcList.begin(), funcList.end(), [&input, i](std::string_view a){return a[0] == input[i];})) {
            std::string substr = input.substr(i, 3);
            Elem elem(substr);
            if (elem.getType() == Elem::fonction) {
                equation.push_back(elem);
                i += 3;
                continue;
            }
        }*/
        bool matchedFunc = false;
        for (std::string_view fct : funcList) {
            if (i + fct.size() <= input.size() && input.compare(i, fct.size(), fct) == 0) {
                equation.push_back(Elem{std::string(fct)});
                i += fct.size();
                matchedFunc = true;
                break;
            }
        }
        if (matchedFunc) continue;

        if (std::find(charList.begin(), charList.end(), input[i]) != charList.end()) {
           if (input[i] == SOUS) {
                bool canBeUnaryLiteral = equation.empty() ||
                                         equation.back().getType() == Elem::operation ||
                                         (!equation.back().getElement().empty() &&
                                          equation.back().getElement()[0] == PARG);

                if (canBeUnaryLiteral) {
                    size_t present_i = i + 1;
                    Elem foo = lireNombre(input, present_i);

                    if (foo.getType() == Elem::nombre) {
                        equation.push_back(Elem("-" + foo.getElement()));
                        i = present_i;
                        continue;
                    }
                }
            }

            equation.push_back(Elem(input[i]));
            i++;
            continue;
        }
        return false;
    }
    return true;
}

bool verifierLogique(const vector<Elem>& equation){
    if (equation.empty()) return false;

    int parenBalance = 0;

    for (auto it = equation.begin(); it != equation.end(); ++it) {

        Elem::Type type = it->getType();
        if (type == Elem::wrong) return false;

        bool hasNext = (std::next(it) != equation.end());
        Elem::Type nextType = hasNext ? std::next(it)->getType() : Elem::wrong;
        bool hasPrev = (it != equation.begin());
        Elem::Type prevType = hasPrev ? std::prev(it)->getType() : Elem::wrong;
        std::string val = it->getElement();

        if (val[0] == PARG) parenBalance++;
        if (val[0] == PARD) parenBalance--;
        if (parenBalance < 0) return false; 

        switch (type) {
            case Elem::nombre:
                if (hasNext && nextType == Elem::nombre) return false;
                break; 

            case Elem::variable:
                break;

            case Elem::fonction:
                if (!hasNext || nextType == Elem::operation || 
                    nextType == Elem::fonction || std::next(it)->getElement()[0] == PARD) return false;
                
                break;

            case Elem::parenthese:
               break;

            case Elem::operation: {
                if (!hasNext) return false;
                if (nextType == Elem::operation || std::next(it)->getElement()[0] == PARD) return false;

                bool isUnaryMinus = (val[0] == SOUS) && 
                    (!hasPrev || prevType == Elem::operation || std::prev(it)->getElement()[0] == PARG);
                if (!isUnaryMinus) {
                    if (!hasPrev) return false;
                        bool prevIsCloseParen = (prevType == Elem::parenthese && std::prev(it)->getElement()[0] == PARD);
                        if (prevType != Elem::nombre && prevType != Elem::variable && !prevIsCloseParen) {
                            return false;
                        }
                }
                break;
            }

            default:
                return false;
        }
    }

    return parenBalance == 0;

}

float stringToFloat(const string& s) {
    string foo = s;
    std::replace(foo.begin(), foo.end(), ',', '.');
    return std::stof(foo);
}

std::string to_string(float value) {   
    string s = std::to_string(value);

    if (s.find('.') != std::string::npos) {
        while (!s.empty() && s.back() == '0') {
            s.pop_back();
        }
        if (!s.empty() && s.back() == '.') {
            s.pop_back();
        }
    }
    return s;
}

void ajouterMult(vector<Elem>& equation) {
    for (size_t i = 0; i < equation.size(); ++i) {
        bool isMinus = (equation[i].getType() == Elem::operation && equation[i].getElement()[0] == SOUS);

        if (isMinus && i + 1 < equation.size()) {
            bool hasPrev = (i > 0);
            bool prevIsOpOrOpenParen = hasPrev &&
                (equation[i - 1].getType() == Elem::operation ||
                 equation[i - 1].getElement()[0] == PARG);

            bool isUnaryMinus = (!hasPrev || prevIsOpOrOpenParen);

            const auto& next = equation[i + 1];
            bool nextCanBeNegated = (next.getType() == Elem::variable ||
                                    next.getType() == Elem::fonction ||
                                    next.getElement()[0] == PARG);

            if (isUnaryMinus && nextCanBeNegated) {
                equation[i].setElement("-1");
                equation.insert(equation.begin() + i + 1, Elem(MULT));
                i++;
                continue;
            }
        }

        if (equation[i].getType() == Elem::variable) {
            if (i > 0) {
                bool prevCanMult = equation[i - 1].getType() == Elem::nombre ||
                                   equation[i - 1].getType() == Elem::variable ||
                                   equation[i - 1].getElement()[0] == PARD;

                if (prevCanMult) {
                    equation.insert(equation.begin() + i, Elem(MULT));
                    i++;
                }
            }

            if (i + 1 < equation.size()) {
                bool nextCanMult =
                    equation[i + 1].getType() == Elem::nombre ||
                    equation[i + 1].getType() == Elem::variable ||
                    equation[i + 1].getType() == Elem::fonction ||
                    equation[i + 1].getElement()[0] == PARG;

                if (nextCanMult) {
                    equation.insert(equation.begin() + i + 1, Elem(MULT));
                    i++;
                }
            }

        } else if (i + 1 < equation.size()) {
            bool currCanLead = equation[i].getType() == Elem::nombre ||
                               equation[i].getElement()[0] == PARD;

            bool nextIsFuncOrOpenParen = equation[i + 1].getType() == Elem::fonction ||
                                         equation[i + 1].getElement()[0] == PARG;

            if (currCanLead && nextIsFuncOrOpenParen) {
                equation.insert(equation.begin() + static_cast<long>(i) + 1, Elem(MULT));
                i++;
            }
        }
    }
}

Elem resoudreOp(const vector<Elem>& equation) {
    if (equation.size() != 3 || equation[0].getType() != Elem::nombre ||
        equation[2].getType() != Elem::nombre || equation[1].getType() != Elem::operation) return Elem("");

    float a = stringToFloat(equation[0].getElement());
    float b = stringToFloat(equation[2].getElement());
    char op = equation[1].getElement()[0];
    switch (op) {
        case ADD:
            return Elem(to_string(a+b));
        case SOUS:
            return Elem(to_string(a-b));
        case MULT:
            return Elem(to_string(a*b));
        case DIV:
            if (b == 0) return Elem("");
            return Elem(to_string(a/b));
        case EXP: {
            float x = std::pow(a,b);
            if (std::isfinite(x)) return Elem(to_string(x));
        }
        default:
            break;
    }
    return Elem("");
}

Elem resoudreFunc(const vector<Elem>& equation) {
    float valeur = stringToFloat(equation[1].getElement());
    if (equation[0].getElement() == SIN) return Elem(to_string(std::sin(valeur)));
    if (equation[0].getElement() == COS) return Elem(to_string(std::cos(valeur)));
    if (equation[0].getElement() == TAN) 
        return (std::abs(std::cos(valeur)) < tolerance) ? Elem("") : Elem(to_string(std::tan(valeur)));
    if (equation[0].getElement() == LOG) 
        return (valeur <= 0) ? Elem("") : Elem(to_string(std::log10(valeur)));
    if (equation[0].getElement() == LN) 
        return (valeur <= 0) ? Elem("") : Elem(to_string(std::log(valeur)));
    if (equation[0].getElement() == SQRT) 
        return (valeur <= 0) ? Elem("") : Elem(to_string(std::sqrt(valeur)));
    if (equation[0].getElement() == ABS) return Elem(to_string(std::abs(valeur)));
    
    return Elem("");
}

Elem resoudreSubExpr(vector<Elem>& equation) {
    if (equation.empty()) {
        return Elem("");
    }

    //exp
    while (true) {
        size_t expIdx = equation.size();
        for (size_t i = equation.size(); i > 0; --i) {
            size_t idx = i - 1;
            if (equation[idx].getType() == Elem::operation && equation[idx].getElement()[0] == EXP) {
                expIdx = idx;
                break;
            }
        }
        if (expIdx == equation.size()) {
            break;
        }
        if (expIdx == 0 || expIdx + 1 >= equation.size()) {
            return Elem("");
        }

        Elem res = resoudreOp({equation[expIdx - 1], equation[expIdx], equation[expIdx + 1]});
        if (res.getType() == Elem::wrong) {
            return Elem("");
        }

        equation[expIdx - 1] = res;
        equation.erase(equation.begin() + expIdx, equation.begin() + expIdx + 2);
    }

    //fonction
    for (size_t i = 0; i + 1 < equation.size(); ) {
        if (equation[i].getType() == Elem::fonction && equation[i + 1].getType() == Elem::nombre) {
            Elem res = resoudreFunc({equation[i], equation[i + 1]});
            if (res.getType() == Elem::wrong) {
                return Elem("");
            }
            equation[i] = res;
            equation.erase(equation.begin() + i + 1);
        } else i++;
    }

    //mult/div
    for (size_t i = 1; i + 1 < equation.size(); ) {
        if (equation[i].getType() == Elem::operation && !equation[i].getElement().empty()) {
            char op = equation[i].getElement()[0];

            if (op == MULT || op == DIV) {
                Elem res = resoudreOp({equation[i - 1], equation[i], equation[i + 1]});
                if (res.getType() == Elem::wrong) {
                    return Elem("");
                }
                equation[i - 1] = res;
                equation.erase(equation.begin() + i, equation.begin() + i + 2);
                continue;
            }
        }
        i++;
    }

    // add/sous
    for (size_t i = 1; i + 1 < equation.size(); ) {
        if (equation[i].getType() == Elem::operation && !equation[i].getElement().empty()) {
            char op = equation[i].getElement()[0];

            if (op == ADD || op == SOUS) {
                Elem res = resoudreOp({equation[i - 1], equation[i], equation[i + 1]});
                if (res.getType() == Elem::wrong) {
                    return Elem("");
                }

                equation[i - 1] = res;
                equation.erase(equation.begin() + static_cast<long>(i),
                               equation.begin() + static_cast<long>(i) + 2);
                continue;
            }
        }
        i++;
    }

    if (equation.size() == 1 && equation[0].getType() == Elem::nombre) {
        return equation[0];
    }
    return Elem("");
}

vector<Elem> resoudrePar(vector<Elem>& equation) {
    for (size_t i = 0; i < equation.size(); ++i) {
        if (equation[i].getType() == Elem::parenthese &&
            equation[i].getElement()[0] == PARG) {

            int depth = 1;
            size_t j = i + 1;
            while (j < equation.size() && depth > 0) {
                if (equation[j].getType() == Elem::parenthese) {
                    if (equation[j].getElement()[0] == PARG) ++depth;
                    else if (equation[j].getElement()[0] == PARD) --depth;
                }
                if (depth > 0) ++j;
            }

            vector<Elem> subVec(equation.begin() + i + 1, equation.begin() + j);
            subVec = resoudrePar(subVec);

            equation.erase(equation.begin() + i, equation.begin() + j + 1);
            equation.insert(equation.begin() + i, subVec.begin(), subVec.end());
        }
    }

    return {resoudreSubExpr(equation)};
}

Elem resoudreTot(vector<Elem>& equation) {
    return resoudrePar(equation)[0];
}

void trouverEquation(vector<Elem>& equationInit){
    while (true) {
		equationInit.clear();
		if (!getInput(equationInit)) {
			std::cerr << "Erreur dans l'equation (caractère invalide)\n";
			continue; 
		}
		if (!verifierLogique(equationInit)) {
			std::cerr << "Erreur de logique\n";
			continue; 
		} 
		break;
	} 
	ajouterMult(equationInit); 
	
	std::cout << "Voici l'equation : ";
	printEq(equationInit);
	
	/*float max; //marche pas si cest pas un nbr, a switch pour utiliser sf::Event et prendre input keyboard
	while (true) {
		std::cout << "Entrez la valeur max: ";
		if(!(std::cin >> max)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
		if (max <= 0) {
			std::cout << "Valeur non conforme";
			continue;
		}
		break;
	}
    return max;*/
}

float getMaxX() {
    float max; //marche pas si cest pas un nbr, a switch pour utiliser sf::Event et prendre input keyboard
	while (true) {
		std::cout << "Entrez la valeur max: ";
		if(!(std::cin >> max)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			continue;
		}
		if (max <= 0) {
			std::cout << "Valeur non conforme";
			continue;
		}
		break;
	}
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return max;
}

float getMaxY(const vector<vector<std::pair<float,float>>>& vectorPts) {
    float max = 0;
    for (const auto& vector : vectorPts) {
        float maxYAbsValFoo = std::abs(std::min_element(vector.begin(), vector.end(), [](const auto& a, const auto& b) {
			return std::abs(a.second) > std::abs(b.second);})->second);
		max = std::max(max, maxYAbsValFoo);
    }
    return max;
}

bool putVariableValue(vector<Elem>& equation, float value) {
    for (Elem& elem : equation) {
        if (elem.getType() == Elem::variable) {
            switch (elem.getElement()[0]) {
                case X:
                    elem.setElement(to_string(value));
                    break;
                case E:
                    elem.setElement(e);
                    break;
                default:
                    return false;
            }
        }
    }
    return true;
}

vector<std::pair<float,float>> creerPts(vector<Elem>& equation, float max) {
    float step = (2*max)/(nPts-1);
    vector<std::pair<float,float>> result;

    for (size_t i = 0; i < nPts; i++) {
        float xValue = -max +step*i;
        
        vector<Elem> equationFoo = equation;
        if (putVariableValue(equationFoo, xValue)) {
            Elem foo = resoudreTot(equationFoo);
            if (foo.getType() != Elem::wrong) {
                result.push_back(std::pair<float,float>(xValue, stringToFloat(foo.getElement())));
            }
            //else std::cout << "point non-existant en x = " << xValue << '\n';
        }
    }
    return result;
}

void printEq(const vector<Elem>& equation) {
    for (const auto& c : equation) {
        std::cout << c.getElement() << ' ';
    }
    std::cout << '\n';
}
void printEq(const Elem& equation) {
    std::cout << equation.getElement() << '\n';
}