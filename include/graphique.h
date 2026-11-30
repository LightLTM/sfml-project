#include "debut.h"
using std::vector;

class Graphique {
public:
    Graphique(sf::Vector2f size, sf::Vector2f centre);
    const sf::RectangleShape& getXAxis() const;
    const sf::RectangleShape& getYAxis() const;
    void resize(sf::Vector2f& size, sf::Vector2f& centre);

private:
    sf::Vector2f size_;
    sf::RectangleShape xAxis_;
    sf::RectangleShape yAxis_;
};


class Lignes {
public:
    Lignes();
    void ajouterLigne();
    void ajouterPts(sf::VertexArray& ligne, const sf::Vector2f& coord);
    const vector<sf::VertexArray>& getLignes() const;
    sf::VertexArray& back();

    sf::VertexArray& operator[](size_t index);
private:
    vector<sf::VertexArray> lignes_;
};

struct GraphBounds {
    GraphBounds(const sf::Vector2f& size, const sf::Vector2f& centre);

    float minXGraph;
	float maxXGraph;
	float minYGraph; //le min en y est en haut de lecran
	float maxYGraph;
};

sf::Vector2f trouverCoord(const std::pair<float,float>& pts, const GraphBounds& graphBounds, float maxXAbs, float maxYAbs); 