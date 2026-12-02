#include "graphique.h"
#include <utility>
using std::vector;

GraphBounds::GraphBounds(const sf::Vector2f& size, const sf::Vector2f& centre) {
    minXGraph = centre.x - size.x/2.f;
	maxXGraph = centre.x + size.x/2.f;
	minYGraph = centre.y + size.y/2.f; //le min en y est en haut de lecran
	maxYGraph = centre.y - size.y/2.f;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

Courbe::Courbe(size_t index) {
    switch(index % 3) {
        case(0):
            couleur_ = sf::Color::Red;
            break;
        case(1):
            couleur_ = sf::Color::Blue;
            break;
        case(2):
            couleur_ = sf::Color::Green;
            break;
    }
}

void Courbe::ajouterCourbe() {
    courbe_.push_back(sf::VertexArray(sf::PrimitiveType::LineStrip));
}

void Courbe::ajouterPts(const sf::Vector2f& coord) {
    courbe_.back().append(sf::Vertex{coord, couleur_});
}

const vector<sf::VertexArray>& Courbe::getCourbe() const {
    return courbe_;
}

sf::VertexArray& Courbe::back() {
    return courbe_.back();
}

size_t Courbe::size() {
    return courbe_.size();
}

void Courbe::clear() {
    courbe_.clear();
}

sf::VertexArray& Courbe::operator[](size_t index) {
    return courbe_[index];
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

Graphique::Graphique(const sf::Vector2f& windowSize): 
size_(windowSize.x*GRAPHSIZERATIO, windowSize.y), centre_(windowSize.x*(1-GRAPHSIZERATIO/2.f), windowSize.y*0.5f),
xAxis_({size_.x, 2.f}), yAxis_({2.f, size_.y}), graphBounds_(size_, centre_), nCourbes_(0) {
    mettreAJourAxes(centre_);
    courbes_.reserve(2);
}

void Graphique::ajouterCourbe(const vector<std::pair<float,float>>& pts, float maxYAbsVal, float max, size_t j) {
    while (courbes_.size() <= j) {
        courbes_.emplace_back(nCourbes_);
        nCourbes_++;
    }
    if (courbes_[j].size() == 0) courbes_[j].ajouterCourbe();

    courbes_[j].ajouterPts(trouverCoord(pts[0], getGraphBounds(), max, maxYAbsVal)); //ajouter premier elem
	float step = (max*2)/(nPts-1);

	for (size_t i = 1; i < pts.size(); i++) {
		auto coord = trouverCoord(pts[i], getGraphBounds(), max, maxYAbsVal);

		if (pts[i].first - pts[i-1].first > 1.5*step) { //ne pas mettre le 1.5 cause des discontinuites
			courbes_[j].ajouterCourbe();
		}

		courbes_[j].ajouterPts(coord);
	}
}
void Graphique::ajouterCourbe(const vector<std::pair<float,float>>& pts, float maxYAbsVal, float max) {
    for (size_t i = 0; i < courbes_.size(); i++) {
        if (courbes_[i].size() == 0) {
            ajouterCourbe(pts, maxYAbsVal, max, i);
            return;
        }
    }
    ajouterCourbe(pts, maxYAbsVal, max, nCourbes_); //ajoute automatiquement une courbe a la fin ou au premier spot vide
}

void Graphique::mettreAJourAxes(const sf::Vector2f& centre) {
    xAxis_.setOrigin(xAxis_.getSize() / 2.f);
    xAxis_.setPosition(centre);

    yAxis_.setOrigin(yAxis_.getSize() / 2.f);
    yAxis_.setPosition(centre);
}

void Graphique::resize(const sf::Vector2f& windowSize, 
    const vector<vector<std::pair<float,float>>>& vecPts, vector<float> maxYAbsVal, vector<float> max) {
    size_ = {windowSize.x*GRAPHSIZERATIO, windowSize.y};
	centre_ = {windowSize.x*(1-GRAPHSIZERATIO/2.f), windowSize.y*0.5f};

    xAxis_.setSize({size_.x, 2.f});
    yAxis_.setSize({2.f, size_.y});
    mettreAJourAxes(centre_);
    graphBounds_ = GraphBounds(size_, centre_); //a voir si besoin de operator=

    for (size_t i = 0; i < std::min(courbes_.size(), max.size()); i++) { //a partir de max on obtient maxYAbsVal et vecPts
        courbes_[i].clear();
        ajouterCourbe(vecPts[i], maxYAbsVal[i], max[i]);
    }


}

const sf::RectangleShape& Graphique::getXAxis() const {
    return xAxis_;
}

const sf::RectangleShape& Graphique::getYAxis() const {
    return yAxis_;
}

const GraphBounds& Graphique::getGraphBounds() const {
    return graphBounds_;
}

const size_t Graphique::getNCourbes() const {
    return nCourbes_;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\\

sf::Vector2f trouverCoord(const std::pair<float,float>& pts, const GraphBounds& graphBounds, float maxXAbs, float maxYAbs) {
    sf::Vector2f sol;
    float cst = 1.2; //permet de montrer tt la fonction sans quelle prenne tt lespace, a enlever apres implementer le zooming
    sol.x = graphBounds.minXGraph - ((graphBounds.minXGraph - graphBounds.maxXGraph) * (pts.first + maxXAbs)/(2*maxXAbs));
    sol.y = graphBounds.minYGraph - ((graphBounds.minYGraph - graphBounds.maxYGraph) * (pts.second + maxYAbs*cst)/(2*maxYAbs*cst));
    
    return sol;
}