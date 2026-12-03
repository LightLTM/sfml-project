#pragma once
#include "elem.h"
#include <iterator>

bool isInt(const string& s); 
Elem lireNombre(const string& input, size_t& i);
bool getInput(vector<Elem>& equation);
bool verifierLogique(const vector<Elem>& equation);

float stringToFloat(const string& s);
std::string to_string(float value);
void ajouterMult(vector<Elem>& equation);

Elem resoudreOp(const vector<Elem>& equation); //3 elements
Elem resoudreFunc(const vector<Elem>& equation); //2 elements, en rad
Elem resoudreSubExpr(vector<Elem>& equation); //
vector<Elem> resoudrePar(vector<Elem>& equation);
Elem resoudreTot(vector<Elem>& equation);
void trouverEquation(vector<Elem>& equationInit);
float getMaxX();
float getMaxY(const vector<vector<std::pair<float,float>>>& vectorPts);

bool putVariableValue(vector<Elem>& equation, float value);
vector<std::pair<float,float>> creerPts(vector<Elem>& equation, float max = 10);

void printEq(const vector<Elem>& equation); //mettre std::ostream out
void printEq(const Elem& equation);