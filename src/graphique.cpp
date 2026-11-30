#include "graphique.h"
#include "const.h"
using std::vector;

Graphique::Graphique(sf::Vector2f size, sf::Vector2f centre) : size_(size), xAxis_({size_.x, 2.f}), yAxis_({2.f, size_.y}) {
    xAxis_.setOrigin(xAxis_.getSize()/2.f);
    xAxis_.setPosition(centre);
    //xAxis_.setFillColor(sf::Color(0xC0C0C0FF));


    yAxis_.setOrigin(yAxis_.getSize()/2.f);
    yAxis_.setPosition(centre);
    //yAxis_.setFillColor(sf::Color(0xC0C0C0FF));
}

const sf::RectangleShape& Graphique::getXAxis() const {
    return xAxis_;
}

const sf::RectangleShape& Graphique::getYAxis() const {
    return yAxis_;
}

void Graphique::resize(sf::Vector2f size, sf::Vector2f centre) {
    size_ = size;
    xAxis_.setSize({size_.x, 2.f});
    xAxis_.setOrigin(xAxis_.getSize()/2.f);
    xAxis_.setPosition(centre);

    yAxis_.setSize({2.f, size_.y});
    yAxis_.setOrigin(yAxis_.getSize()/2.f);
    yAxis_.setPosition(centre);
}



void Lignes::ajouterLigne() {
    lignes_.push_back(sf::VertexArray(sf::PrimitiveType::LineStrip));
}

void Lignes::ajouterPts(sf::VertexArray& ligne, const sf::Vector2f& coord) {
    ligne.append(sf::Vertex{coord, sf::Color::Red});
}

const vector<sf::VertexArray>& Lignes::getLignes() const {
    return lignes_;
}

sf::VertexArray& Lignes::back() {
    return lignes_.back();
}

sf::VertexArray& Lignes::operator[](size_t index) {
    return lignes_[index];
}


sf::Vector2f trouverCoord(float yVal, size_t index, float maxYAbs, 
    float minXGraph, float maxXGraph, float minYGraph, float maxYGraph) {

    sf::Vector2f sol;
    float cst = 1.2; //permet de montrer tt la fonction sans quelle prenne tt lespace, a enlever apres implementer le zooming
    sol.x = minXGraph + (index * (maxXGraph-minXGraph)/(nPts - 1));
    sol.y = minYGraph - ((minYGraph - maxYGraph) * (yVal + maxYAbs*cst)/(2*maxYAbs*cst));
    
    return sol;
}