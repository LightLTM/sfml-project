#include "graphique.h"
#include <utility>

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

void Graphique::resize(sf::Vector2f& size, sf::Vector2f& centre) {
    size_ = size;
    xAxis_.setSize({size_.x, 2.f});
    xAxis_.setOrigin(xAxis_.getSize()/2.f);
    xAxis_.setPosition(centre);

    yAxis_.setSize({2.f, size_.y});
    yAxis_.setOrigin(yAxis_.getSize()/2.f);
    yAxis_.setPosition(centre);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

Lignes::Lignes() {
    ajouterLigne();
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

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

GraphBounds::GraphBounds(const sf::Vector2f& size, const sf::Vector2f& centre) {
    minXGraph = centre.x - size.x/2.f;
	maxXGraph = centre.x + size.x/2.f;
	minYGraph = centre.y + size.y/2.f; //le min en y est en haut de lecran
	maxYGraph = centre.y - size.y/2.f;
}


sf::Vector2f trouverCoord(const std::pair<float,float>& pts, const GraphBounds& graphBounds, float maxXAbs, float maxYAbs) {
    sf::Vector2f sol;
    float cst = 1.2; //permet de montrer tt la fonction sans quelle prenne tt lespace, a enlever apres implementer le zooming
    sol.x = graphBounds.minXGraph - ((graphBounds.minXGraph - graphBounds.maxXGraph) * (pts.first + maxXAbs)/(2*maxXAbs));
    sol.y = graphBounds.minYGraph - ((graphBounds.minYGraph - graphBounds.maxYGraph) * (pts.second + maxYAbs*cst)/(2*maxYAbs*cst));
    
    return sol;
}