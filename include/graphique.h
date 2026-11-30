#include "debut.h"
using std::vector;

class Graphique {
public:
    Graphique(sf::Vector2f size, sf::Vector2f centre);
    const sf::RectangleShape& getXAxis() const;
    const sf::RectangleShape& getYAxis() const;
    void resize(sf::Vector2f size, sf::Vector2f centre);

private:
    sf::Vector2f size_;
    sf::RectangleShape xAxis_;
    sf::RectangleShape yAxis_;
};


class Lignes {
public:
    void ajouterLigne();
    void ajouterPts(sf::VertexArray& ligne, const sf::Vector2f& coord);
    const vector<sf::VertexArray>& getLignes() const;
    sf::VertexArray& back();

    sf::VertexArray& operator[](size_t index);
private:
    vector<sf::VertexArray> lignes_;
};

sf::Vector2f trouverCoord(float yVal, size_t index, float maxYAbs, //index de nPts
    float minXGraph, float maxXGraph, float minYGraph, float maxYGraph); 