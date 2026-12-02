#pragma once
#include "debut.h"
#include "const.h"
#include <vector>
#include <utility>
using std::vector;


struct GraphBounds {
    GraphBounds(const sf::Vector2f& size, const sf::Vector2f& centre);

    float minXGraph;
	float maxXGraph;
	float minYGraph; //le min en y est en haut de lecran
	float maxYGraph;
};


class Courbe {
public:
    Courbe(size_t index);
    void ajouterCourbe();
    void ajouterPts(const sf::Vector2f& coord);
    const vector<sf::VertexArray>& getCourbe() const;
    sf::VertexArray& back(); ///a enlever pt
    size_t size();
    void clear();

    sf::VertexArray& operator[](size_t index);
private:
    vector<sf::VertexArray> courbe_;
    sf::Color couleur_;
};


class Graphique {
public:
    Graphique(const sf::Vector2f& windowSize);
    void ajouterCourbe(const vector<std::pair<float,float>>& pts, float maxYAbsVal, float max, size_t j);
    void ajouterCourbe(const vector<std::pair<float,float>>& pts, float maxYAbsVal, float max); //pour ajouter au premier spot libre, sinon en creer un nouveau
    void mettreAJourAxes(const sf::Vector2f& centre);
    void resize(const sf::Vector2f& windowSize, const vector<vector<std::pair<float,float>>>& pts,
         vector<float> maxYAbsVal, vector<float> max);

    const sf::RectangleShape& getXAxis() const;
    const sf::RectangleShape& getYAxis() const;
    const GraphBounds& getGraphBounds() const;
    const size_t getNCourbes() const;

    vector<Courbe> courbes_;
private:
    sf::Vector2f size_;
    sf::Vector2f centre_;
    sf::RectangleShape xAxis_;
    sf::RectangleShape yAxis_;
    GraphBounds graphBounds_;
    size_t nCourbes_;
};

sf::Vector2f trouverCoord(const std::pair<float,float>& pts, const GraphBounds& graphBounds, float maxXAbs, float maxYAbs); 